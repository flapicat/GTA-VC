#pragma once

#include "Physical.h"
#include "AutoPilot.h"
#include "ModelIndices.h"
#include "AnimationId.h"
#include "WeaponType.h"
#include "Collision.h"
#include "HandlingMgr.h"

class CPed;
class CPlayerPed;
class CCopPed;
class CFire;

enum
{
	RANDOM_VEHICLE = 1,
	MISSION_VEHICLE = 2,
	PARKED_VEHICLE = 3,
	PERMANENT_VEHICLE = 4,
};

enum eCarNodes
{
	CAR_WHEEL_RF = 1,
	CAR_WHEEL_RM,
	CAR_WHEEL_RB,
	CAR_WHEEL_LF,
	CAR_WHEEL_LM,
	CAR_WHEEL_LB,
	CAR_BUMP_FRONT,
	CAR_BUMP_REAR,
	CAR_WING_RF,
	CAR_WING_RR,
	CAR_DOOR_RF,
	CAR_DOOR_RR,
	CAR_WING_LF,
	CAR_WING_LR,
	CAR_DOOR_LF,
	CAR_DOOR_LR,
	CAR_BONNET,
	CAR_BOOT,
	CAR_WINDSCREEN,
	NUM_CAR_NODES,
};

enum
{
	CAR_DOOR_FLAG_UNKNOWN = 0x0,
	CAR_DOOR_FLAG_LF = 0x1,
	CAR_DOOR_FLAG_LR = 0x2,
	CAR_DOOR_FLAG_RF = 0x4,
	CAR_DOOR_FLAG_RR = 0x8
};

enum eCarLock
{
	CARLOCK_NOT_USED,
	CARLOCK_UNLOCKED,
	CARLOCK_LOCKED,
	CARLOCK_LOCKOUT_PLAYER_ONLY,
	CARLOCK_LOCKED_PLAYER_INSIDE,
	CARLOCK_LOCKED_INITIALLY,
	CARLOCK_FORCE_SHUT_DOORS,
	CARLOCK_LOCKED_BUT_CAN_BE_DAMAGED
};

enum eBombType
{
	CARBOMB_NONE,
	CARBOMB_TIMED,
	CARBOMB_ONIGNITION,
	CARBOMB_REMOTE,
	CARBOMB_TIMEDACTIVE,
	CARBOMB_ONIGNITIONACTIVE,
};

enum eDoors
{
	DOOR_BONNET = 0,
	DOOR_BOOT,
	DOOR_FRONT_LEFT,
	DOOR_FRONT_RIGHT,
	DOOR_REAR_LEFT,
	DOOR_REAR_RIGHT
};

enum ePanels
{
	VEHPANEL_FRONT_LEFT,
	VEHPANEL_FRONT_RIGHT,
	VEHPANEL_REAR_LEFT,
	VEHPANEL_REAR_RIGHT,
	VEHPANEL_WINDSCREEN,
	VEHBUMPER_FRONT,
	VEHBUMPER_REAR,
};

enum eLights
{
	VEHLIGHT_FRONT_LEFT,
	VEHLIGHT_FRONT_RIGHT,
	VEHLIGHT_REAR_LEFT,
	VEHLIGHT_REAR_RIGHT,
};

enum
{
	CAR_PIECE_BONNET = 1,
	CAR_PIECE_BOOT,
	CAR_PIECE_BUMP_FRONT,
	CAR_PIECE_BUMP_REAR,
	CAR_PIECE_DOOR_LF,
	CAR_PIECE_DOOR_RF,
	CAR_PIECE_DOOR_LR,
	CAR_PIECE_DOOR_RR,
	CAR_PIECE_WING_LF,
	CAR_PIECE_WING_RF,
	CAR_PIECE_WING_LR,
	CAR_PIECE_WING_RR,
	CAR_PIECE_WHEEL_LF,
	CAR_PIECE_WHEEL_RF,
	CAR_PIECE_WHEEL_LR,
	CAR_PIECE_WHEEL_RR,
	CAR_PIECE_WINDSCREEN,
};

enum tWheelState
{
	WHEEL_STATE_NORMAL, // standing still or rolling normally
	WHEEL_STATE_SPINNING, // rotating but not moving
	WHEEL_STATE_SKIDDING,
	WHEEL_STATE_FIXED, // not rotating
};

