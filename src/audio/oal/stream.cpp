#include "common.h"

#pragma comment(lib, "libmpg123-0.lib")
#include <mpg123.h>
#ifdef AUDIO_OAL_USE_OPUS
#include <opusfile.h>
#endif

#include <queue>
#include <utility>

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include "MusicManager.h"
#include "stream.h"

std::thread gAudioThread;
std::mutex gAudioThreadQueueMutex;
std::condition_variable gAudioThreadCv;
bool gAudioThreadTerm = false;
std::queue<CStream*> gStreamsToProcess; // values are not unique, we will handle that ourself
std::queue<std::pair<IDecoder*, void*>> gStreamsToClose;

#include "sampman.h"

/*
As we ran onto an issue of having different volume levels for mono streams
and stereo streams we are now handling all the stereo panning ourselves.
Each stream now has two sources - one panned to the left and one to the right,
and uses two separate buffers to store data for each individual channel.
For that we also have to reshuffle all decoded PCM stereo data from LRLRLRLR to
LLLLRRRR (handled by CSortStereoBuffer).
*/

class CSortStereoBuffer
{
	uint16_t* PcmBuf;
	size_t BufSize;
	//#ifdef MULTITHREADED_AUDIO
	//	std::mutex Mutex;
	//#endif

public:
	CSortStereoBuffer() : PcmBuf(nullptr), BufSize(0) {}
	~CSortStereoBuffer()
	{
		if (PcmBuf)
			free(PcmBuf);
	}

	uint16_t* GetBuffer(size_t size)
	{
		if (size == 0)
			return nullptr;
		if (!PcmBuf)
		{
			BufSize = size;
			PcmBuf = (uint16_t*)malloc(BufSize);
		}
		else if (BufSize < size)
		{
			BufSize = size;
			PcmBuf = (uint16_t*)realloc(PcmBuf, size);
		}
		return PcmBuf;
	}

	void SortStereo(void* buf, size_t size)
	{
		//#ifdef MULTITHREADED_AUDIO
		//		std::lock_guard<std::mutex> lock(Mutex);
		//#endif
		uint16_t* InBuf = (uint16_t*)buf;
		uint16_t* OutBuf = GetBuffer(size);

		if (!OutBuf)
			return;

		size_t rightStart = size / 4;
		for (size_t i = 0; i < size / 4; i++)
		{
			OutBuf[i] = InBuf[i * 2];
			OutBuf[i + rightStart] = InBuf[i * 2 + 1];
		}

		memcpy(InBuf, OutBuf, size);
	}
};

CSortStereoBuffer SortStereoBuffer;

class CImaADPCMDecoder
{
	const uint16_t StepTable[89] = { 7,    8,    9,    10,   11,    12,    13,    14,    16,    17,    19,    21,    23,    25,    28,    31,    34,   37,
		                             41,   45,   50,   55,   60,    66,    73,    80,    88,    97,    107,   118,   130,   143,   157,   173,   190,  209,
		                             230,  253,  279,  307,  337,   371,   408,   449,   494,   544,   598,   658,   724,   796,   876,   963,   1060, 1166,
		                             1282, 1411, 1552, 1707, 1878,  2066,  2272,  2499,  2749,  3024,  3327,  3660,  4026,  4428,  4871,  5358,  5894, 6484,
		                             7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767 };

	int16_t Sample, StepIndex;

public:
	CImaADPCMDecoder() { Init(0, 0); }

	void Init(int16_t _Sample, int16_t _StepIndex)
	{
		Sample = _Sample;
		StepIndex = _StepIndex;
	}

	void Decode(uint8_t* inbuf, int16_t* _outbuf, size_t size)
	{
		int16_t* outbuf = _outbuf;
		for (size_t i = 0; i < size; i++)
		{
			*(outbuf++) = DecodeSample(inbuf[i] & 0xF);
			*(outbuf++) = DecodeSample(inbuf[i] >> 4);
		}
	}

	int16_t DecodeSample(uint8_t adpcm)
	{
		uint16_t step = StepTable[StepIndex];

		if (adpcm & 4)
			StepIndex += ((adpcm & 3) + 1) * 2;
		else
			StepIndex--;

		StepIndex = Clamp(StepIndex, 0, 88);

		int delta = step >> 3;
		if (adpcm & 1)
			delta += step >> 2;
		if (adpcm & 2)
			delta += step >> 1;
		if (adpcm & 4)
			delta += step;
		if (adpcm & 8)
			delta = -delta;

		int newSample = Sample + delta;
		Sample = Clamp(newSample, -32768, 32767);
		return Sample;
	}
};

class CWavFile : public IDecoder
{
	enum
	{
		WAVEFMT_PCM = 1,
		WAVEFMT_IMA_ADPCM = 0x11,
		WAVEFMT_XBOX_ADPCM = 0x69,
	};

	struct tDataHeader
	{
		uint32_t ID;
		uint32_t Size;
	};

	struct tFormatHeader
	{
		uint16_t AudioFormat;
		uint16_t NumChannels;
		uint32_t SampleRate;
		uint32_t ByteRate;
		uint16_t BlockAlign;
		uint16_t BitsPerSample;
		uint16_t extra[2]; // adpcm only

		tFormatHeader() { memset(this, 0, sizeof(*this)); }
	};

	FILE* m_pFile;
	bool m_bIsOpen;

	tFormatHeader m_FormatHeader;

	uint32_t m_DataStartOffset; // TODO: 64 bit?
	uint32_t m_DataSize;
	uint32_t m_nSampleCount;
	uint32_t m_nSamplesPerBlock;

	// ADPCM things
	uint8_t* m_pAdpcmBuffer;
	int16_t** m_ppPcmBuffers;
	CImaADPCMDecoder* m_pAdpcmDecoders;

	void Close()
	{
		if (m_pFile)
		{
			fclose(m_pFile);
			m_pFile = nullptr;
		}
		delete[] m_pAdpcmBuffer;
		delete[] m_ppPcmBuffers;
		delete[] m_pAdpcmDecoders;
	}

