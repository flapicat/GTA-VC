#pragma once

#include "oal/oal_utils.h"
#include <AL/al.h>
#include <AL/alext.h>
#include <AL/efx.h>

class CChannel
{
	uint8_t id;
	bool bIs2DDefault;
	bool bForce2D;
	uint8_t Pan;
	float Pitch, Gain;
	float Mix;
	void* Data;
	size_t DataSize;
	uint32_t Frequency;
	float Position[3];
	float Distances[2];
	ALint LoopPoints[2];

public:
	static void InitChannels();
	static void DestroyChannels();

	CChannel();
	void SetDefault();
	void Reset();
	void Init(uint32_t _id, bool Is2D = false);
	void Term();
	void Start();
	void Stop();
	bool HasSource();
	bool IsUsed();
	void SetPitch(float pitch);
	void SetGain(float gain);
	void SetVolume(uint32_t vol);
	void SetSampleData(void* _data, size_t _DataSize, uint32_t freq);
	void SetCurrentFreq(uint32_t freq);
	void SetLoopCount(uint32_t count);
	void SetLoopPoints(ALint start, ALint end);
	void SetPosition(float x, float y, float z);
	void SetDistances(float max, float min);
	void SetPan(uint8_t pan);
	void ClearBuffer();
	void SetReverbMix(ALuint slot, float mix);
	void UpdateReverb(ALuint slot);
};
