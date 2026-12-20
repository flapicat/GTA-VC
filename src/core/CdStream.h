#pragma once

// IMPORTANT: this file has to be includable from C,
// so no custom types like int32_t &c.

#define CDSTREAM_SECTOR_SIZE 2048

#define _GET_INDEX(a) (a >> 24)
#define _GET_OFFSET(a) (a & 0xFFFFFF)

#ifdef __cplusplus
extern "C" {
#endif

// These have to match IOP and also some SCE defines
enum
{
	STREAM_NONE = 0,
	STREAM_SUCCESS = 1,
	STREAM_READING = 0xFF,
	STREAM_ERROR = 0xFE, // SCECdErREADCFR
	STREAM_ERROR_NOCD = 0xFD, // SCECdErREADCF
	STREAM_ERROR_WRONGCD = 0xFC,
	STREAM_ERROR_OPENCD = 0xFB,
	STREAM_WAITING = 0xFA
};

void CdStreamInit(int numChannels);
int CdStreamRead(int channel, void* buffer, unsigned int offset, unsigned int size);
int CdStreamGetStatus(int channel);
int CdStreamGetLastPosn();
int CdStreamSync(int channel);

typedef struct Queue Queue;
struct Queue
{
	int32_t* items;
	int32_t head;
	int32_t tail;
	int32_t size;
};

VALIDATE_SIZE(Queue, 0x10);

void CdStreamShutdown();
// on IOP on PS2
void CdStreamInitThread();
void AddToQueue(Queue* queue, int item);
int32_t GetFirstInQueue(Queue* queue);
void RemoveFirstInQueue(Queue* queue);

// not on PS2 at all
uint32_t GetGTA3ImgSize();
bool CdStreamAddImage(char const* path);
char* CdStreamGetImageName(int cd);
void CdStreamRemoveImages();
int32_t CdStreamGetNumImages();

#ifdef __cplusplus
}
#endif