	uint32_t GetCurrentSample() const
	{
		// TODO: 64 bit?
		uint32_t FilePos = ftell(m_pFile);
		if (FilePos <= m_DataStartOffset)
			return 0;
		return (FilePos - m_DataStartOffset) / m_FormatHeader.BlockAlign * m_nSamplesPerBlock;
	}

public:
	CWavFile(const char* path)
	    : m_bIsOpen(false),
	      m_DataStartOffset(0),
	      m_nSampleCount(0),
	      m_nSamplesPerBlock(0),
	      m_pAdpcmBuffer(nullptr),
	      m_ppPcmBuffers(nullptr),
	      m_pAdpcmDecoders(nullptr)
	{
		m_pFile = fopen(path, "rb");
		if (!m_pFile)
			return;

#define CLOSE_ON_ERROR(op) \
	if (op) \
	{ \
		Close(); \
		return; \
	}

		tDataHeader DataHeader;

		CLOSE_ON_ERROR(fread(&DataHeader, sizeof(DataHeader), 1, m_pFile) == 0);
		CLOSE_ON_ERROR(DataHeader.ID != 'FFIR');

		// TODO? validate filesizes

		int WAVE;
		CLOSE_ON_ERROR(fread(&WAVE, 4, 1, m_pFile) == 0);
		CLOSE_ON_ERROR(WAVE != 'EVAW')
		CLOSE_ON_ERROR(fread(&DataHeader, sizeof(DataHeader), 1, m_pFile) == 0);
		CLOSE_ON_ERROR(DataHeader.ID != ' tmf');

		CLOSE_ON_ERROR(fread(&m_FormatHeader, Min(DataHeader.Size, sizeof(tFormatHeader)), 1, m_pFile) == 0);
		CLOSE_ON_ERROR(DataHeader.Size > sizeof(tFormatHeader));

		switch (m_FormatHeader.AudioFormat)
		{
			case WAVEFMT_XBOX_ADPCM:
				m_FormatHeader.AudioFormat = WAVEFMT_IMA_ADPCM;
			case WAVEFMT_IMA_ADPCM:
				m_nSamplesPerBlock = (m_FormatHeader.BlockAlign / m_FormatHeader.NumChannels - 4) * 2 + 1;
				m_pAdpcmBuffer = new uint8_t[m_FormatHeader.BlockAlign];
				m_ppPcmBuffers = new int16_t*[m_FormatHeader.NumChannels];
				m_pAdpcmDecoders = new CImaADPCMDecoder[m_FormatHeader.NumChannels];
				break;
			case WAVEFMT_PCM:
				m_nSamplesPerBlock = 1;
				if (m_FormatHeader.BitsPerSample != 16)
				{
					debug("Unsupported PCM (%d bits), only signed 16-bit is supported (%s)\n", m_FormatHeader.BitsPerSample, path);
					Close();
					return;
				}
				break;
			default:
				debug("Unsupported wav format 0x%x (%s)\n", m_FormatHeader.AudioFormat, path);
				Close();
				return;
		}

		while (true)
		{
			CLOSE_ON_ERROR(fread(&DataHeader, sizeof(DataHeader), 1, m_pFile) == 0);
			if (DataHeader.ID == 'atad')
				break;
			fseek(m_pFile, DataHeader.Size, SEEK_CUR);
			// TODO? validate data size
			// maybe check if there no extreme custom headers that might break this
		}

		m_DataStartOffset = ftell(m_pFile);
		m_DataSize = DataHeader.Size;
		m_nSampleCount = DataHeader.Size / m_FormatHeader.BlockAlign * m_nSamplesPerBlock;

		m_bIsOpen = true;
#undef CLOSE_ON_ERROR
	}

	void FileOpen() {}

	~CWavFile() { Close(); }

	bool IsOpened() { return m_bIsOpen; }

	uint32_t GetSampleSize() { return sizeof(uint16_t); }

	uint32_t GetSampleCount() { return m_nSampleCount; }

	uint32_t GetSampleRate() { return m_FormatHeader.SampleRate; }

	uint32_t GetChannels() { return m_FormatHeader.NumChannels; }

	void Seek(uint32_t milliseconds)
	{
		if (!IsOpened())
			return;
		fseek(m_pFile, m_DataStartOffset + ms2samples(milliseconds) / m_nSamplesPerBlock * m_FormatHeader.BlockAlign, SEEK_SET);
	}

	uint32_t Tell()
	{
		if (!IsOpened())
			return 0;
		return samples2ms(GetCurrentSample());
	}

#define SAMPLES_IN_LINE (8)

	uint32_t Decode(void* buffer)
	{
		if (!IsOpened())
			return 0;

		if (m_FormatHeader.AudioFormat == WAVEFMT_PCM)
		{
			// just read the file and sort the samples
			uint32_t bytesLeft = m_DataSize - (ftell(m_pFile) - m_DataStartOffset);
			uint32_t size = fread(buffer, 1, Min(GetBufferSize(), bytesLeft), m_pFile);
			if (m_FormatHeader.NumChannels == 2)
				SortStereoBuffer.SortStereo(buffer, size);
			return size;
		}
		else if (m_FormatHeader.AudioFormat == WAVEFMT_IMA_ADPCM)
		{
			// trim the buffer size if we're at the end of our file
			uint32_t nMaxSamples = GetBufferSamples() / m_FormatHeader.NumChannels;
			uint32_t nSamplesLeft = m_nSampleCount - GetCurrentSample();
			nMaxSamples = Min(nMaxSamples, nSamplesLeft);

			// align sample count to our block
			nMaxSamples = nMaxSamples / m_nSamplesPerBlock * m_nSamplesPerBlock;

			// count the size of output buffer
			uint32_t OutBufSizePerChannel = nMaxSamples * GetSampleSize();
			uint32_t OutBufSize = OutBufSizePerChannel * m_FormatHeader.NumChannels;

			// calculate the pointers to individual channel buffers
			for (uint32_t i = 0; i < m_FormatHeader.NumChannels; i++)
				m_ppPcmBuffers[i] = (int16_t*)((int8_t*)buffer + OutBufSizePerChannel * i);

			uint32_t samplesRead = 0;
			while (samplesRead < nMaxSamples)
			{
				// read the file
				uint8_t* pAdpcmBuf = m_pAdpcmBuffer;
				uint32_t bytesLeft = m_DataSize - (ftell(m_pFile) - m_DataStartOffset);
				if (fread(m_pAdpcmBuffer, 1, Min(m_FormatHeader.BlockAlign, bytesLeft), m_pFile) == 0)
					return 0;

				// get the first sample in adpcm block and initialise the decoder(s)
				for (uint32_t i = 0; i < m_FormatHeader.NumChannels; i++)
				{
					int16_t Sample = *(int16_t*)pAdpcmBuf;
					pAdpcmBuf += sizeof(int16_t);
					int16_t Step = *(int16_t*)pAdpcmBuf;
					pAdpcmBuf += sizeof(int16_t);
					m_pAdpcmDecoders[i].Init(Sample, Step);
					*(m_ppPcmBuffers[i]) = Sample;
					m_ppPcmBuffers[i]++;
				}
				samplesRead++;

				// decode the rest of the block
				for (uint32_t s = 1; s < m_nSamplesPerBlock; s += SAMPLES_IN_LINE)
				{
					for (uint32_t i = 0; i < m_FormatHeader.NumChannels; i++)
					{
						m_pAdpcmDecoders[i].Decode(pAdpcmBuf, m_ppPcmBuffers[i], SAMPLES_IN_LINE / 2);
						pAdpcmBuf += SAMPLES_IN_LINE / 2;
						m_ppPcmBuffers[i] += SAMPLES_IN_LINE;
					}
					samplesRead += SAMPLES_IN_LINE;
				}
			}
			return OutBufSize;
		}
		return 0;
	}
};

