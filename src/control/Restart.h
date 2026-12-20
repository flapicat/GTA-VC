#pragma once

#define NUM_RESTART_POINTS 8

class CRestart
{
public:
	static void AddPoliceRestartPoint(const CVector&, float);
	static void AddHospitalRestartPoint(const CVector&, float);
	static void OverrideNextRestart(const CVector&, float);

	static void FindClosestHospitalRestartPoint(const CVector&, CVector*, float*);
	static void FindClosestPoliceRestartPoint(const CVector&, CVector*, float*);
	static void Initialise();
	static void CancelOverrideRestart();

	static void LoadAllRestartPoints(uint8_t* buf, uint32_t size);
	static void SaveAllRestartPoints(uint8_t* buf, uint32_t* size);

	static uint8_t OverrideHospitalLevel;
	static uint8_t OverridePoliceStationLevel;
	static bool bFadeInAfterNextArrest;
	static bool bFadeInAfterNextDeath;

	static bool bOverrideRestart;
	static CVector OverridePosition;
	static float OverrideHeading;

	static CVector HospitalRestartPoints[NUM_RESTART_POINTS];
	static float HospitalRestartHeadings[NUM_RESTART_POINTS];
	static uint16_t NumberOfHospitalRestarts;

	static CVector PoliceRestartPoints[NUM_RESTART_POINTS];
	static float PoliceRestartHeadings[NUM_RESTART_POINTS];
	static uint16_t NumberOfPoliceRestarts;
};