enum eFlightModel
{
	FLIGHT_MODEL_DODO,
	FLIGHT_MODEL_RCPLANE,
	FLIGHT_MODEL_RCHELI,
	FLIGHT_MODEL_SEAPLANE,
	FLIGHT_MODEL_PLANE_UNUSED,
	FLIGHT_MODEL_PLANE,
	FLIGHT_MODEL_HELI
};

enum eVehicleAppearance
{
	VEHICLE_APPEARANCE_NONE,
	VEHICLE_APPEARANCE_CAR,
	VEHICLE_APPEARANCE_BIKE,
	VEHICLE_APPEARANCE_HELI,
	VEHICLE_APPEARANCE_BOAT,
	VEHICLE_APPEARANCE_PLANE,
};

// TODO: what is this even?
enum eBikeWheelSpecial
{
	BIKE_WHEELSPEC_0, // both wheels on ground
	BIKE_WHEELSPEC_1, // rear wheel on ground
	BIKE_WHEELSPEC_2, // only front wheel on ground
	BIKE_WHEELSPEC_3, // can't happen
};

enum
{
	ROTOR_TOP = 3,
	ROTOR_FRONT = 4,
	ROTOR_RIGHT = 5,
	ROTOR_LEFT = 7,
	ROTOR_BACK = 8,
	ROTOR_BOTTOM = 9,
};

class CVehicle : public CPhysical
{
public:
	tHandlingData* pHandling;
	tFlyingHandlingData* pFlyingHandling;
	CAutoPilot AutoPilot;
	uint8_t m_currentColour1;
	uint8_t m_currentColour2;
	int8_t m_aExtras[2];
	int16_t m_nAlarmState;
	int16_t m_nRouteSeed;
	CPed* pDriver;
	CPed* pPassengers[8];
	uint8_t m_nNumPassengers;
	int8_t m_nNumGettingIn;
	int8_t m_nGettingInFlags;
	int8_t m_nGettingOutFlags;
	uint8_t m_nNumMaxPassengers;
	float field_1D0[4];
	CEntity* m_pCurGroundEntity;
	CFire* m_pCarFire;
	float m_fSteerAngle;
	float m_fGasPedal;
	float m_fBrakePedal;
	uint8_t VehicleCreatedBy;

	// cf. https://github.com/DK22Pac/plugin-sdk/blob/master/plugin_sa/game_sa/CVehicle.h from R*
	uint8_t bIsLawEnforcer : 1; // Is this guy chasing the player at the moment
	uint8_t bIsAmbulanceOnDuty : 1; // Ambulance trying to get to an accident
	uint8_t bIsFireTruckOnDuty : 1; // Firetruck trying to get to a fire
	uint8_t bIsLocked : 1; // Is this guy locked by the script (cannot be removed)
	uint8_t bEngineOn : 1; // For sound purposes. Parked cars have their engines switched off (so do destroyed cars)
	uint8_t bIsHandbrakeOn : 1; // How's the handbrake doing ?
	uint8_t bLightsOn : 1; // Are the lights switched on ?
	uint8_t bFreebies : 1; // Any freebies left in this vehicle ?

	uint8_t bIsVan : 1; // Is this vehicle a van (doors at back of vehicle)
	uint8_t bIsBus : 1; // Is this vehicle a bus
	uint8_t bIsBig : 1; // Is this vehicle a bus
	uint8_t bLowVehicle : 1; // Need this for sporty type cars to use low getting-in/out anims
	uint8_t bComedyControls : 1; // Will make the car hard to control (hopefully in a funny way)
	uint8_t bWarnedPeds : 1; // Has scan and warn peds of danger been processed?
	uint8_t bCraneMessageDone : 1; // A crane message has been printed for this car allready
	uint8_t bExtendedRange : 1; // This vehicle needs to be a bit further away to get deleted