class CMP3File : public IDecoder
{
protected:
	mpg123_handle* m_pMH;
	bool m_bOpened;
	uint32_t m_nRate;
	uint32_t m_nChannels;
	const char* m_pPath;
	bool m_bFileNotOpenedYet;

	CMP3File() : m_pMH(nullptr), m_bOpened(false), m_nRate(0), m_bFileNotOpenedYet(false), m_nChannels(0) {}

public:
	CMP3File(const char* path) : m_pMH(nullptr), m_bOpened(false), m_nRate(0), m_nChannels(0), m_pPath(path), m_bFileNotOpenedYet(false)
	{
		m_pMH = mpg123_new(nullptr, nullptr);
		if (m_pMH)
		{
			mpg123_param(m_pMH, MPG123_FLAGS, MPG123_SEEKBUFFER | MPG123_GAPLESS, 0.0);

			m_bOpened = true;
			m_bFileNotOpenedYet = true;
			// It's possible to move this to audioFileOpsThread(), but effect isn't noticable + probably not compatible with our current cutscene audio handling
			FileOpen();
		}
	}

	void FileOpen()
	{
		if (!m_bFileNotOpenedYet)
			return;

		long rate = 0;
		int channels = 0;
		int encoding = 0;
		m_bOpened = mpg123_open(m_pMH, m_pPath) == MPG123_OK && mpg123_getformat(m_pMH, &rate, &channels, &encoding) == MPG123_OK;

		m_nRate = rate;
		m_nChannels = channels;

		if (IsOpened())
		{
			mpg123_format_none(m_pMH);
			mpg123_format(m_pMH, rate, channels, encoding);
		}
		m_bFileNotOpenedYet = false;
	}

	~CMP3File()
	{
		if (m_pMH)
		{
			mpg123_close(m_pMH);
			mpg123_delete(m_pMH);
			m_pMH = nullptr;
		}
	}

	bool IsOpened() { return m_bOpened; }

	uint32_t GetSampleSize() { return sizeof(uint16_t); }

	uint32_t GetSampleCount()
	{
		if (!IsOpened() || m_bFileNotOpenedYet)
			return 0;
		return mpg123_length(m_pMH);
	}

	uint32_t GetSampleRate() { return m_nRate; }

	uint32_t GetChannels() { return m_nChannels; }

	void Seek(uint32_t milliseconds)
	{
		if (!IsOpened() || m_bFileNotOpenedYet)
			return;
		mpg123_seek(m_pMH, ms2samples(milliseconds), SEEK_SET);
	}

	uint32_t Tell()
	{
		if (!IsOpened() || m_bFileNotOpenedYet)
			return 0;
		return samples2ms(mpg123_tell(m_pMH));
	}

	uint32_t Decode(void* buffer)
	{
		if (!IsOpened() || m_bFileNotOpenedYet)
			return 0;

		size_t size;
		int err = mpg123_read(m_pMH, (unsigned char*)buffer, GetBufferSize(), &size);
		assert("We can't handle audio files more then 2 GB yet :shrug:" && (size < UINT32_MAX));
		if (err != MPG123_OK && err != MPG123_DONE)
			return 0;
		if (GetChannels() == 2)
			SortStereoBuffer.SortStereo(buffer, size);
		return (uint32_t)size;
	}
};

class CADFFile : public CMP3File
{
	static ssize_t r_read(void* fh, void* buf, size_t size)
	{
		size_t bytesRead = fread(buf, 1, size, (FILE*)fh);
		uint8_t* _buf = (uint8_t*)buf;
		for (size_t i = 0; i < size; i++)
			_buf[i] ^= 0x22;
		return bytesRead;
	}
	static off_t r_seek(void* fh, off_t pos, int seekType)
	{
		fseek((FILE*)fh, pos, seekType);
		return ftell((FILE*)fh);
	}
	static void r_close(void* fh) { fclose((FILE*)fh); }

public:
	CADFFile(const char* path)
	{
		m_pMH = mpg123_new(nullptr, nullptr);
		if (m_pMH)
		{
			mpg123_param(m_pMH, MPG123_FLAGS, MPG123_SEEKBUFFER | MPG123_GAPLESS, 0.0);

			m_bOpened = true;
			m_bFileNotOpenedYet = true;
			m_pPath = path;
			// It's possible to move this to audioFileOpsThread(), but effect isn't noticable + probably not compatible with our current cutscene audio handling
			FileOpen();
		}
	}

	void FileOpen()
	{
		if (!m_bFileNotOpenedYet)
			return;

		long rate = 0;
		int channels = 0;
		int encoding = 0;

		FILE* f = fopen(m_pPath, "rb");

		m_bOpened = f && mpg123_replace_reader_handle(m_pMH, r_read, r_seek, r_close) == MPG123_OK && mpg123_open_handle(m_pMH, f) == MPG123_OK &&
		            mpg123_getformat(m_pMH, &rate, &channels, &encoding) == MPG123_OK;

		m_nRate = rate;
		m_nChannels = channels;

		if (IsOpened())
		{
			mpg123_format_none(m_pMH);
			mpg123_format(m_pMH, rate, channels, encoding);
		}

		m_bFileNotOpenedYet = false;
	}
};

#define VAG_LINE_SIZE (0x10)
#define VAG_SAMPLES_IN_LINE (28)

class CVagDecoder
{
	const double f[5][2] = {
		{ 0.0, 0.0 }, { 60.0 / 64.0, 0.0 }, { 115.0 / 64.0, -52.0 / 64.0 }, { 98.0 / 64.0, -55.0 / 64.0 }, { 122.0 / 64.0, -60.0 / 64.0 }
	};

	double s_1;
	double s_2;

public:
	CVagDecoder() { ResetState(); }

	void ResetState() { s_1 = s_2 = 0.0; }

	static short quantize(double sample)
	{
		int a = int(sample + 0.5);
		return short(Clamp(a, -32768, 32767));
	}

