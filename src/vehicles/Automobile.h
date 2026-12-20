#pragma once

#include "Vehicle.h"
#include "DamageManager.h"
#include "Door.h"
#include "Skidmarks.h"

class CObject;

enum
{
	CARWHEEL_FRONT_LEFT,
	CARWHEEL_REAR_LEFT,
	CARWHEEL_FRONT_RIGHT,
	CARWHEEL_REAR_RIGHT
};

class CAutomobile : public CVehicle
{
public:
	CDamageManager Damage;
	CDoor Doors[6];
	RwFrame* m_aCarNodes[NUM_CAR_NODES];
	CColPoint m_aWheelColPoints[4];
	float m_aSuspensionSpringRatio[4];
	float m_aSuspensionSpringRatioPrev[4];
	float m_aWheelTimer[4]; // set to 4.0 when wheel is touching ground, then decremented
	float m_auto_unused1;
	eSkidmarkType m_aWheelSkidmarkType[4];
	bool m_aWheelSkidmarkBloody[4];
	bool m_aWheelSkidmarkUnk[4];
	float m_aWheelRotation[4];
	float m_aWheelPosition[4];
	float m_aWheelSpeed[4];
	uint8_t m_auto_unused2;
	uint8_t bTaxiLight : 1;
	uint8_t bFixedColour : 1;
	uint8_t bBigWheels : 1;
	uint8_t bWaterTight : 1; // no damage for non-player peds
	uint8_t bNotDamagedUpsideDown : 1;
	uint8_t bMoreResistantToDamage : 1;
	uint8_t bTankDetonateCars : 1;
	uint8_t bStuckInSand : 1;
	uint8_t bHeliDestroyed : 1;
	int16_t m_doingBurnout;
	uint16_t m_hydraulicState;
	uint32_t m_nBusDoorTimerEnd;
	uint32_t m_nBusDoorTimerStart;
	float m_aSuspensionSpringLength[4];
	float m_aSuspensionLineLength[4];
	float m_fHeightAboveRoad;
	float m_fTraction;
	float m_fTireTemperature;
	float m_fOrientation; // for heli and plane go-to
	float m_fPlaneSteer; // related to the above
	float m_fVelocityChangeForAudio;
	float m_randomValues[6]; // used for what?
	float m_fFireBlowUpTimer;
	CPhysical* m_aGroundPhysical[4]; // physicals touching wheels
	CVector m_aGroundOffset[4]; // from ground object to colpoint
	CEntity* m_pSetOnFireEntity;
	float m_weaponDoorTimerLeft; // still don't know what exactly this is
	float m_weaponDoorTimerRight;
	float m_fCarGunLR;
	float m_fCarGunUD;
	float m_fHeliOrientation;
	float m_fPropellerRotation;
	uint8_t stuff4[4];
	uint8_t m_nWheelsOnGround;
	uint8_t m_nDriveWheelsOnGround;
	uint8_t m_nDriveWheelsOnGroundPrev;
	float m_fGasPedalAudio;
	tWheelState m_aWheelState[4];

	static bool m_sAllTaxiLights;

	CAutomobile(int32_t id, uint8_t CreatedBy);

	// from CEntity
	void SetModelIndex(uint32_t id);
	void ProcessControl();
	void Teleport(CVector v);
	void PreRender();
	void Render();

	// from CPhysical
	int32_t ProcessEntityCollision(CEntity* ent, CColPoint* colpoints);

	// from CVehicle
	void ProcessControlInputs(uint8_t);
	void GetComponentWorldPosition(int32_t component, CVector& pos);
	bool IsComponentPresent(int32_t component);
	void SetComponentRotation(int32_t component, CVector rotation);
	void OpenDoor(int32_t component, eDoors door, float openRatio);
	void ProcessOpenDoor(uint32_t, uint32_t, float);
	bool IsDoorReady(eDoors door);
	bool IsDoorFullyOpen(eDoors door);
	bool IsDoorClosed(eDoors door);
	bool IsDoorMissing(eDoors door);
	bool IsDoorReady(uint32_t door);
	bool IsDoorMissing(uint32_t door);
	bool IsOpenTopCar();
	void RemoveRefsToVehicle(CEntity* ent);
	void BlowUpCar(CEntity* ent);
	bool SetUpWheelColModel(CColModel* colModel);
	void BurstTyre(uint8_t tyre, bool applyForces);
	bool IsRoomForPedToLeaveCar(uint32_t component, CVector* doorOffset);
	float GetHeightAboveRoad();
	void PlayCarHorn();

	void FireTruckControl();
	void TankControl();
	void HydraulicControl();
	void VehicleDamage(float impulse, uint16_t damagedPiece);
	void ProcessBuoyancy();
	void DoDriveByShootings();
	void DoHoverSuspensionRatios();
	int32_t RcbanditCheckHitWheels();
	int32_t RcbanditCheck1CarWheels(CPtrList& list);
	void PlaceOnRoadProperly();
	void dmgDrawCarCollidingParticles(const CVector& pos, float amount);
	void AddDamagedVehicleParticles();
	int32_t AddWheelDirtAndWater(CColPoint* colpoint, uint32_t belowEffectSpeed);
	void PlayHornIfNecessary();
	void ResetSuspension();
	void SetupSuspensionLines();
	void ScanForCrimes();
	void BlowUpCarsInPath();
	bool HasCarStoppedBecauseOfLight();
	void SetBusDoorTimer(uint32_t timer, uint8_t type);
	void ProcessAutoBusDoors();
	void ProcessSwingingDoor(int32_t component, eDoors door);
	void SetupDamageAfterLoad();
	CObject* SpawnFlyingComponent(int32_t component, uint32_t type);
	CObject* RemoveBonnetInPedCollision();
	void SetPanelDamage(int32_t component, ePanels panel, bool noFlyingComponents = false);
	void SetBumperDamage(int32_t component, ePanels panel, bool noFlyingComponents = false);
	void SetDoorDamage(int32_t component, eDoors door, bool noFlyingComponents = false);

	void TellHeliToGoToCoors(float x, float y, float z, uint8_t speed);
	void TellPlaneToGoToCoors(float x, float y, float z, uint8_t speed);
	void SetHeliOrientation(float orient) { m_fHeliOrientation = orient; }
	void ClearHeliOrientation() { m_fHeliOrientation = -1.0f; }

	void Fix();
	void SetComponentVisibility(RwFrame* frame, uint32_t flags);
	void SetupModelNodes();
	void SetTaxiLight(bool light);
	bool GetAllWheelsOffGround();
	void HideAllComps();
	void ShowAllComps();
	void ReduceHornCounter();

	void PopBoot();
	void PopBootUsingPhysics();
	void CloseAllDoors();
	CPed* KnockPedOutCar(eWeaponType weapon, uint16_t door, CPed* ped);

	virtual void Save(uint8_t*& buf);
	virtual void Load(uint8_t*& buf);
	static const uint32_t nSaveStructSize;

	static void SetAllTaxiLights(bool set);
};

extern CVector vecHunterGunPos;
extern bool bAllCarCheat;
