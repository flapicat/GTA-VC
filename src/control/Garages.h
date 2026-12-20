#pragma once
#include "audio_enums.h"
#include "Camera.h"
#include "config.h"
#include "Lists.h"

class CVehicle;

enum eGarageState
{
	GS_FULLYCLOSED,
	GS_OPENED,
	GS_CLOSING,
	GS_OPENING,
	GS_OPENEDCONTAINSCAR,
	GS_CLOSEDCONTAINSCAR,
	GS_AFTERDROPOFF,
};

enum eGarageType
{
	GARAGE_NONE,
	GARAGE_MISSION,
	GARAGE_BOMBSHOP1,
	GARAGE_BOMBSHOP2,
	GARAGE_BOMBSHOP3,
	GARAGE_RESPRAY,
	GARAGE_COLLECTORSITEMS,
	GARAGE_COLLECTSPECIFICCARS,
	GARAGE_COLLECTCARS_1,
	GARAGE_COLLECTCARS_2,
	GARAGE_COLLECTCARS_3,
	GARAGE_FORCARTOCOMEOUTOF,
	GARAGE_60SECONDS,
	GARAGE_CRUSHER,
	GARAGE_MISSION_KEEPCAR,
	GARAGE_FOR_SCRIPT_TO_OPEN,
	GARAGE_HIDEOUT_ONE,
	GARAGE_HIDEOUT_TWO,
	GARAGE_HIDEOUT_THREE,
	GARAGE_FOR_SCRIPT_TO_OPEN_AND_CLOSE,
	GARAGE_KEEPS_OPENING_FOR_SPECIFIC_CAR,
	GARAGE_MISSION_KEEPCAR_REMAINCLOSED,
	GARAGE_COLLECTCARS_4,
	GARAGE_FOR_SCRIPT_TO_OPEN_FOR_CAR,
	GARAGE_HIDEOUT_FOUR,
	GARAGE_HIDEOUT_FIVE,
	GARAGE_HIDEOUT_SIX,
	GARAGE_HIDEOUT_SEVEN,
	GARAGE_HIDEOUT_EIGHT,
	GARAGE_HIDEOUT_NINE,
	GARAGE_HIDEOUT_TEN,
	GARAGE_HIDEOUT_ELEVEN,
	GARAGE_HIDEOUT_TWELVE
};

enum
{
	TOTAL_COLLECTCARS_GARAGES = 4,
	TOTAL_HIDEOUT_GARAGES = 12,
	TOTAL_COLLECTCARS_CARS = 6
};

class CStoredCar
{
	enum
	{
		FLAG_BULLETPROOF = 0x1,
		FLAG_FIREPROOF = 0x2,
		FLAG_EXPLOSIONPROOF = 0x4,
		FLAG_COLLISIONPROOF = 0x8,
		FLAG_MELEEPROOF = 0x10,
	};
	int32_t m_nModelIndex;
	CVector m_vecPos;
	CVector m_vecAngle;
	int32_t m_nFlags;
	int8_t m_nPrimaryColor;
	int8_t m_nSecondaryColor;
	int8_t m_nRadioStation;
	int8_t m_nVariationA;
	int8_t m_nVariationB;
	int8_t m_nCarBombType;

public:
	void Init() { m_nModelIndex = 0; }
	void Clear() { m_nModelIndex = 0; }
	bool HasCar() { return m_nModelIndex != 0; }
	const CStoredCar& operator=(const CStoredCar& other);
	void StoreCar(CVehicle*);
	CVehicle* RestoreCar();
};

VALIDATE_SIZE(CStoredCar, 0x28);

#define SWITCH_GARAGE_DISTANCE_CLOSE 40.0f

class CGarage
{
public:
	uint8_t m_eGarageType;
	uint8_t m_eGarageState;
	uint8_t m_nMaxStoredCars;
	bool field_2; // unused
	bool m_bClosingWithoutTargetCar;
	bool m_bDeactivated;
	bool m_bResprayHappened;
	int32_t m_nTargetModelIndex;
	CEntity* m_pDoor1;
	CEntity* m_pDoor2;
	uint8_t m_bDoor1PoolIndex;
	uint8_t m_bDoor2PoolIndex;
	bool m_bDoor1IsDummy;
	bool m_bDoor2IsDummy;
	bool m_bRecreateDoorOnNextRefresh;
	bool m_bRotatedDoor;
	bool m_bCameraFollowsPlayer;
	CVector2D m_vecCorner1;
	float m_fInfZ;
	CVector2D m_vDir1;
	CVector2D m_vDir2;
	float m_fSupZ;
	float m_fDir1Len;
	float m_fDir2Len;
	float m_fInfX;
	float m_fSupX;
	float m_fInfY;
	float m_fSupY;
	float m_fDoorPos;
	float m_fDoorHeight;
	float m_fDoor1X;
	float m_fDoor1Y;
	float m_fDoor2X;
	float m_fDoor2Y;
	float m_fDoor1Z;
	float m_fDoor2Z;
	uint32_t m_nTimeToStartAction;
	uint8_t m_bCollectedCarsState;
	CVehicle* m_pTarget;
	CStoredCar m_sStoredCar; // not needed