	void Decode(void* _inbuf, int16_t* _outbuf, size_t size)
	{
		uint8_t* inbuf = (uint8_t*)_inbuf;
		int16_t* outbuf = _outbuf;
		size &= ~(VAG_LINE_SIZE - 1);

		while (size > 0)
		{
			double samples[VAG_SAMPLES_IN_LINE];

			int predict_nr, shift_factor, flags;
			predict_nr = *(inbuf++);
			shift_factor = predict_nr & 0xf;
			predict_nr >>= 4;
			flags = *(inbuf++);
			if (flags == 7) // TODO: ignore?
				break;
			for (int i = 0; i < VAG_SAMPLES_IN_LINE; i += 2)
			{
				int d = *(inbuf++);
				int16_t s = int16_t((d & 0xf) << 12);
				samples[i] = (double)(s >> shift_factor);
				s = int16_t((d & 0xf0) << 8);
				samples[i + 1] = (double)(s >> shift_factor);
			}

			for (int i = 0; i < VAG_SAMPLES_IN_LINE; i++)
			{
				samples[i] = samples[i] + s_1 * f[predict_nr][0] + s_2 * f[predict_nr][1];
				s_2 = s_1;
				s_1 = samples[i];
				*(outbuf++) = quantize(samples[i] + 0.5);
			}
			size -= VAG_LINE_SIZE;
		}
	}
};

#define VB_BLOCK_SIZE (0x2000)
#define NUM_VAG_LINES_IN_BLOCK (VB_BLOCK_SIZE / VAG_LINE_SIZE)
#define NUM_VAG_SAMPLES_IN_BLOCK (NUM_VAG_LINES_IN_BLOCK * VAG_SAMPLES_IN_LINE)

class CVbFile : public IDecoder
{
	FILE* m_pFile;
	CVagDecoder* m_pVagDecoders;

	size_t m_FileSize;
	size_t m_nNumberOfBlocks;

	uint32_t m_nSampleRate;
	uint8_t m_nChannels;
	bool m_bBlockRead;
	uint16_t m_LineInBlock;
	size_t m_CurrentBlock;

	uint8_t** m_ppVagBuffers; // buffers that cache actual ADPCM file data
	int16_t** m_ppPcmBuffers;

	void ReadBlock(int32_t block = -1)
	{
		// just read next block if -1
		if (block != -1)
			fseek(m_pFile, block * m_nChannels * VB_BLOCK_SIZE, SEEK_SET);

		for (int i = 0; i < m_nChannels; i++)
			fread(m_ppVagBuffers[i], VB_BLOCK_SIZE, 1, m_pFile);
		m_bBlockRead = true;
	}

public:
	CVbFile(const char* path, uint32_t nSampleRate = 32000, uint8_t nChannels = 2)
	    : m_nSampleRate(nSampleRate),
	      m_nChannels(nChannels),
	      m_pVagDecoders(nullptr),
	      m_ppVagBuffers(nullptr),
	      m_ppPcmBuffers(nullptr),
	      m_FileSize(0),
	      m_nNumberOfBlocks(0),
	      m_bBlockRead(false),
	      m_LineInBlock(0),
	      m_CurrentBlock(0)
	{
		m_pFile = fopen(path, "rb");
		if (!m_pFile)
			return;

		fseek(m_pFile, 0, SEEK_END);
		m_FileSize = ftell(m_pFile);
		fseek(m_pFile, 0, SEEK_SET);

		m_nNumberOfBlocks = m_FileSize / (nChannels * VB_BLOCK_SIZE);
		m_pVagDecoders = new CVagDecoder[nChannels];
		m_ppVagBuffers = new uint8_t*[nChannels];
		m_ppPcmBuffers = new int16_t*[nChannels];
		for (uint8_t i = 0; i < nChannels; i++)
			m_ppVagBuffers[i] = new uint8_t[VB_BLOCK_SIZE];
	}

	void FileOpen() {}

	~CVbFile()
	{
		if (m_pFile)
		{
			fclose(m_pFile);

			delete[] m_pVagDecoders;
			for (int i = 0; i < m_nChannels; i++)
				delete[] m_ppVagBuffers[i];
			delete[] m_ppVagBuffers;
			delete[] m_ppPcmBuffers;
		}
	}

	bool IsOpened() { return m_pFile != nullptr; }

	uint32_t GetSampleSize() { return sizeof(uint16_t); }

	uint32_t GetSampleCount()
	{
		if (!IsOpened())
			return 0;
		return m_nNumberOfBlocks * NUM_VAG_LINES_IN_BLOCK * VAG_SAMPLES_IN_LINE;
	}

	uint32_t GetSampleRate() { return m_nSampleRate; }

	uint32_t GetChannels() { return m_nChannels; }

	void Seek(uint32_t milliseconds)
	{
		if (!IsOpened())
			return;
		uint32_t samples = ms2samples(milliseconds);

		// find the block of our sample
		uint32_t block = samples / NUM_VAG_SAMPLES_IN_BLOCK;
		if (block > m_nNumberOfBlocks)
		{
			samples = 0;
			block = 0;
		}
		if (block != m_CurrentBlock)
			m_bBlockRead = false;

		// find a line of our sample within our block
		uint32_t remainingSamples = samples - block * NUM_VAG_SAMPLES_IN_BLOCK;
		uint32_t newLine = remainingSamples / VAG_SAMPLES_IN_LINE / VAG_LINE_SIZE;

		if (m_CurrentBlock != block || m_LineInBlock != newLine)
		{
			m_CurrentBlock = block;
			m_LineInBlock = newLine;
			for (uint32_t i = 0; i < GetChannels(); i++)
				m_pVagDecoders[i].ResetState();
		}
	}

	uint32_t Tell()
	{
		if (!IsOpened())
			return 0;
		uint32_t pos = (m_CurrentBlock * NUM_VAG_LINES_IN_BLOCK + m_LineInBlock) * VAG_SAMPLES_IN_LINE;
		return samples2ms(pos);
	}