	uint8_t bTakeLessDamage : 1; // This vehicle is stronger (takes about 1/4 of damage)
	uint8_t bIsDamaged : 1; // This vehicle has been damaged and is displaying all its components
	uint8_t bHasBeenOwnedByPlayer : 1; // To work out whether stealing it is a crime
	uint8_t bFadeOut : 1; // Fade vehicle out
	uint8_t bIsBeingCarJacked : 1; // Fade vehicle out
	uint8_t bCreateRoadBlockPeds : 1; // If this vehicle gets close enough we will create peds (coppers or gang members) round it
	uint8_t bCanBeDamaged : 1; // Set to FALSE during cut scenes to avoid explosions
	uint8_t bUsingSpecialColModel : 1; // Is player vehicle using special collision model, stored in player strucure

	uint8_t bOccupantsHaveBeenGenerated : 1; // Is true if the occupants have already been generated. (Shouldn't happen again)
	uint8_t bGunSwitchedOff : 1; // Level designers can use this to switch off guns on boats
	uint8_t bVehicleColProcessed : 1; // Has ProcessEntityCollision been processed for this car?
	uint8_t bIsCarParkVehicle : 1; // Car has been created using the special CAR_PARK script command
	uint8_t bHasAlreadyBeenRecorded : 1; // Used for replays
	uint8_t bPartOfConvoy : 1;
	uint8_t bHeliMinimumTilt : 1; // This heli should have almost no tilt really
	uint8_t bAudioChangingGear : 1; // sounds like vehicle is changing gear

	uint8_t bIsDrowning : 1; // is vehicle occupants taking damage in water (i.e. vehicle is dead in water)
	uint8_t bTyresDontBurst : 1; // If this is set the tyres are invincible
	uint8_t bCreatedAsPoliceVehicle : 1; // True if this guy was created as a police vehicle (enforcer, policecar, miamivice car etc)
	uint8_t bRestingOnPhysical : 1; // Dont go static cause car is sitting on a physical object that might get removed
	uint8_t bParking : 1;
	uint8_t bCanPark : 1;
	uint8_t m_bombType : 3;
	uint8_t bDriverLastFrame : 1;

	int8_t m_numPedsUseItAsCover;
	uint8_t m_nAmmoInClip; // Used to make the guns on boat do a reload (20 by default)
	int8_t m_nPacManPickupsCarried;
	uint8_t m_nRoadblockType;
	float m_fHealth; // 1000.0f = full health. 250.0f = fire. 0 -> explode
	uint8_t m_nCurrentGear;
	float m_fChangeGearTime;
	CEntity* m_pBombRigger;
	uint32_t m_nSetPieceExtendedRangeTime;
	uint32_t m_nGunFiringTime; // last time when gun on vehicle was fired (used on boats)
	uint32_t m_nTimeOfDeath;
	uint16_t m_nTimeBlocked;
	int16_t m_nBombTimer; // goes down with each frame
	CEntity* m_pBlowUpEntity;
	float m_fMapObjectHeightAhead; // front Z?
	float m_fMapObjectHeightBehind; // rear Z?
	eCarLock m_nDoorLock;
	int8_t m_nLastWeaponDamage; // see eWeaponType, -1 if no damage
	CEntity* m_pLastDamageEntity;
	uint8_t m_nRadioStation;
	uint8_t m_bRainAudioCounter;
	uint8_t m_bRainSamplesCounter;
	uint32_t m_nCarHornTimer;
	uint8_t m_nCarHornPattern;
	bool m_bSirenOrAlarm;
	uint8_t m_nCarHornDelay;
	int8_t m_comedyControlState;
	CStoredCollPoly m_aCollPolys[2]; // poly which is under front/rear part of car
	float m_fSteerInput;
	eVehicleType m_vehType;

	static void* operator new(size_t) throw();
	static void* operator new(size_t sz, int slot) throw();
	static void operator delete(void*, size_t) throw();
	static void operator delete(void*, int) throw();

	CVehicle() {} // FAKE
	CVehicle(uint8_t CreatedBy);
	~CVehicle();
	// from CEntity
	void SetModelIndex(uint32_t id);
	bool SetupLighting();
	void RemoveLighting(bool);
	void FlagToDestroyWhenNextProcessed() {}