	void OpenThisGarage();
	void CloseThisGarage();
	bool IsOpen() { return m_eGarageState == GS_OPENED || m_eGarageState == GS_OPENEDCONTAINSCAR; }
	bool IsClosed() { return m_eGarageState == GS_FULLYCLOSED; }
	bool IsUsed() { return m_eGarageType != GARAGE_NONE; }
	void Update();
	float GetGarageCenterX() { return (m_fInfX + m_fSupX) / 2; }
	float GetGarageCenterY() { return (m_fInfY + m_fSupY) / 2; }
	bool IsFar()
	{
		return Abs(TheCamera.GetPosition().x - GetGarageCenterX()) > SWITCH_GARAGE_DISTANCE_CLOSE ||
		       Abs(TheCamera.GetPosition().y - GetGarageCenterY()) > SWITCH_GARAGE_DISTANCE_CLOSE;
	}
	void TidyUpGarageClose();
	void TidyUpGarage();
	void RefreshDoorPointers(bool);
	void UpdateCrusherAngle();
	void UpdateDoorsHeight();
	bool IsEntityEntirelyInside3D(CEntity*, float);
	bool IsEntityEntirelyOutside(CEntity*, float);
	float CalcDistToGarageRectangleSquared(float, float);
	float CalcSmallestDistToGarageDoorSquared(float, float);
	bool IsAnyOtherCarTouchingGarage(CVehicle* pException);
	bool IsStaticPlayerCarEntirelyInside();
	bool IsPlayerOutsideGarage();
	bool IsAnyCarBlockingDoor();
	void CenterCarInGarage(CVehicle*);
	bool DoesCraigNeedThisCar(int32_t);
	bool MarkThisCarAsCollectedForCraig(int32_t);
	bool HasCraigCollectedThisCar(int32_t);
	bool IsGarageEmpty();
	void UpdateCrusherShake(float, float);
	int32_t CountCarsWithCenterPointWithinGarage(CEntity* pException);
	void RemoveCarsBlockingDoorNotInside();
	void StoreAndRemoveCarsForThisHideout(CStoredCar*, int32_t);
	bool RestoreCarsForThisHideout(CStoredCar*);
	bool IsEntityTouching3D(CEntity*);
	bool EntityHasASphereWayOutsideGarage(CEntity*, float);
	bool IsAnyOtherPedTouchingGarage(CPed* pException);
	void BuildRotatedDoorMatrix(CEntity*, float);
	void FindDoorsEntities();
	void FindDoorsEntitiesSectorList(CPtrList&, bool);
	void PlayerArrestedOrDied();
	bool Does60SecondsNeedThisCarAtAll(int mi);
	bool Does60SecondsNeedThisCar(int mi);
	void MarkThisCarAsCollectedFor60Seconds(int mi);
	bool IsPlayerEntirelyInsideGarage();

	bool IsPointInsideGarage(CVector);
	bool IsPointInsideGarage(CVector, float);
	void ThrowCarsNearDoorOutOfGarage(CVehicle*);

	int32_t FindMaxNumStoredCarsForGarage() { return Min(NUM_GARAGE_STORED_CARS, m_nMaxStoredCars); }
};

class CGarages
{
	enum
	{
		MESSAGE_LENGTH = 8,
	};

public:
	static int32_t BankVansCollected;
	static bool BombsAreFree;
	static bool RespraysAreFree;
	static int32_t CarsCollected;
	static int32_t CarTypesCollected[TOTAL_COLLECTCARS_GARAGES];
	static int32_t CrushedCarId;
	static uint32_t LastTimeHelpMessage;
	static int32_t MessageNumberInString;
	static char MessageIDString[MESSAGE_LENGTH];
	static int32_t MessageNumberInString2;
	static uint32_t MessageStartTime;
	static uint32_t MessageEndTime;
	static uint32_t NumGarages;
	static bool PlayerInGarage;
	static int32_t PoliceCarsCollected;
	static CGarage aGarages[NUM_GARAGES];
	static CStoredCar aCarsInSafeHouses[TOTAL_HIDEOUT_GARAGES][NUM_GARAGE_STORED_CARS];
	static bool bCamShouldBeOutisde;