	uint32_t Decode(void* buffer)
	{
		if (!IsOpened())
			return 0;

		if (m_CurrentBlock >= m_nNumberOfBlocks)
			return 0;

		// cache current ADPCM block
		if (!m_bBlockRead)
			ReadBlock(m_CurrentBlock);

		// trim the buffer size if we're at the end of our file
		int numberOfRequiredLines = GetBufferSamples() / m_nChannels / VAG_SAMPLES_IN_LINE;
		int numberOfRemainingLines = (m_nNumberOfBlocks - m_CurrentBlock) * NUM_VAG_LINES_IN_BLOCK - m_LineInBlock;
		int bufSizePerChannel = Min(numberOfRequiredLines, numberOfRemainingLines) * VAG_SAMPLES_IN_LINE * GetSampleSize();

		// calculate the pointers to individual channel buffers
		for (uint32_t i = 0; i < m_nChannels; i++)
			m_ppPcmBuffers[i] = (int16_t*)((int8_t*)buffer + bufSizePerChannel * i);

		int size = 0;
		while (size < bufSizePerChannel)
		{
			// decode the VAG lines
			for (uint32_t i = 0; i < m_nChannels; i++)
			{
				m_pVagDecoders[i].Decode(m_ppVagBuffers[i] + m_LineInBlock * VAG_LINE_SIZE, m_ppPcmBuffers[i], VAG_LINE_SIZE);
				m_ppPcmBuffers[i] += VAG_SAMPLES_IN_LINE;
			}
			size += VAG_SAMPLES_IN_LINE * GetSampleSize();
			m_LineInBlock++;

			// block is over, read the next block
			if (m_LineInBlock >= NUM_VAG_LINES_IN_BLOCK)
			{
				m_CurrentBlock++;
				if (m_CurrentBlock >= m_nNumberOfBlocks) // end of file
					break;
				m_LineInBlock = 0;
				ReadBlock();
			}
		}

		return bufSizePerChannel * m_nChannels;
	}
};
#ifdef AUDIO_OAL_USE_OPUS
class COpusFile : public IDecoder
{
	OggOpusFile* m_FileH;
	bool m_bOpened;
	uint32_t m_nRate;
	uint32_t m_nChannels;

public:
	COpusFile(const char* path) : m_FileH(nullptr), m_bOpened(false), m_nRate(0), m_nChannels(0)
	{
		int ret;
		m_FileH = op_open_file(path, &ret);

		if (m_FileH)
		{
			m_nChannels = op_head(m_FileH, 0)->channel_count;
			m_nRate = 48000;
			const OpusTags* tags = op_tags(m_FileH, 0);
			for (int i = 0; i < tags->comments; i++)
			{
				if (strncmp(tags->user_comments[i], "SAMPLERATE", sizeof("SAMPLERATE") - 1) == 0)
				{
					sscanf(tags->user_comments[i], "SAMPLERATE=%i", &m_nRate);
					break;
				}
			}

			m_bOpened = true;
		}
	}

	void FileOpen() {}

	~COpusFile()
	{
		if (m_FileH)
		{
			op_free(m_FileH);
			m_FileH = nullptr;
		}
	}

	bool IsOpened() { return m_bOpened; }

	uint32_t GetSampleSize() { return sizeof(uint16_t); }

	uint32_t GetSampleCount()
	{
		if (!IsOpened())
			return 0;
		return op_pcm_total(m_FileH, 0);
	}

	uint32_t GetSampleRate() { return m_nRate; }

	uint32_t GetChannels() { return m_nChannels; }

	void Seek(uint32_t milliseconds)
	{
		if (!IsOpened())
			return;
		op_pcm_seek(m_FileH, ms2samples(milliseconds) / GetChannels());
	}

	uint32_t Tell()
	{
		if (!IsOpened())
			return 0;
		return samples2ms(op_pcm_tell(m_FileH) * GetChannels());
	}

	uint32_t Decode(void* buffer)
	{
		if (!IsOpened())
			return 0;

		int size = op_read(m_FileH, (opus_int16*)buffer, GetBufferSamples(), nullptr);

		if (size < 0)
			return 0;

		if (GetChannels() == 2)
			SortStereoBuffer.SortStereo(buffer, size * m_nChannels * GetSampleSize());

		return size * m_nChannels * GetSampleSize();
	}
};
#endif

// For multi-thread: Someone always acquire stream's mutex before entering here
void CStream::BuffersShouldBeFilled()
{
	if (MusicManager.m_nMusicMode != MUSICMODE_CUTSCENE)
	{
		std::queue<std::pair<ALuint, ALuint>> tempQueue;
		for (int i = 0; i < NUM_STREAMBUFFERS / 2; i++)
		{
			tempQueue.push(std::pair<ALuint, ALuint>(m_alBuffers[i * 2], m_alBuffers[i * 2 + 1]));
		}
		m_fillBuffers.swap(tempQueue);

		FlagAsToBeProcessed();

		m_bActive = true; // to allow Update() to queue the filled buffers & play
		return;
	}
	std::queue<std::pair<ALuint, ALuint>>().swap(m_fillBuffers);
	if (FillBuffers() != 0)
	{
		SetPlay(true);
	}
}

// returns whether it's queued (not on multi-thread)
bool CStream::BufferShouldBeFilledAndQueued(std::pair<ALuint, ALuint>* bufs)
{
	if (MusicManager.m_nMusicMode != MUSICMODE_CUTSCENE)
		m_fillBuffers.push(*bufs);
	else
	{
		ALuint alBuffers[2] = { (*bufs).first, (*bufs).second }; // left - right
		if (FillBuffer(alBuffers))
		{
			alSourceQueueBuffers(m_pAlSources[0], 1, &alBuffers[0]);
			alSourceQueueBuffers(m_pAlSources[1], 1, &alBuffers[1]);
			return true;
		}
	}
	return false;
}

void CStream::FlagAsToBeProcessed(bool close)
{
	if (!close && MusicManager.m_nMusicMode == MUSICMODE_CUTSCENE)
		return;

	gAudioThreadQueueMutex.lock();
	if (close)
		gStreamsToClose.push(std::pair<IDecoder*, void*>(m_pSoundFile ? m_pSoundFile : nullptr, m_pBuffer ? m_pBuffer : nullptr));
	else
		gStreamsToProcess.push(this);

	gAudioThreadQueueMutex.unlock();

	gAudioThreadCv.notify_one();
}

void audioFileOpsThread()
{
	do
	{
		CStream* stream;
		{
			// Just a semaphore
			std::unique_lock<std::mutex> queueMutex(gAudioThreadQueueMutex);
			gAudioThreadCv.wait(queueMutex, [] { return gStreamsToProcess.size() > 0 || gStreamsToClose.size() > 0 || gAudioThreadTerm; });
			if (gAudioThreadTerm)
				return;

			if (!gStreamsToClose.empty())
			{
				auto streamToClose = gStreamsToClose.front();
				gStreamsToClose.pop();
				if (streamToClose.first)
				{ // pSoundFile
					delete streamToClose.first;
				}

				if (streamToClose.second)
				{ // pBuffer
					free(streamToClose.second);
				}
			}

			if (!gStreamsToProcess.empty())
			{
				stream = gStreamsToProcess.front();
				gStreamsToProcess.pop();
			}
			else
				continue;
		}

		std::unique_lock<std::mutex> lock(stream->m_mutex);

		std::pair<ALuint, ALuint> buffers, *lastBufAddr;
		bool insertBufsAfterCheck = false;

		do
		{
			if (!stream->IsOpened())
			{
				break;
			}

			if (stream->m_bReset)
				break;

			// We gave up this idea for now
			/*
			stream->m_pSoundFile->FileOpen();

			// Deffered allocation, do it now
			if (stream->m_pBuffer == nullptr) {
				stream->m_pBuffer = malloc(stream->m_pSoundFile->GetBufferSize());
				ASSERT(stream->m_pBuffer != nullptr);
			}
			*/

			if (stream->m_bDoSeek)
			{
				stream->m_bDoSeek = false;
				int pos = stream->m_SeekPos;
				lock.unlock();
				stream->m_pSoundFile->Seek(pos);
				lock.lock();

				continue; // let's do the checks again, make sure we didn't miss anything while Seeking
			}

			if (insertBufsAfterCheck)
			{
				stream->m_queueBuffers.push(buffers);
				insertBufsAfterCheck = false;
			}

			if (!stream->m_fillBuffers.empty())
			{
				lastBufAddr = &stream->m_fillBuffers.front();
				buffers = *lastBufAddr;
				lock.unlock();

				ALuint alBuffers[2] = { buffers.first, buffers.second }; // left - right
				bool filled = stream->FillBuffer(alBuffers);

				lock.lock();

				// Make sure queue isn't touched after we released mutex
				if (!stream->m_fillBuffers.empty() && lastBufAddr == &stream->m_fillBuffers.front())
				{
					stream->m_fillBuffers.pop();
					if (filled)
						insertBufsAfterCheck =
						    true; // Also make sure stream's properties aren't changed. So make one more pass, and push it to m_queueBuffers only if it pass checks again.
				}
			}
			else
				break;

		} while (true);

	} while (true);
}

