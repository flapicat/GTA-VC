#pragma once
#include "common.h"
#include "config.h"

enum
{
	CARGEN_MAXACTUALLIMIT = 100
};

class CCarGenerator
{
	int32_t m_nModelIndex;
	CVector m_vecPos;
	float m_fAngle;
	int16_t m_nColor1;
	int16_t m_nColor2;
	uint8_t m_bForceSpawn;
	uint8_t m_nAlarm;
	uint8_t m_nDoorlock;
	int16_t m_nMinDelay;
	int16_t m_nMaxDelay;
	uint32_t m_nTimer;
	int32_t m_nVehicleHandle;
	uint16_t m_nUsesRemaining;
	bool m_bIsBlocking;

public:
	void SwitchOff();
	void SwitchOn();
	uint32_t CalcNextGen();
	void DoInternalProcessing();
	void Process();
	void Setup(float x, float y, float z, float angle, int32_t mi, int16_t color1, int16_t color2, uint8_t force, uint8_t alarm, uint8_t lock,
	           uint16_t min_delay, uint16_t max_delay);
	bool CheckForBlockage(int32_t mi);
	bool CheckIfWithinRangeOfAnyPlayers();
	void SetUsesRemaining(uint16_t uses) { m_nUsesRemaining = uses; }
};

class CTheCarGenerators
{
public:
	static uint8_t ProcessCounter;
	static uint32_t NumOfCarGenerators;
	static CCarGenerator CarGeneratorArray[NUM_CARGENS];
	static uint8_t GenerateEvenIfPlayerIsCloseCounter;
	static uint32_t CurrentActiveCount;

	static void Process();
	static int32_t CreateCarGenerator(float x, float y, float z, float angle, int32_t mi, int16_t color1, int16_t color2, uint8_t force, uint8_t alarm,
	                                  uint8_t lock, uint16_t min_delay, uint16_t max_delay);
	static void Init();
	static void SaveAllCarGenerators(uint8_t*, uint32_t*);
	static void LoadAllCarGenerators(uint8_t*, uint32_t);
};
