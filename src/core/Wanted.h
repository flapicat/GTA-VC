#pragma once

#include "Crime.h"

class CEntity;
class CCopPed;

class CWanted
{
public:
	int32_t m_nChaos;
	int32_t m_nMinChaos;
	int32_t m_nLastUpdateTime;
	uint32_t m_nLastWantedLevelChange;
	uint32_t m_nLastTimeSuspended;
	float m_fCrimeSensitivity;
	uint8_t m_CurrentCops;
	uint8_t m_MaxCops;
	uint8_t m_MaximumLawEnforcerVehicles;
	uint8_t m_CopsBeatingSuspect;
	int16_t m_RoadblockDensity;
	uint8_t m_bIgnoredByCops : 1;
	uint8_t m_bIgnoredByEveryone : 1;
	uint8_t m_bSwatRequired : 1;
	uint8_t m_bFbiRequired : 1;
	uint8_t m_bArmyRequired : 1;
	int32_t m_nWantedLevel;
	int32_t m_nMinWantedLevel;
	CCrimeBeingQd m_aCrimes[16];
	CCopPed* m_pCops[10];

	static int32_t MaximumWantedLevel;
	static int32_t nMaximumWantedLevel;

public:
	void Initialise();
	bool AreMiamiViceRequired();
	bool AreSwatRequired();
	bool AreFbiRequired();
	bool AreArmyRequired();
	int32_t NumOfHelisRequired();
	void SetWantedLevel(int32_t);
	void SetWantedLevelNoDrop(int32_t level);
	int32_t GetWantedLevel() { return m_nWantedLevel; }
	void CheatWantedLevel(int32_t level);
	void RegisterCrime(eCrimeType type, const CVector& coors, uint32_t id, bool policeDoesntCare);
	void RegisterCrime_Immediately(eCrimeType type, const CVector& coors, uint32_t id, bool policeDoesntCare);
	void ClearQdCrimes();
	bool AddCrimeToQ(eCrimeType type, int32_t id, const CVector& pos, bool reported, bool policeDoesntCare);
	void ReportCrimeNow(eCrimeType type, const CVector& coors, bool policeDoesntCare);
	void UpdateWantedLevel();
	void Reset();
	void ResetPolicePursuit();
	void UpdateCrimesQ();
	void Update();

	void Suspend();

	bool IsIgnored() { return m_bIgnoredByCops || m_bIgnoredByEveryone; }

	static int32_t WorkOutPolicePresence(CVector posn, float radius);
	static void SetMaximumWantedLevel(int32_t level);
};

VALIDATE_SIZE(CWanted, 0x204);
