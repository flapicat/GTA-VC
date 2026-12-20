#pragma once

#include "Ped.h"

class CPad;
class CCopPed;
class CWanted;

class CPlayerPed : public CPed
{
public:
	CWanted* m_pWanted;
	CCopPed* m_pArrestingCop;
	float m_fMoveSpeed;
	float m_fCurrentStamina;
	float m_fMaxStamina;
	float m_fStaminaProgress;
	int8_t m_nSelectedWepSlot;
	bool m_bSpeedTimerFlag;
	uint8_t m_nEvadeAmount;
	uint32_t m_nSpeedTimer; // m_nStandStillTimer?
	uint32_t m_nHitAnimDelayTimer; // m_nShotDelay?
	float m_fAttackButtonCounter;
	bool m_bHaveTargetSelected; // may have better name
	CEntity* m_pEvadingFrom; // is this CPhysical?
	int32_t m_nTargettableObjects[4];
	uint32_t m_nAdrenalineTime;
	uint8_t m_nDrunkenness; // Needed to work out whether we lost target this frame
	uint8_t m_nFadeDrunkenness;
	uint8_t m_nDrunkCountdown; //countdown in frames when the drunk effect ends
	bool m_bAdrenalineActive;
	bool m_bHasLockOnTarget;
	bool m_bCanBeDamaged;
	bool m_bNoPosForMeleeAttack;
	bool unk1;
	CVector m_vecSafePos[6]; // safe places from the player, for example behind a tree
	CPed* m_pPedAtSafePos[6];
	CPed* m_pMeleeList[6]; // reachable peds at each direction(6)
	int16_t m_nAttackDirToCheck;
	float m_fWalkAngle; //angle between heading and walking direction
	float m_fFPSMoveHeading;
	RpAtomic* m_pMinigunTopAtomic; //atomic for the spinning part of the minigun model
	float m_fGunSpinSpeed; // for minigun
	float m_fGunSpinAngle;
	unsigned int m_nPadDownPressedInMilliseconds;
	unsigned int m_nLastBusFareCollected;
	bool m_bFreeAimActive;
	CVector m_cachedCamSource;
	CVector m_cachedCamFront;
	CVector m_cachedCamUp;

	static bool bDontAllowWeaponChange;
	static bool bDebugPlayerInfo;

	CPlayerPed();
	~CPlayerPed();
	void SetMoveAnim() {};

	void ReApplyMoveAnims();
	void ClearWeaponTarget();
	void SetWantedLevel(int32_t level);
	void SetWantedLevelNoDrop(int32_t level);
	void KeepAreaAroundPlayerClear();
	void AnnoyPlayerPed(bool);
	void MakeChangesForNewWeapon(int32_t);
	void MakeChangesForNewWeapon(eWeaponType);
	void SetInitialState();
	void ProcessControl();
	void ClearAdrenaline();
	void UseSprintEnergy();
	class CPlayerInfo* GetPlayerInfoForThisPlayerPed();
	void SetRealMoveAnim();
	void RestoreSprintEnergy(float);
	float DoWeaponSmoothSpray();
	void DoStuffToGoOnFire();
	bool DoesTargetHaveToBeBroken(CVector, CWeapon*);
	void RunningLand(CPad*);
	bool IsThisPedAnAimingPriority(CPed*);
	void PlayerControlSniper(CPad*);
	void PlayerControlM16(CPad*);
	void PlayerControlFighter(CPad*);
	void ProcessWeaponSwitch(CPad*);
	void MakeObjectTargettable(int32_t);
	void PlayerControl1stPersonRunAround(CPad* padUsed);
	void EvaluateNeighbouringTarget(CEntity*, CEntity**, float*, float, float, bool, bool);
	void EvaluateTarget(CEntity*, CEntity**, float*, float, float, bool);
	bool FindNextWeaponLockOnTarget(CEntity*, bool);
	bool FindWeaponLockOnTarget();
	void ProcessAnimGroups();
	void ProcessPlayerWeapon(CPad*);
	void PlayerControlZelda(CPad*);
	bool DoesPlayerWantNewWeapon(eWeaponType, bool);
	void PlayIdleAnimations(CPad*);
	void RemovePedFromMeleeList(CPed*);
	void GetMeleeAttackCoords(CVector&, int8_t, float);
	int32_t FindMeleeAttackPoint(CPed*, CVector&, uint32_t&);
	bool CanIKReachThisTarget(CVector, CWeapon*, bool);
	void RotatePlayerToTrackTarget();
	bool MovementDisabledBecauseOfTargeting();
	void FindNewAttackPoints();
	void SetNearbyPedsToInteractWithPlayer();
	void UpdateMeleeAttackers();

	static void SetupPlayerPed(int32_t);
	static void DeactivatePlayerPed(int32_t);
	static void ReactivatePlayerPed(int32_t);

	virtual void Save(uint8_t*& buf);
	virtual void Load(uint8_t*& buf);

	static const uint32_t nSaveStructSize;
};

//VALIDATE_SIZE(CPlayerPed, 0x5F0);