void CStream::Initialise()
{
	mpg123_init();
	gAudioThread = std::thread(audioFileOpsThread);
}

void CStream::Terminate()
{
	mpg123_exit();
	gAudioThreadQueueMutex.lock();
	gAudioThreadTerm = true;
	gAudioThreadQueueMutex.unlock();

	gAudioThreadCv.notify_one();
	gAudioThread.join();
}

CStream::CStream(ALuint* sources, ALuint (&buffers)[NUM_STREAMBUFFERS])
    : m_pAlSources(sources),
      m_alBuffers(buffers),
      m_pBuffer(nullptr),
      m_bPaused(false),
      m_bActive(false),
      m_bIExist(false),
      m_bDoSeek(false),
      m_SeekPos(0),
      m_pSoundFile(nullptr),
      m_bReset(false),
      m_nVolume(0),
      m_nPan(0),
      m_nPosBeforeReset(0),
      m_nLoopCount(1)

{}

bool CStream::Open(const char* filename, uint32_t overrideSampleRate)
{
	if (IsOpened())
		return false;

	std::unique_lock<std::mutex> lock(m_mutex);

	m_bDoSeek = false;
	m_SeekPos = 0;

	m_bPaused = false;
	m_bActive = false;
	m_bReset = false;
	m_nVolume = 0;
	m_nPan = 0;
	m_nPosBeforeReset = 0;
	m_nLoopCount = 1;

	// Be case-insensitive on linux (from https://github.com/OneSadCookie/fcaseopen/)
	{
		strcpy(m_aFilename, filename);
	}

	DEV("Stream %s\n", m_aFilename);

	if (!strcasecmp(&m_aFilename[strlen(m_aFilename) - strlen(".wav")], ".wav"))
		m_pSoundFile = new CWavFile(m_aFilename);
	else if (!strcasecmp(&m_aFilename[strlen(m_aFilename) - strlen(".mp3")], ".mp3"))
		m_pSoundFile = new CMP3File(m_aFilename);
	else if (!strcasecmp(&m_aFilename[strlen(m_aFilename) - strlen(".adf")], ".adf"))
		m_pSoundFile = new CADFFile(m_aFilename);
	else if (!strcasecmp(&m_aFilename[strlen(m_aFilename) - strlen(".vb")], ".VB"))
		m_pSoundFile = new CVbFile(m_aFilename, overrideSampleRate);
#ifdef AUDIO_OAL_USE_OPUS
	else if (!strcasecmp(&m_aFilename[strlen(m_aFilename) - strlen(".opus")], ".opus"))
		m_pSoundFile = new COpusFile(m_aFilename);
#endif
	else
		m_pSoundFile = nullptr;

	if (m_pSoundFile && m_pSoundFile->IsOpened())
	{
		uint32_t bufSize = m_pSoundFile->GetBufferSize();
		if (bufSize != 0)
		{ // Otherwise it's deferred
			m_pBuffer = malloc(bufSize);
			ASSERT(m_pBuffer != nullptr);

			DEV("AvgSamplesPerSec: %d\n", m_pSoundFile->GetAvgSamplesPerSec());
			DEV("SampleCount: %d\n", m_pSoundFile->GetSampleCount());
			DEV("SampleRate: %d\n", m_pSoundFile->GetSampleRate());
			DEV("Channels: %d\n", m_pSoundFile->GetChannels());
			DEV("Buffer Samples: %d\n", m_pSoundFile->GetBufferSamples());
			DEV("Buffer sec: %f\n", (float(m_pSoundFile->GetBufferSamples()) / float(m_pSoundFile->GetChannels()) / float(m_pSoundFile->GetSampleRate())));
			DEV("Length MS: %02d:%02d\n", (m_pSoundFile->GetLength() / 1000) / 60, (m_pSoundFile->GetLength() / 1000) % 60);
		}
		m_bIExist = true;
		return true;
	}
	return false;
}

CStream::~CStream()
{
	assert(!IsOpened());
}

void CStream::Close()
{
	if (!IsOpened())
		return;

	{
		std::lock_guard<std::mutex> lock(m_mutex);

		Stop();
		ClearBuffers();
		m_bIExist = false;
		std::queue<std::pair<ALuint, ALuint>>().swap(m_fillBuffers);
		tsQueue<std::pair<ALuint, ALuint>>().swapNts(m_queueBuffers); // TSness not required, mutex is acquired
	}

	FlagAsToBeProcessed(true);
}

bool CStream::HasSource()
{
	return (m_pAlSources[0] != AL_NONE) && (m_pAlSources[1] != AL_NONE);
}

// m_bIExist only written in main thread, thus mutex is not needed on main thread
bool CStream::IsOpened()
{
	return m_bIExist;
}

bool CStream::IsPlaying()
{
	if (!HasSource() || !IsOpened())
		return false;

	if (!m_bPaused)
	{
		ALint sourceState[2];
		alGetSourcei(m_pAlSources[0], AL_SOURCE_STATE, &sourceState[0]);
		alGetSourcei(m_pAlSources[1], AL_SOURCE_STATE, &sourceState[1]);
		if (sourceState[0] == AL_PLAYING || sourceState[1] == AL_PLAYING)
			return true;

		std::lock_guard<std::mutex> lock(m_mutex);

		// Streams are designed in such a way that m_fillBuffers and m_queueBuffers will be *always* filled if audio is playing, and mutex is acquired
		if (!m_fillBuffers.empty() || !m_queueBuffers.emptyNts())
			return true;
	}

	return false;
}

