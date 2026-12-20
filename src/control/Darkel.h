#pragma once

#include "ModelIndices.h"
#include "WeaponType.h"

class CVehicle;
class CPed;

enum
{
	KILLFRENZY_NONE,
	KILLFRENZY_ONGOING,
	KILLFRENZY_PASSED,
	KILLFRENZY_FAILED,
};

class CDarkel
{
private:
	static int32_t TimeLimit;
	static int32_t PreviousTime;
	static int32_t TimeOfFrenzyStart;
	static int32_t WeaponType;
	static int32_t AmmoInterruptedWeapon;
	static int32_t KillsNeeded;
	static int32_t InterruptedWeaponType;
	static int32_t InterruptedWeaponSelected;
	static bool bStandardSoundAndMessages;
	static bool bNeedHeadShot;
	static bool bProperKillFrenzy;
	static uint16_t Status;
	static uint16_t RegisteredKills[NUM_DEFAULT_MODELS];
	static int32_t ModelToKill;
	static int32_t ModelToKill2;
	static int32_t ModelToKill3;
	static int32_t ModelToKill4;
	static wchar* pStartMessage;

public:
	static uint8_t CalcFade(uint32_t time, uint32_t min, uint32_t max);
	static void DrawMessages();
	static bool FrenzyOnGoing();
	static void Init();
	static uint16_t QueryModelsKilledByPlayer(int32_t modelId);
	static uint16_t ReadStatus();
	static void RegisterCarBlownUpByPlayer(CVehicle* vehicle);
	static void RegisterKillByPlayer(CPed* victim, eWeaponType weapontype, bool headshot = false);
	static void RegisterKillNotByPlayer(CPed* victim, eWeaponType weapontype);
	static void ResetModelsKilledByPlayer();
	static void ResetOnPlayerDeath();
	static void StartFrenzy(eWeaponType weaponType, int32_t time, uint16_t kill, int32_t modelId0, wchar* text, int32_t modelId2, int32_t modelId3,
	                        int32_t modelId4, bool standardSound, bool needHeadShot);
	static void Update();
	static void DealWithWeaponChangeAtEndOfFrenzy();
};