	virtual void ProcessControlInputs(uint8_t) {}
	virtual void GetComponentWorldPosition(int32_t component, CVector& pos) {}
	virtual bool IsComponentPresent(int32_t component) { return false; }
	virtual void SetComponentRotation(int32_t component, CVector rotation) {}
	virtual void OpenDoor(int32_t, eDoors door, float) {}
	virtual void ProcessOpenDoor(uint32_t, uint32_t, float) {}
	virtual bool IsDoorReady(eDoors door) { return false; }
	virtual bool IsDoorFullyOpen(eDoors door) { return false; }
	virtual bool IsDoorClosed(eDoors door) { return false; }
	virtual bool IsDoorMissing(eDoors door) { return false; }
	virtual bool IsDoorReady(uint32_t door) { return false; }
	virtual bool IsDoorMissing(uint32_t door) { return false; }
	virtual bool IsOpenTopCar() { return false; }
	virtual void RemoveRefsToVehicle(CEntity* ent) {}
	virtual void BlowUpCar(CEntity* ent) {}
	virtual bool SetUpWheelColModel(CColModel* colModel) { return false; }
	virtual void BurstTyre(uint8_t tyre, bool applyForces) {}
	virtual bool IsRoomForPedToLeaveCar(uint32_t component, CVector* forcedDoorPos) { return false; }
	virtual bool IsClearToDriveAway();
	virtual float GetHeightAboveRoad();
	virtual void PlayCarHorn() {}
	virtual void Save(uint8_t*& buf);
	virtual void Load(uint8_t*& buf);

	eVehicleAppearance GetVehicleAppearance();
	bool IsCar() { return m_vehType == VEHICLE_TYPE_CAR; }
	bool IsBoat() { return m_vehType == VEHICLE_TYPE_BOAT; }
	bool IsTrain() { return m_vehType == VEHICLE_TYPE_TRAIN; }
	bool IsHeli() { return m_vehType == VEHICLE_TYPE_HELI; }
	bool IsPlane() { return m_vehType == VEHICLE_TYPE_PLANE; }
	bool IsBike() { return m_vehType == VEHICLE_TYPE_BIKE; }

	void FlyingControl(eFlightModel flightModel);
	bool DoBladeCollision(CVector pos, CMatrix& matrix, int16_t rotorType, float radius, float damageMult);
	bool BladeColSectorList(CPtrList& list, CColModel& rotorColModel, CMatrix& matrix, int16_t rotorType, float damageMult);

	void ProcessWheel(CVector& wheelFwd, CVector& wheelRight, CVector& wheelContactSpeed, CVector& wheelContactPoint, int32_t wheelsOnGround, float thrust,
	                  float brake, float adhesion, int8_t wheelId, float* wheelSpeed, tWheelState* wheelState, uint16_t wheelStatus);
	void ProcessBikeWheel(CVector& wheelFwd, CVector& wheelRight, CVector& wheelContactSpeed, CVector& wheelContactPoint, int32_t wheelsOnGround, float thrust,
	                      float brake, float adhesion, float destabTraction, int8_t wheelId, float* wheelSpeed, tWheelState* wheelState,
	                      eBikeWheelSpecial special, uint16_t wheelStatus);
	void ExtinguishCarFire();
	void ProcessDelayedExplosion();
	float ProcessWheelRotation(tWheelState state, const CVector& fwd, const CVector& speed, float radius);
	int FindTyreNearestPoint(float x, float y);
	bool IsLawEnforcementVehicle();
	void ChangeLawEnforcerState(uint8_t enable);
	bool UsesSiren();
	bool IsVehicleNormal();
	bool CarHasRoof();
	bool IsUpsideDown();
	bool IsOnItsSide();
	bool CanBeDeleted();
	bool CanPedOpenLocks(CPed* ped);
	bool CanDoorsBeDamaged();
	bool CanPedEnterCar();
	bool CanPedExitCar(bool jumpExit);
	bool CanPedJumpOutCar();
	bool CanPedJumpOffBike();
	// do these two actually return something?
	CPed* SetUpDriver();
	CPed* SetupPassenger(int n);
	void SetDriver(CPed* driver);
	bool AddPassenger(CPed* passenger);
	bool AddPassenger(CPed* passenger, uint8_t n);
	void RemovePassenger(CPed* passenger);
	void RemoveDriver();
	bool IsDriver(CPed* ped);
	bool IsDriver(int32_t model);
	bool IsPassenger(CPed* ped);
	bool IsPassenger(int32_t model);
	void UpdatePassengerList();
	void ProcessCarAlarm();
	bool IsSphereTouchingVehicle(float sx, float sy, float sz, float radius);
	bool ShufflePassengersToMakeSpace();
	void MakeNonDraggedPedsLeaveVehicle(CPed* ped1, CPed* ped2, CPlayerPed*& player, CCopPed*& cop);
	void InflictDamage(CEntity* damagedBy, eWeaponType weaponType, float damage, CVector pos = CVector(0.0f, 0.0f, 0.0f));
	void DoFixedMachineGuns();
	void FireFixedMachineGuns();
	void ActivateBomb();
	void ActivateBombWhenEntered();
	void KillPedsInVehicle();