void CStream::Pause()
{
	if (!HasSource())
		return;
	ALint sourceState = AL_PAUSED;
	alGetSourcei(m_pAlSources[0], AL_SOURCE_STATE, &sourceState);
	if (sourceState != AL_PAUSED)
		alSourcePause(m_pAlSources[0]);
	alGetSourcei(m_pAlSources[1], AL_SOURCE_STATE, &sourceState);
	if (sourceState != AL_PAUSED)
		alSourcePause(m_pAlSources[1]);
}

void CStream::SetPause(bool bPause)
{
	if (!HasSource())
		return;
	if (bPause)
	{
		Pause();
		m_bPaused = true;
	}
	else
	{
		if (m_bPaused)
			SetPlay(true);
		m_bPaused = false;
	}
}

void CStream::SetPitch(float pitch)
{
	if (!HasSource())
		return;
	alSourcef(m_pAlSources[0], AL_PITCH, pitch);
	alSourcef(m_pAlSources[1], AL_PITCH, pitch);
}

void CStream::SetGain(float gain)
{
	if (!HasSource())
		return;
	alSourcef(m_pAlSources[0], AL_GAIN, gain);
	alSourcef(m_pAlSources[1], AL_GAIN, gain);
}

void CStream::SetPosition(int i, float x, float y, float z)
{
	if (!HasSource())
		return;
	alSource3f(m_pAlSources[i], AL_POSITION, x, y, z);
}

void CStream::SetVolume(uint32_t nVol)
{
	m_nVolume = nVol;
	SetGain(ALfloat(nVol) / MAX_VOLUME);
}

void CStream::SetPan(uint8_t nPan)
{
	int iPan = nPan;
	iPan = Clamp(iPan - 63, 0, 63);
	SetPosition(0, (iPan - 63) / 64.0f, 0.0f, -Sqrt(1.0f - SQR((iPan - 63) / 64.0f)));

	iPan = nPan;
	iPan = Clamp(iPan + 64, 64, 127);
	SetPosition(1, (iPan - 63) / 64.0f, 0.0f, -Sqrt(1.0f - SQR((iPan - 63) / 64.0f)));

	m_nPan = nPan;
}

// Should only be called if source is stopped
void CStream::SetPosMS(uint32_t nPos)
{
	if (!IsOpened())
		return;

	std::lock_guard<std::mutex> lock(m_mutex);

	std::queue<std::pair<ALuint, ALuint>>().swap(m_fillBuffers);
	tsQueue<std::pair<ALuint, ALuint>>().swapNts(m_queueBuffers); // TSness not required, second thread always access it when stream mutex acquired

	if (MusicManager.m_nMusicMode != MUSICMODE_CUTSCENE)
	{
		m_bDoSeek = true;
		m_SeekPos = nPos;
	}
	else
	{
		m_pSoundFile->Seek(nPos);
	}
	ClearBuffers();

	// adding to gStreamsToProcess not needed, someone always calls Start() / BuffersShouldBeFilled() after SetPosMS
}

uint32_t CStream::GetPosMS()
{
	if (!HasSource())
		return 0;
	if (!IsOpened())
		return 0;

	// Deferred init causes division by zero
	if (m_pSoundFile->GetChannels() == 0)
		return 0;

	ALint offset;
	//alGetSourcei(m_alSource, AL_SAMPLE_OFFSET, &offset);
	alGetSourcei(m_pAlSources[0], AL_BYTE_OFFSET, &offset);

	//std::lock_guard<std::mutex> lock(m_mutex);

	return m_pSoundFile->Tell() - m_pSoundFile->samples2ms(m_pSoundFile->GetBufferSamples() * (NUM_STREAMBUFFERS / 2 - 1)) / m_pSoundFile->GetChannels() +
	       m_pSoundFile->samples2ms(offset / m_pSoundFile->GetSampleSize()) / m_pSoundFile->GetChannels();
}

uint32_t CStream::GetLengthMS()
{
	if (!IsOpened())
		return 0;
	return m_pSoundFile->GetLength();
}

bool CStream::FillBuffer(ALuint* alBuffer)
{
	uint32_t size = m_pSoundFile->Decode(m_pBuffer);
	if (size == 0)
		return false;

	uint32_t channelSize = size / m_pSoundFile->GetChannels();

	alBufferData(alBuffer[0], AL_FORMAT_MONO16, m_pBuffer, channelSize, m_pSoundFile->GetSampleRate());
	// TODO: use just one buffer if we play mono
	if (m_pSoundFile->GetChannels() == 1)
		alBufferData(alBuffer[1], AL_FORMAT_MONO16, m_pBuffer, channelSize, m_pSoundFile->GetSampleRate());
	else
		alBufferData(alBuffer[1], AL_FORMAT_MONO16, (uint8_t*)m_pBuffer + channelSize, channelSize, m_pSoundFile->GetSampleRate());
	return true;
}

bool CStream::QueueBuffers()
{
	bool buffersQueued = false;
	std::pair<ALuint, ALuint> buffers;
	while (m_queueBuffers.peekPop(&buffers)) // beware: m_queueBuffers is tsQueue
	{
		ALuint leftBuf = buffers.first;
		ALuint rightBuf = buffers.second;

		alSourceQueueBuffers(m_pAlSources[0], 1, &leftBuf);
		alSourceQueueBuffers(m_pAlSources[1], 1, &rightBuf);

		buffersQueued = true;
	}
	return buffersQueued;
}

// Only used in single-threaded audio or cutscene audio
int32_t CStream::FillBuffers()
{
	int32_t i = 0;
	for (i = 0; i < NUM_STREAMBUFFERS / 2; i++)
	{
		if (!FillBuffer(&m_alBuffers[i * 2]))
			break;
		alSourceQueueBuffers(m_pAlSources[0], 1, &m_alBuffers[i * 2]);
		alSourceQueueBuffers(m_pAlSources[1], 1, &m_alBuffers[i * 2 + 1]);
	}

	return i;
}

void CStream::ClearBuffers()
{
	if (!HasSource())
		return;

	ALint buffersQueued[2];
	alGetSourcei(m_pAlSources[0], AL_BUFFERS_QUEUED, &buffersQueued[0]);
	alGetSourcei(m_pAlSources[1], AL_BUFFERS_QUEUED, &buffersQueued[1]);

	ALuint value;
	while (buffersQueued[0]--)
		alSourceUnqueueBuffers(m_pAlSources[0], 1, &value);
	while (buffersQueued[1]--)
		alSourceUnqueueBuffers(m_pAlSources[1], 1, &value);
}

bool CStream::Setup(bool imSureQueueIsEmpty, bool lock)
{
	if (IsOpened())
	{
		if (lock)
			m_mutex.lock();

		if (!imSureQueueIsEmpty)
		{
			Stop();
			ClearBuffers();
		}
		if (MusicManager.m_nMusicMode == MUSICMODE_CUTSCENE)
		{
			m_pSoundFile->Seek(0);
		}
		else
		{
			m_bDoSeek = true;
			m_SeekPos = 0;
		}

		if (lock)
			m_mutex.unlock();

		//SetPosition(0.0f, 0.0f, 0.0f);
		SetPitch(1.0f);
		//SetPan(m_nPan);
		//SetVolume(100);
	}

	return IsOpened();
}