	static void Init();
	static void Shutdown();
	static void Update();

	static int16_t AddOne(float X1, float Y1, float Z1, float X2, float Y2, float X3, float Y3, float Z2, uint8_t type, int32_t targetId);
	static void ChangeGarageType(int16_t, uint8_t, int32_t);
	static void PrintMessages();
	static void TriggerMessage(const char* text, int16_t, uint16_t time, int16_t);
	static void SetTargetCarForMissonGarage(int16_t, CVehicle*);
	static bool HasCarBeenDroppedOffYet(int16_t);
	static void DeActivateGarage(int16_t);
	static void ActivateGarage(int16_t);
	static int32_t QueryCarsCollected(int16_t);
	static bool HasImportExportGarageCollectedThisCar(int16_t, int8_t);
	static bool IsGarageOpen(int16_t);
	static bool IsGarageClosed(int16_t);
	static bool HasThisCarBeenCollected(int16_t, uint8_t);
	static void OpenGarage(int16_t garage) { aGarages[garage].OpenThisGarage(); }
	static void CloseGarage(int16_t garage) { aGarages[garage].CloseThisGarage(); }
	static bool HasResprayHappened(int16_t);
	static void SetGarageDoorToRotate(int16_t);
	static void SetLeaveCameraForThisGarage(int16_t);
	static bool IsThisCarWithinGarageArea(int16_t, CEntity*);
	static bool HasCarBeenCrushed(int32_t);
	static bool IsPointInAGarageCameraZone(CVector);
	static bool CameraShouldBeOutside();
	static void GivePlayerDetonator();
	static void PlayerArrestedOrDied();
	static bool IsPointWithinHideOutGarage(Const CVector&);
	static bool IsPointWithinAnyGarage(Const CVector&);
	static void SetAllDoorsBackToOriginalHeight();
	static void Save(uint8_t* buf, uint32_t* size);
	static void Load(uint8_t* buf, uint32_t size);
	static bool IsModelIndexADoor(uint32_t id);
	static void SetFreeBombs(bool bValue) { BombsAreFree = bValue; }
	static void SetFreeResprays(bool bValue) { RespraysAreFree = bValue; }
	static void StopCarFromBlowingUp(CAutomobile*);
	static void SetMaxNumStoredCarsForGarage(int16_t garage, uint8_t num) { aGarages[garage].m_nMaxStoredCars = num; }

	static bool IsCarSprayable(CVehicle*);
	static float FindDoorHeightForMI(int32_t);
	static void CloseHideOutGaragesBeforeSave();
	static int32_t CountCarsInHideoutGarage(uint8_t);
	static int32_t GetBombTypeForGarageType(uint8_t type) { return type - GARAGE_BOMBSHOP1 + 1; }
	static int32_t GetCarsCollectedIndexForGarageType(uint8_t type)
	{
		switch (type)
		{
			case GARAGE_COLLECTCARS_1:
				return 0;
			case GARAGE_COLLECTCARS_2:
				return 1;
			case GARAGE_COLLECTCARS_3:
				return 2;
			case GARAGE_COLLECTCARS_4:
				return 3;
			default:
				assert(0);
		}
		return 0;
	}
	static int32_t FindSafeHouseIndexForGarageType(uint8_t type)
	{
		switch (type)
		{
			case GARAGE_HIDEOUT_ONE:
				return 0;
			case GARAGE_HIDEOUT_TWO:
				return 1;
			case GARAGE_HIDEOUT_THREE:
				return 2;
			case GARAGE_HIDEOUT_FOUR:
				return 3;
			case GARAGE_HIDEOUT_FIVE:
				return 4;
			case GARAGE_HIDEOUT_SIX:
				return 5;
			case GARAGE_HIDEOUT_SEVEN:
				return 6;
			case GARAGE_HIDEOUT_EIGHT:
				return 7;
			case GARAGE_HIDEOUT_NINE:
				return 8;
			case GARAGE_HIDEOUT_TEN:
				return 9;
			case GARAGE_HIDEOUT_ELEVEN:
				return 10;
			case GARAGE_HIDEOUT_TWELVE:
				return 11;
		}
		return -1;
	}
	static bool IsThisGarageTypeSafehouse(uint8_t type) { return FindSafeHouseIndexForGarageType(type) >= 0; }
};