	void SetComponentAtomicAlpha(RpAtomic* atomic, int32_t alpha);
	void UpdateClumpAlpha();

	static void HeliDustGenerate(CEntity* heli, float radius, float ground, int rnd);
	void DoSunGlare();

	bool IsAlarmOn() { return m_nAlarmState != 0 && m_nAlarmState != -1 && GetStatus() != STATUS_WRECKED; }
	CVehicleModelInfo* GetModelInfo() { return (CVehicleModelInfo*)CModelInfo::GetModelInfo(GetModelIndex()); }
	bool IsTaxi() { return GetModelIndex() == MI_TAXI || GetModelIndex() == MI_CABBIE || GetModelIndex() == MI_ZEBRA || GetModelIndex() == MI_KAUFMAN; }
	bool IsLimo() { return GetModelIndex() == MI_STRETCH || GetModelIndex() == MI_LOVEFIST; }
	bool IsRealHeli() { return !!(pHandling->Flags & HANDLING_IS_HELI); }
	bool IsRealPlane() { return !!(pHandling->Flags & HANDLING_IS_PLANE); }

	static bool bWheelsOnlyCheat;
	static bool bAllDodosCheat;
	static bool bCheat3;
	static bool bCheat4;
	static bool bCheat5;
	static bool bCheat8;
	static bool bCheat9;
	static bool bCheat10;
	static bool bHoverCheat;
	static bool bAllTaxisHaveNitro;
	static bool m_bDisableMouseSteering;
	static bool bDisableRemoteDetonation;
	static bool bDisableRemoteDetonationOnContact;
	static bool m_bDisplayHandlingInfo;
};

void DestroyVehicleAndDriverAndPassengers(CVehicle* pVehicle);
bool IsVehiclePointerValid(CVehicle* pVehicle);

// Names of functions below are made up by us.

// Used in III and VC.
inline int8_t GetCarDoorFlag(int32_t carnode)
{
	switch (carnode)
	{
		case CAR_DOOR_LF:
			return CAR_DOOR_FLAG_LF;
		case CAR_DOOR_LR:
			return CAR_DOOR_FLAG_LR;
		case CAR_DOOR_RF:
			return CAR_DOOR_FLAG_RF;
		case CAR_DOOR_RR:
			return CAR_DOOR_FLAG_RR;
		default:
			return CAR_DOOR_FLAG_UNKNOWN;
	}
}

// VC. Accounts the case numMaxPassengers == 0, only for m_nGettingInFlags.
inline int8_t GetEnterCarDoorFlag(int32_t carnode, uint8_t numMaxPassengers)
{
	switch (carnode)
	{
		case CAR_DOOR_RF:
			return CAR_DOOR_FLAG_RF;
		case CAR_DOOR_RR:
			return CAR_DOOR_FLAG_RR;
		case CAR_DOOR_LF:
			if (numMaxPassengers != 0)
				return CAR_DOOR_FLAG_LF;
			else
				return CAR_DOOR_FLAG_LF | CAR_DOOR_FLAG_LR;
		case CAR_DOOR_LR:
			if (numMaxPassengers != 0)
				return CAR_DOOR_FLAG_LR;
			else
				return CAR_DOOR_FLAG_LF | CAR_DOOR_FLAG_LR;
		default:
			return CAR_DOOR_FLAG_UNKNOWN;
	}
}