void CStream::SetLoopCount(int32_t count)
{
	if (!HasSource())
		return;

	m_nLoopCount = count;
}

void CStream::SetPlay(bool state)
{
	if (!HasSource())
		return;
	if (state)
	{
		ALint sourceState = AL_PLAYING;
		alGetSourcei(m_pAlSources[0], AL_SOURCE_STATE, &sourceState);
		if (sourceState != AL_PLAYING)
			alSourcePlay(m_pAlSources[0]);

		sourceState = AL_PLAYING;
		alGetSourcei(m_pAlSources[1], AL_SOURCE_STATE, &sourceState);
		if (sourceState != AL_PLAYING)
			alSourcePlay(m_pAlSources[1]);

		m_bActive = true;
	}
	else
	{
		ALint sourceState = AL_STOPPED;
		alGetSourcei(m_pAlSources[0], AL_SOURCE_STATE, &sourceState);
		if (sourceState != AL_STOPPED)
			alSourceStop(m_pAlSources[0]);

		sourceState = AL_STOPPED;
		alGetSourcei(m_pAlSources[1], AL_SOURCE_STATE, &sourceState);
		if (sourceState != AL_STOPPED)
			alSourceStop(m_pAlSources[1]);

		m_bActive = false;
	}
}

void CStream::Start()
{
	if (!HasSource())
		return;

	std::lock_guard<std::mutex> lock(m_mutex);
	tsQueue<std::pair<ALuint, ALuint>>().swapNts(m_queueBuffers); // TSness not required, second thread always access it when stream mutex acquired
	BuffersShouldBeFilled();
}

void CStream::Stop()
{
	if (!HasSource())
		return;
	SetPlay(false);
}

void CStream::Update()
{
	if (!IsOpened())
		return;

	if (!HasSource())
		return;

	if (m_bReset)
		return;

	if (!m_bPaused)
	{
		bool buffersQueuedAndStarted = false;
		bool buffersQueuedButNotStarted = false;
		// Put it in here because we need totalBuffers after queueing to decide when to loop audio
		if (m_bActive)
		{
			buffersQueuedAndStarted = QueueBuffers();
			if (buffersQueuedAndStarted)
			{
				SetPlay(true);
			}
		}

		ALint totalBuffers[2] = { 0, 0 };
		ALint buffersProcessed[2] = { 0, 0 };

		// Relying a lot on left buffer states in here

		do
		{
			//alSourcef(m_pAlSources[0], AL_ROLLOFF_FACTOR, 0.0f);
			alGetSourcei(m_pAlSources[0], AL_BUFFERS_QUEUED, &totalBuffers[0]);
			alGetSourcei(m_pAlSources[0], AL_BUFFERS_PROCESSED, &buffersProcessed[0]);
			//alSourcef(m_pAlSources[1], AL_ROLLOFF_FACTOR, 0.0f);
			alGetSourcei(m_pAlSources[1], AL_BUFFERS_QUEUED, &totalBuffers[1]);
			alGetSourcei(m_pAlSources[1], AL_BUFFERS_PROCESSED, &buffersProcessed[1]);
		} while (buffersProcessed[0] != buffersProcessed[1]);

		assert(buffersProcessed[0] == buffersProcessed[1]);

		// Correcting OpenAL concepts here:
		// AL_BUFFERS_QUEUED = Number of *all* buffers in queue, including processed, processing and pending
		// AL_BUFFERS_PROCESSED = Index of the buffer being processing right now. Buffers coming after that(have greater index) are pending buffers.
		// which means: totalBuffers[0] - buffersProcessed[0] = pending buffers

		// We should wait queue to be cleared to loop track, because position calculation relies on queue.
		if (m_nLoopCount != 1 && m_bActive && totalBuffers[0] == 0)
		{
			std::lock_guard<std::mutex> lock(m_mutex);

			if (m_fillBuffers.empty() && m_queueBuffers.emptyNts()) // we already acquired stream mutex, which is enough for second thread. thus Nts variant
			{
				Setup(true, false);
				BuffersShouldBeFilled(); // will also call SetPlay(true)
				if (m_nLoopCount != 0)
					m_nLoopCount--;
			}
		}
		else
		{
			static std::queue<std::pair<ALuint, ALuint>> tempFillBuffer;

			while (buffersProcessed[0]--)
			{
				ALuint buffer[2];

				alSourceUnqueueBuffers(m_pAlSources[0], 1, &buffer[0]);
				alSourceUnqueueBuffers(m_pAlSources[1], 1, &buffer[1]);

				if (m_bActive)
				{
					tempFillBuffer.push(std::pair<ALuint, ALuint>(buffer[0], buffer[1]));
				}
			}

			if (m_bActive && buffersProcessed[1])
			{
				m_mutex.lock();
				while (!tempFillBuffer.empty())
				{
					auto elem = tempFillBuffer.front();
					tempFillBuffer.pop();
					buffersQueuedButNotStarted = BufferShouldBeFilledAndQueued(&elem);
				}
				m_mutex.unlock();
				FlagAsToBeProcessed();
			}
		}

		// Source may be starved to audio and stopped itself
		if (m_bActive && !buffersQueuedAndStarted && (buffersQueuedButNotStarted || (totalBuffers[1] - buffersProcessed[1] != 0)))
			SetPlay(true);
	}
}

void CStream::ProviderInit()
{
	if (m_bReset)
	{
		if (Setup(true, false)) // lock not needed, thread can't process streams with m_bReset set
		{
			SetPan(m_nPan);
			SetVolume(m_nVolume);
			SetLoopCount(m_nLoopCount);
			SetPosMS(m_nPosBeforeReset);
			std::unique_lock<std::mutex> lock(m_mutex);
			if (m_bActive)
				BuffersShouldBeFilled();

			if (m_bPaused)
				Pause();

			m_bReset = false;
		}
		else
		{
			std::unique_lock<std::mutex> lock(m_mutex);
			m_bReset = false;
		}
	}
}

void CStream::ProviderTerm()
{
	std::lock_guard<std::mutex> lock(m_mutex);

	// unlike Close() we will reuse this stream, so clearing queues are important.
	std::queue<std::pair<ALuint, ALuint>>().swap(m_fillBuffers);
	tsQueue<std::pair<ALuint, ALuint>>().swapNts(m_queueBuffers); // stream mutex is already acquired, thus Nts variant
	m_bReset = true;
	m_nPosBeforeReset = GetPosMS();

	Stop();
	ClearBuffers();
}
