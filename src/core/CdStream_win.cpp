#define WITHWINDOWS
#include "common.h"

#include "CdStream.h"
#include "MemoryMgr.h"

struct CdReadInfo
{
	uint32_t nSectorOffset;
	uint32_t nSectorsToRead;
	void* pBuffer;
	char field_C;
	bool bLocked;
	bool bReading;
	int32_t nStatus;
	HANDLE pDoneSemaphore; // used for CdStreamSync
	HANDLE hFile;
	OVERLAPPED Overlapped;
};

VALIDATE_SIZE(CdReadInfo, 0x30);

char gCdImageNames[MAX_CDIMAGES + 1][64];
int32_t gNumImages;
int32_t gNumChannels;

HANDLE gImgFiles[MAX_CDIMAGES];

HANDLE _gCdStreamThread;
HANDLE gCdStreamSema; // released when we have new thing to read(so channel is set)
DWORD _gCdStreamThreadId;

CdReadInfo* gpReadInfo;
Queue gChannelRequestQ;

int32_t lastPosnRead;

BOOL _gbCdStreamOverlapped;
BOOL _gbCdStreamAsync;
DWORD _gdwCdStreamFlags;

DWORD WINAPI CdStreamThread(LPVOID lpThreadParameter);

void CdStreamInitThread()
{
	SetLastError(0);

	if (gNumChannels > 0)
	{
		for (int32_t i = 0; i < gNumChannels; i++)
		{
			gpReadInfo[i].pDoneSemaphore = CreateSemaphore(nullptr, 0, 2, nullptr);

			if (gpReadInfo[i].pDoneSemaphore == nullptr)
			{
				printf("%s: failed to create sync semaphore\n", "cdvd_stream");
				ASSERT(0);
				return;
			}
		}
	}

	gChannelRequestQ.items = (int32_t*)LocalAlloc(LMEM_ZEROINIT, sizeof(int32_t) * (gNumChannels + 1));
	gChannelRequestQ.head = 0;
	gChannelRequestQ.tail = 0;
	gChannelRequestQ.size = gNumChannels + 1;
	ASSERT(gChannelRequestQ.items != nullptr);

	gCdStreamSema = CreateSemaphore(nullptr, 0, 5, nullptr);

	if (gCdStreamSema == nullptr)
	{
		printf("%s: failed to create stream semaphore\n", "cdvd_stream");
		ASSERT(0);
		return;
	}

	_gCdStreamThread = CreateThread(nullptr, 64 * 1024 /*64KB*/, CdStreamThread, nullptr, CREATE_SUSPENDED, &_gCdStreamThreadId);

	if (_gCdStreamThread == nullptr)
	{
		printf("%s: failed to create streaming thread\n", "cdvd_stream");
		ASSERT(0);
		return;
	}

	SetThreadPriority(_gCdStreamThread, GetThreadPriority(GetCurrentThread()) - 1);

	ResumeThread(_gCdStreamThread);
}

void CdStreamInit(int32_t numChannels)
{
	DWORD SectorsPerCluster;
	DWORD BytesPerSector;
	DWORD NumberOfFreeClusters;
	DWORD TotalNumberOfClusters;

	GetDiskFreeSpace(nullptr, &SectorsPerCluster, &BytesPerSector, &NumberOfFreeClusters, &TotalNumberOfClusters);

	_gdwCdStreamFlags = 0;

	_gbCdStreamOverlapped = TRUE;

	_gdwCdStreamFlags |= FILE_FLAG_OVERLAPPED;

	_gbCdStreamAsync = FALSE;

	void* pBuffer = (void*)RwMallocAlign(CDSTREAM_SECTOR_SIZE, BytesPerSector);
	ASSERT(pBuffer != nullptr);

	SetLastError(0);

	gNumImages = 0;

	gNumChannels = numChannels;

	gpReadInfo = (CdReadInfo*)LocalAlloc(LMEM_ZEROINIT, sizeof(CdReadInfo) * numChannels);
	ASSERT(gpReadInfo != nullptr);

	debug("%s: read info %p\n", "cdvd_stream", gpReadInfo);

	CdStreamAddImage("MODELS\\GTA3.IMG");

	int32_t nStatus = CdStreamRead(0, pBuffer, 0, 1);

	CdStreamRemoveImages();

	if (nStatus == STREAM_SUCCESS)
	{
		_gbCdStreamAsync = TRUE;

		debug("Using async loading for streaming\n");
	}
	else
	{
		_gdwCdStreamFlags &= ~FILE_FLAG_OVERLAPPED;

		_gbCdStreamOverlapped = FALSE;

		_gbCdStreamAsync = TRUE;

		debug("Using sync loading for streaming\n");
	}

	CdStreamInitThread();

	ASSERT(pBuffer != nullptr);
	RwFreeAlign(pBuffer);
}

uint32_t GetGTA3ImgSize()
{
	ASSERT(gImgFiles[0] != nullptr);
	return (uint32_t)GetFileSize(gImgFiles[0], nullptr);
}

