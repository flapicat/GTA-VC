#pragma once

#include "ColModel.h"
#include "Lists.h"

enum eWastedBustedState
{
	WBSTATE_PLAYING,
	WBSTATE_WASTED,
	WBSTATE_BUSTED,
	WBSTATE_FAILED_CRITICAL_MISSION,
};

enum eBustedAudioState
{
	BUSTEDAUDIO_NONE,
	BUSTEDAUDIO_LOADING,
	BUSTEDAUDIO_DONE
};

class CEntity;
class CPed;
class CVehicle;
class CPlayerPed;
class CCivilianPed;

class CPlayerInfo
{
public:
	CPlayerPed* m_pPed;
	CVehicle* m_pRemoteVehicle;
	CColModel m_ColModel;
	CVehicle* m_pVehicleEx; // vehicle using the col model above
	char m_aPlayerName[70];
	int32_t m_nMoney;
	int32_t m_nVisibleMoney;
	int32_t m_nCollectedPackages;
	int32_t m_nTotalPackages;
	uint32_t m_nLastBumpPlayerCarTimer;
	uint32_t m_nUnusedTaxiTimer;
	bool m_bUnusedTaxiThing;
	uint32_t m_nNextSexFrequencyUpdateTime;
	uint32_t m_nNextSexMoneyUpdateTime;
	int32_t m_nSexFrequency;
	CCivilianPed* m_pHooker;
	int8_t m_WBState; // eWastedBustedState
	uint32_t m_nWBTime;
	bool m_bInRemoteMode;
	bool field_D5;
	bool field_D6;
	uint32_t m_nTimeLostRemoteCar;
	uint32_t m_nTimeLastHealthLoss;
	uint32_t m_nTimeLastArmourLoss;
	uint32_t m_nTimeTankShotGun;
	int32_t m_nUpsideDownCounter;
	int32_t field_EC;
	int32_t m_nTimeCarSpentOnTwoWheels;
	float m_nDistanceCarTravelledOnTwoWheels;
	int32_t m_nTimeNotFullyOnGround;
	int32_t m_nTimeSpentOnWheelie;
	float m_nDistanceTravelledOnWheelie;
	int32_t m_nTimeSpentOnStoppie;
	float m_nDistanceTravelledOnStoppie;
	int32_t m_nCancelWheelStuntTimer;
	int32_t m_nLastTimeCarSpentOnTwoWheels;
	float m_nLastDistanceCarTravelledOnTwoWheels;
	int32_t m_nLastTimeSpentOnWheelie;
	float m_nLastDistanceTravelledOnWheelie;
	int32_t m_nLastTimeSpentOnStoppie;
	float m_nLastDistanceTravelledOnStoppie;
	int16_t m_nTrafficMultiplier;
	int16_t field_12A;
	float m_fRoadDensity;
	uint32_t m_nPreviousTimeRewardedForExplosion;
	uint32_t m_nExplosionsSinceLastReward;
	uint32_t m_nHavocLevel;
	float m_fMediaAttention;
	bool m_bInfiniteSprint;
	bool m_bFastReload;
	bool m_bFireproof;
	uint8_t m_nMaxHealth;
	uint8_t m_nMaxArmour;
	bool m_bGetOutOfJailFree;
	bool m_bGetOutOfHospitalFree;
	bool m_bDriveByAllowed;
	uint8_t m_nBustedAudioStatus;
	int16_t m_nCurrentBustedAudio;
	char m_aSkinName[32];
	RwTexture* m_pSkinTexture;

	void MakePlayerSafe(bool);
	const CVector& GetPos();
	void Process();
	void KillPlayer();
	void ArrestPlayer();
	bool IsPlayerInRemoteMode();
	void PlayerFailedCriticalMission();
	void Clear();
	void BlowUpRCBuggy(bool);
	void CancelPlayerEnteringCars(CVehicle*);
	bool IsRestartingAfterDeath();
	bool IsRestartingAfterArrest();
	void EvaluateCarPosition(CEntity*, CPed*, float, float*, CVehicle**);
	void LoadPlayerInfo(uint8_t* buf, uint32_t size);
	void SavePlayerInfo(uint8_t* buf, uint32_t* size);
	void FindClosestCarSectorList(CPtrList&, CPed*, float, float, float, float, float*, CVehicle**);

	void LoadPlayerSkin();
	void SetPlayerSkin(const char* skin);
	void DeletePlayerSkin();
};

CPlayerPed* FindPlayerPed();
CVehicle* FindPlayerVehicle();
CVehicle* FindPlayerTrain();
CEntity* FindPlayerEntity();
CVector FindPlayerCoors();
const CVector& FindPlayerSpeed();
const CVector& FindPlayerCentreOfWorld(int32_t player);
const CVector& FindPlayerCentreOfWorld_NoSniperShift();
float FindPlayerHeading();
