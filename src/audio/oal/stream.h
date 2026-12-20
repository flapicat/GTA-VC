#pragma once

#include <AL/al.h>
#include "crossplatform.h"

#define NUM_STREAMBUFFERS 8

class IDecoder
{
public:
	virtual ~IDecoder() {}

	virtual bool IsOpened() = 0;
	virtual void FileOpen() = 0;

	virtual uint32_t GetSampleSize() = 0;
	virtual uint32_t GetSampleCount() = 0;
	virtual uint32_t GetSampleRate() = 0;
	virtual uint32_t GetChannels() = 0;

	uint32_t GetAvgSamplesPerSec() { return GetChannels() * GetSampleRate(); }

	uint32_t ms2samples(uint32_t ms) { return float(ms) / 1000.0f * float(GetSampleRate()); }

	uint32_t samples2ms(uint32_t sm) { return float(sm) * 1000.0f / float(GetSampleRate()); }

	uint32_t GetBufferSamples()
	{
		//return (GetAvgSamplesPerSec() >> 2) - (GetSampleCount() % GetChannels());
		return (GetAvgSamplesPerSec() / 4); // 250ms
	}

	uint32_t GetBufferSize() { return GetBufferSamples() * GetSampleSize(); }

	virtual void Seek(uint32_t milliseconds) = 0;
	virtual uint32_t Tell() = 0;

	uint32_t GetLength()
	{
		FileOpen(); // abort deferred init, we need length now - game has to cache audio file sizes
		return float(GetSampleCount()) * 1000.0f / float(GetSampleRate());
	}

	virtual uint32_t Decode(void* buffer) = 0;
};
template <typename T>
class tsQueue
{
public:
	tsQueue() : count(0) {}

	void push(const T& value)
	{
		std::lock_guard<std::mutex> lock(m_mutex);
		m_queue.push(value);
		count++;
	}

	bool peekPop(T* retVal)
	{
		std::lock_guard<std::mutex> lock(m_mutex);
		if (count == 0)
			return false;

		*retVal = m_queue.front();
		m_queue.pop();
		count--;
		return true;
	}

	void swapNts(tsQueue<T>& replaceWith)
	{
		m_queue.swap(replaceWith.m_queue);
		replaceWith.count = count;
	}

	/*
	void swapTs(tsQueue<T> &replaceWith)
	{
		std::lock_guard<std::mutex> lock(m_mutex);
		std::lock_guard<std::mutex> lock2(replaceWith.m_mutex);
		swapNts(replaceWith);
	}
	*/

	bool emptyNts() { return count == 0; }

	/*
	bool emptyTs()
	{
		std::lock_guard<std::mutex> lock(m_mutex);
		return emptyNts();
	}
	*/

	std::queue<T> m_queue;
	int count;
	mutable std::mutex m_mutex;
};
class CStream
{
	char m_aFilename[MAX_PATH];
	ALuint* m_pAlSources;
	ALuint (&m_alBuffers)[NUM_STREAMBUFFERS];

	bool m_bPaused;
	bool m_bActive;

public:
	std::mutex m_mutex;
	std::queue<std::pair<ALuint, ALuint>> m_fillBuffers; // left and right buffer
	tsQueue<std::pair<ALuint, ALuint>> m_queueBuffers;
	//	std::condition_variable m_closeCv;
	bool m_bDoSeek;
	uint32_t m_SeekPos;
	bool m_bIExist;

	void* m_pBuffer;

	bool m_bReset;
	uint32_t m_nVolume;
	uint8_t m_nPan;
	uint32_t m_nPosBeforeReset;
	int32_t m_nLoopCount;

	IDecoder* m_pSoundFile;

	void BuffersShouldBeFilled(); // all
	bool BufferShouldBeFilledAndQueued(std::pair<ALuint, ALuint>*); // two (left-right)
	void FlagAsToBeProcessed(bool close = false);
	bool QueueBuffers();

	bool HasSource();
	void SetPosition(int i, float x, float y, float z);
	void SetPitch(float pitch);
	void SetGain(float gain);
	void Pause();
	void SetPlay(bool state);

	bool FillBuffer(ALuint* alBuffer);
	int32_t FillBuffers();
	void ClearBuffers();
	//public:
	static void Initialise();
	static void Terminate();

	CStream(ALuint* sources, ALuint (&buffers)[NUM_STREAMBUFFERS]);
	~CStream();
	void Delete();
	bool Open(const char* filename, uint32_t overrideSampleRate = 32000);
	void Close();

	bool IsOpened();
	bool IsPlaying();
	void SetPause(bool bPause);
	void SetVolume(uint32_t nVol);
	void SetPan(uint8_t nPan);
	void SetPosMS(uint32_t nPos);
	uint32_t GetPosMS();
	uint32_t GetLengthMS();

	bool Setup(bool imSureQueueIsEmpty = false, bool lock = true);
	void Start();
	void Stop();
	void Update();
	void SetLoopCount(int32_t);

	void ProviderInit();
	void ProviderTerm();
};