void CdStreamShutdown()
{
	if (_gbCdStreamAsync)
	{
		LocalFree(gChannelRequestQ.items);
		CloseHandle(gCdStreamSema);
		CloseHandle(_gCdStreamThread);

		for (int32_t i = 0; i < gNumChannels; i++)
			CloseHandle(gpReadInfo[i].pDoneSemaphore);
	}

	LocalFree(gpReadInfo);
}

int32_t CdStreamRead(int32_t channel, void* buffer, uint32_t offset, uint32_t size)
{
	ASSERT(channel < gNumChannels);
	ASSERT(buffer != nullptr);

	lastPosnRead = size + offset;

	ASSERT(_GET_INDEX(offset) < MAX_CDIMAGES);
	HANDLE hImage = gImgFiles[_GET_INDEX(offset)];
	ASSERT(hImage != nullptr);

	CdReadInfo* pChannel = &gpReadInfo[channel];
	ASSERT(pChannel != nullptr);

	pChannel->hFile = hImage;

	SetLastError(0);

	if (_gbCdStreamAsync)
	{
		if (pChannel->nSectorsToRead != 0 || pChannel->bReading)
			return STREAM_NONE;

		pChannel->nStatus = STREAM_NONE;
		pChannel->nSectorOffset = _GET_OFFSET(offset);
		pChannel->nSectorsToRead = size;
		pChannel->pBuffer = buffer;
		pChannel->bLocked = 0;

		AddToQueue(&gChannelRequestQ, channel);

		if (!ReleaseSemaphore(gCdStreamSema, 1, nullptr))
			printf("Signal Sema Error\n");

		return STREAM_SUCCESS;
	}

	if (_gbCdStreamOverlapped)
	{
		ASSERT(channel < gNumChannels);
		CdReadInfo* pChannel = &gpReadInfo[channel];
		ASSERT(pChannel != nullptr);

		pChannel->Overlapped.Offset = _GET_OFFSET(offset) * CDSTREAM_SECTOR_SIZE;

		if (!ReadFile(hImage, buffer, size * CDSTREAM_SECTOR_SIZE, nullptr, &pChannel->Overlapped) && GetLastError() != ERROR_IO_PENDING)
			return STREAM_NONE;
		else
			return STREAM_SUCCESS;
	}

	LARGE_INTEGER liDistanceToMove;
	liDistanceToMove.QuadPart = _GET_OFFSET(offset);
	liDistanceToMove.QuadPart *= CDSTREAM_SECTOR_SIZE;
	SetFilePointerEx(hImage, liDistanceToMove, nullptr, FILE_BEGIN);

	DWORD NumberOfBytesRead;

	if (!ReadFile(hImage, buffer, size * CDSTREAM_SECTOR_SIZE, &NumberOfBytesRead, nullptr))
		return STREAM_NONE;
	else
		return STREAM_SUCCESS;
}

int32_t CdStreamGetStatus(int32_t channel)
{
	ASSERT(channel < gNumChannels);
	CdReadInfo* pChannel = &gpReadInfo[channel];
	ASSERT(pChannel != nullptr);

	if (_gbCdStreamAsync)
	{
		if (pChannel->bReading)
			return STREAM_READING;

		if (pChannel->nSectorsToRead != 0)
			return STREAM_WAITING;

		if (pChannel->nStatus != STREAM_NONE)
		{
			int32_t status = pChannel->nStatus;

			pChannel->nStatus = STREAM_NONE;

			return status;
		}

		return STREAM_NONE;
	}

	if (_gbCdStreamOverlapped)
	{
		ASSERT(pChannel->hFile != nullptr);
		if (WaitForSingleObjectEx(pChannel->hFile, 0, TRUE) == WAIT_OBJECT_0)
			return STREAM_NONE;
		else
			return STREAM_READING;
	}

	return STREAM_NONE;
}

int32_t CdStreamGetLastPosn()
{
	return lastPosnRead;
}

// wait for channel to finish reading
int32_t CdStreamSync(int32_t channel)
{
	ASSERT(channel < gNumChannels);
	CdReadInfo* pChannel = &gpReadInfo[channel];
	ASSERT(pChannel != nullptr);

	if (_gbCdStreamAsync)
	{
		if (pChannel->nSectorsToRead != 0)
		{
			pChannel->bLocked = true;

			ASSERT(pChannel->pDoneSemaphore != nullptr);

			// Deadlock fix 1
			// This is while loop on Posix streamer, for spurious wakeups
			if (pChannel->bLocked && pChannel->nSectorsToRead != 0)
			{
				WaitForSingleObject(pChannel->pDoneSemaphore, INFINITE);
			}
			pChannel->bLocked = false;
		}

		pChannel->bReading = false;

		return pChannel->nStatus;
	}

	DWORD NumberOfBytesTransferred;

	if (_gbCdStreamOverlapped && pChannel->hFile)
	{
		ASSERT(pChannel->hFile != nullptr);
		// Beware: This is blocking call (because of last parameter)
		if (GetOverlappedResult(pChannel->hFile, &pChannel->Overlapped, &NumberOfBytesTransferred, TRUE))
			return STREAM_NONE;
		else
			return STREAM_ERROR;
	}

	return STREAM_NONE;
}

void AddToQueue(Queue* queue, int32_t item)
{
	ASSERT(queue != nullptr);
	ASSERT(queue->items != nullptr);
	queue->items[queue->tail] = item;

	queue->tail = (queue->tail + 1) % queue->size;

	if (queue->head == queue->tail)
		debug("Queue is full\n");
}

int32_t GetFirstInQueue(Queue* queue)
{
	ASSERT(queue != nullptr);
	if (queue->head == queue->tail)
		return -1;

	ASSERT(queue->items != nullptr);
	return queue->items[queue->head];
}

void RemoveFirstInQueue(Queue* queue)
{
	ASSERT(queue != nullptr);
	if (queue->head == queue->tail)
	{
		debug("Queue is empty\n");
		return;
	}

	queue->head = (queue->head + 1) % queue->size;
}

DWORD
WINAPI CdStreamThread(LPVOID lpThreadParameter)
{
	debug("Created cdstream thread\n");

	while (true)
	{
		WaitForSingleObject(gCdStreamSema, INFINITE);

		int32_t channel = GetFirstInQueue(&gChannelRequestQ);
		ASSERT(channel < gNumChannels);

		CdReadInfo* pChannel = &gpReadInfo[channel];
		ASSERT(pChannel != nullptr);

		pChannel->bReading = true;

		if (pChannel->nStatus == STREAM_NONE)
		{
			if (_gbCdStreamOverlapped)
			{
				pChannel->Overlapped.Offset = pChannel->nSectorOffset * CDSTREAM_SECTOR_SIZE;

				ASSERT(pChannel->hFile != nullptr);
				ASSERT(pChannel->pBuffer != nullptr);

				DWORD NumberOfBytesTransferred;

				if (ReadFile(pChannel->hFile, pChannel->pBuffer, pChannel->nSectorsToRead * CDSTREAM_SECTOR_SIZE, nullptr, &pChannel->Overlapped))
				{
					pChannel->nStatus = STREAM_NONE;
				}
				// Beware: This is blocking call (because of last parameter)
				else if (GetLastError() == ERROR_IO_PENDING && GetOverlappedResult(pChannel->hFile, &pChannel->Overlapped, &NumberOfBytesTransferred, TRUE))
				{
					pChannel->nStatus = STREAM_NONE;
				}
				else
				{
					pChannel->nStatus = STREAM_ERROR;
				}
			}
			else
			{
				ASSERT(pChannel->hFile != nullptr);
				ASSERT(pChannel->pBuffer != nullptr);

				SetFilePointer(pChannel->hFile, pChannel->nSectorOffset * CDSTREAM_SECTOR_SIZE, nullptr, FILE_BEGIN);

				DWORD NumberOfBytesRead;
				if (ReadFile(pChannel->hFile, pChannel->pBuffer, pChannel->nSectorsToRead * CDSTREAM_SECTOR_SIZE, &NumberOfBytesRead, nullptr))
				{
					pChannel->nStatus = STREAM_NONE;
				}
			}
		}

		RemoveFirstInQueue(&gChannelRequestQ);

		pChannel->nSectorsToRead = 0;

		if (pChannel->bLocked)
		{
			ASSERT(pChannel->pDoneSemaphore != nullptr);
			// Deadlock fix 2
			pChannel->bLocked = 0;
			ReleaseSemaphore(pChannel->pDoneSemaphore, 1, nullptr);
		}

		pChannel->bReading = false;
	}
}

bool CdStreamAddImage(char const* path)
{
	ASSERT(path != nullptr);
	ASSERT(gNumImages < MAX_CDIMAGES);

	SetLastError(0);

	gImgFiles[gNumImages] =
	    CreateFile(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, _gdwCdStreamFlags | FILE_FLAG_RANDOM_ACCESS | FILE_ATTRIBUTE_READONLY, nullptr);

	ASSERT(gImgFiles[gNumImages] != nullptr);
	if (gImgFiles[gNumImages] == nullptr)
		return false;

	strcpy(gCdImageNames[gNumImages], path);

	gNumImages++;

	return true;
}

char* CdStreamGetImageName(int32_t cd)
{
	ASSERT(cd < MAX_CDIMAGES);
	if (gImgFiles[cd] != nullptr)
		return gCdImageNames[cd];

	return nullptr;
}

void CdStreamRemoveImages()
{
	for (int32_t i = 0; i < gNumChannels; i++)
		CdStreamSync(i);

	for (int32_t i = 0; i < gNumImages; i++)
	{
		SetLastError(0);

		CloseHandle(gImgFiles[i]);
		gImgFiles[i] = nullptr;
	}

	gNumImages = 0;
}

int32_t CdStreamGetNumImages()
{
	return gNumImages;
}
