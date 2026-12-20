#pragma once
#include "Font.h"
#include "Ped.h"
#include "PedType.h"
#include "Text.h"
#include "Sprite2d.h"

class CEntity;
class CBuilding;
class CPhysical;
class CVehicle;
class CPed;
class CObject;
class CPlayerInfo;

class CRunningScript;

extern int32_t ScriptParams[32];

void FlushLog();
#define script_assert(_Expression) \
	FlushLog(); \
	assert(_Expression);

#define PICKUP_PLACEMENT_OFFSET (0.5f)
#define PED_FIND_Z_OFFSET (5.0f)
#define COP_PED_FIND_Z_OFFSET (10.0f)

#define UPSIDEDOWN_UP_THRESHOLD (-0.97f)
#define UPSIDEDOWN_MOVE_SPEED_THRESHOLD (0.01f)
#define UPSIDEDOWN_TURN_SPEED_THRESHOLD (0.02f)
#define UPSIDEDOWN_TIMER_THRESHOLD (1000)

#define SPHERE_MARKER_R (252)
#define SPHERE_MARKER_G (138)
#define SPHERE_MARKER_B (242)
#define SPHERE_MARKER_A (228)
#define SPHERE_MARKER_PULSE_PERIOD 2048
#define SPHERE_MARKER_PULSE_FRACTION 0.1f

#define MILES_IN_METER (0.000621371192f)
#define METERS_IN_FOOT (0.3048f)
#define FEET_IN_METER (3.28084f)

#define KEY_LENGTH_IN_SCRIPT (8)

//#define GTA_SCRIPT_COLLECTIVE

struct intro_script_rectangle
{
	bool m_bIsUsed;
	bool m_bBeforeFade;
	int16_t m_nTextureId;
	CRect m_sRect;
	CRGBA m_sColor;

	intro_script_rectangle() {}
	~intro_script_rectangle() {}
};

VALIDATE_SIZE(intro_script_rectangle, 0x18);

enum
{
	SCRIPT_TEXT_MAX_LENGTH = 100
};

struct intro_text_line
{
	float m_fScaleX;
	float m_fScaleY;
	CRGBA m_sColor;
	bool m_bJustify;
	bool m_bCentered;
	bool m_bBackground;
	bool m_bBackgroundOnly;
	float m_fWrapX;
	float m_fCenterSize;
	CRGBA m_sBackgroundColor;
	bool m_bTextProportional;
	bool m_bTextBeforeFade;
	bool m_bRightJustify;
	int32_t m_nFont;
	float m_fAtX;
	float m_fAtY;
	wchar m_Text[SCRIPT_TEXT_MAX_LENGTH];

	intro_text_line() {}
	~intro_text_line() {}

	void Reset()
	{
		m_fScaleX = 0.48f;
		m_fScaleY = 1.12f;
		m_sColor = CRGBA(225, 225, 225, 255);
		m_bJustify = false;
		m_bRightJustify = false;
		m_bCentered = false;
		m_bBackground = false;
		m_bBackgroundOnly = false;
		m_fWrapX = 182.0f;
		m_fCenterSize = DEFAULT_SCREEN_WIDTH;
		m_sBackgroundColor = CRGBA(128, 128, 128, 128);
		m_bTextProportional = true;
		m_bTextBeforeFade = false;
		m_nFont = FONT_STANDARD;
		m_fAtX = 0.0f;
		m_fAtY = 0.0f;
		memset(&m_Text, 0, sizeof(m_Text));
	}
};

VALIDATE_SIZE(intro_text_line, 0x414);

struct script_sphere_struct
{
	bool m_bInUse;
	uint16_t m_Index;
	uint32_t m_Id;
	CVector m_vecCenter;
	float m_fRadius;

	script_sphere_struct() {}
};

struct CStoredLine
{
	CVector vecInf;
	CVector vecSup;
	uint32_t color1;
	uint32_t color2;
};

enum
{
	CLEANUP_UNUSED = 0,
	CLEANUP_CAR,
	CLEANUP_CHAR,
	CLEANUP_OBJECT
};

struct cleanup_entity_struct
{
	uint8_t type;
	int32_t id;
};

enum
{
	MAX_CLEANUP = 50,
	MAX_UPSIDEDOWN_CAR_CHECKS = 6,
	MAX_STUCK_CAR_CHECKS = 16
};

class CMissionCleanup
{
public:
	cleanup_entity_struct m_sEntities[MAX_CLEANUP];
	uint8_t m_nCount;

	CMissionCleanup();

	void Init();
	cleanup_entity_struct* FindFree();
	void AddEntityToList(int32_t, uint8_t);
	void RemoveEntityFromList(int32_t, uint8_t);
	void Process();
	void CheckIfCollisionHasLoadedForMissionObjects();
};

struct upsidedown_car_data
{
	int32_t m_nVehicleIndex;
	uint32_t m_nUpsideDownTimer;
};

class CUpsideDownCarCheck
{
	upsidedown_car_data m_sCars[MAX_UPSIDEDOWN_CAR_CHECKS];

public:
	void Init();
	bool IsCarUpsideDown(int32_t);
	bool IsCarUpsideDown(CVehicle*);
	void UpdateTimers();
	bool AreAnyCarsUpsideDown();
	void AddCarToCheck(int32_t);
	void RemoveCarFromCheck(int32_t);
	bool HasCarBeenUpsideDownForAWhile(int32_t);
};

struct stuck_car_data
{
	int32_t m_nVehicleIndex;
	CVector m_vecPos;
	int32_t m_nLastCheck;
	float m_fRadius;
	uint32_t m_nStuckTime;
	bool m_bStuck;

	stuck_car_data() {}
	void Reset();
};

class CStuckCarCheck
{
	stuck_car_data m_sCars[MAX_STUCK_CAR_CHECKS];

public:
	void Init();
	void Process();
	void AddCarToCheck(int32_t, float, uint32_t);
	void RemoveCarFromCheck(int32_t);
	bool HasCarBeenStuckForAWhile(int32_t);
};

enum
{
	ARGUMENT_END = 0,
	ARGUMENT_INT32,
	ARGUMENT_GLOBALVAR,
	ARGUMENT_LOCALVAR,
	ARGUMENT_INT8,
	ARGUMENT_INT16,
	ARGUMENT_FLOAT
};

struct tCollectiveData
{
	int32_t colIndex;
	int32_t pedIndex;
};

enum
{
	USED_OBJECT_NAME_LENGTH = 24
};

struct tUsedObject
{
	char name[USED_OBJECT_NAME_LENGTH];
	int32_t index;
};

struct tBuildingSwap
{
	CBuilding* m_pBuilding;
	int32_t m_nNewModel;
	int32_t m_nOldModel;
};

enum
{
	MAX_STACK_DEPTH = 6,
	NUM_LOCAL_VARS = 16,
	NUM_TIMERS = 2
};

class CRunningScript
{
	enum
	{
		ANDOR_NONE = 0,
		ANDS_1 = 1,
		ANDS_2,
		ANDS_3,
		ANDS_4,
		ANDS_5,
		ANDS_6,
		ANDS_7,
		ANDS_8,
		ORS_1 = 21,
		ORS_2,
		ORS_3,
		ORS_4,
		ORS_5,
		ORS_6,
		ORS_7,
		ORS_8
	};

public:
	CRunningScript* next;
	CRunningScript* prev;
	char m_abScriptName[8];
	uint32_t m_nIp;
	uint32_t m_anStack[MAX_STACK_DEPTH];
	uint16_t m_nStackPointer;
	int32_t m_anLocalVariables[NUM_LOCAL_VARS + NUM_TIMERS];
	bool m_bIsActive;
	bool m_bCondResult;
	bool m_bIsMissionScript;
	bool m_bSkipWakeTime;
	uint32_t m_nWakeTime;
	uint16_t m_nAndOrState;
	bool m_bNotFlag;
	bool m_bDeatharrestEnabled;
	bool m_bDeatharrestExecuted;
	bool m_bMissionFlag;

public:
	void SetIP(uint32_t ip) { m_nIp = ip; }
	CRunningScript* GetNext() const { return next; }

	void Save(uint8_t*& buf);
	void Load(uint8_t*& buf);

	void UpdateTimers(float timeStep)
	{
		m_anLocalVariables[NUM_LOCAL_VARS] += timeStep;
		m_anLocalVariables[NUM_LOCAL_VARS + 1] += timeStep;
	}

	void Init();
	void Process();

	void RemoveScriptFromList(CRunningScript**);
	void AddScriptToList(CRunningScript**);

	static const uint32_t nSaveStructSize;

	void CollectParameters(uint32_t*, int16_t);
	int32_t CollectNextParameterWithoutIncreasingPC(uint32_t);
	int32_t* GetPointerToScriptVariable(uint32_t*, int16_t);
	void StoreParameters(uint32_t*, int16_t);

	int8_t ProcessOneCommand();
	void DoDeatharrestCheck();
	void UpdateCompareFlag(bool);
	int16_t GetPadState(uint16_t, uint16_t);

	int8_t ProcessCommands0To99(int32_t);
	int8_t ProcessCommands100To199(int32_t);
	int8_t ProcessCommands200To299(int32_t);
	int8_t ProcessCommands300To399(int32_t);
	int8_t ProcessCommands400To499(int32_t);
	int8_t ProcessCommands500To599(int32_t);
	int8_t ProcessCommands600To699(int32_t);
	int8_t ProcessCommands700To799(int32_t);
	int8_t ProcessCommands800To899(int32_t);
	int8_t ProcessCommands900To999(int32_t);
	int8_t ProcessCommands1000To1099(int32_t);
	int8_t ProcessCommands1100To1199(int32_t);
	int8_t ProcessCommands1200To1299(int32_t);
	int8_t ProcessCommands1300To1399(int32_t);
	int8_t ProcessCommands1400To1499(int32_t);

	void LocatePlayerCommand(int32_t, uint32_t*);
	void LocatePlayerCharCommand(int32_t, uint32_t*);
	void LocatePlayerCarCommand(int32_t, uint32_t*);
	void LocateCharCommand(int32_t, uint32_t*);
	void LocateCharCharCommand(int32_t, uint32_t*);
	void LocateCharCarCommand(int32_t, uint32_t*);
	void LocateCharObjectCommand(int32_t, uint32_t*);
	void LocateCarCommand(int32_t, uint32_t*);
	void LocateSniperBulletCommand(int32_t, uint32_t*);
	void PlayerInAreaCheckCommand(int32_t, uint32_t*);
	void PlayerInAngledAreaCheckCommand(int32_t, uint32_t*);
	void CharInAreaCheckCommand(int32_t, uint32_t*);
	void CarInAreaCheckCommand(int32_t, uint32_t*);
	void LocateObjectCommand(int32_t, uint32_t*);
	void ObjectInAreaCheckCommand(int32_t, uint32_t*);

	bool CanAllowMissionReplay();

	float LimitAngleOnCircle(float angle) { return angle < 0.0f ? angle + 360.0f : angle; }

	bool ThisIsAValidRandomCop(uint32_t mi, int cop, int swat, int fbi, int army, int miami);
	bool ThisIsAValidRandomPed(uint32_t pedtype, int civ, int gang, int criminal);

	bool CheckDamagedWeaponType(int32_t actual, int32_t type);
};

enum
{
	VAR_LOCAL = 1,
	VAR_GLOBAL = 2,
};

enum
{
	SIZE_MAIN_SCRIPT = 225512,
	SIZE_MISSION_SCRIPT = 35000,
	SIZE_SCRIPT_SPACE = SIZE_MAIN_SCRIPT + SIZE_MISSION_SCRIPT
};

enum
{
	MAX_NUM_SCRIPTS = 128,
	MAX_NUM_INTRO_TEXT_LINES = 48,
	MAX_NUM_INTRO_RECTANGLES = 16,
	MAX_NUM_SCRIPT_SRPITES = 16,
	MAX_NUM_SCRIPT_SPHERES = 16,
	MAX_NUM_USED_OBJECTS = 220,
	MAX_NUM_MISSION_SCRIPTS = 120,
	MAX_NUM_BUILDING_SWAPS = 25,
	MAX_NUM_INVISIBILITY_SETTINGS = 20,
	MAX_NUM_STORED_LINES = 1024
};

class CTheScripts
{
public:
	static uint8_t ScriptSpace[SIZE_SCRIPT_SPACE];
	static CRunningScript ScriptsArray[MAX_NUM_SCRIPTS];
	static intro_text_line IntroTextLines[MAX_NUM_INTRO_TEXT_LINES];
	static intro_script_rectangle IntroRectangles[MAX_NUM_INTRO_RECTANGLES];
	static CSprite2d ScriptSprites[MAX_NUM_SCRIPT_SRPITES];
	static script_sphere_struct ScriptSphereArray[MAX_NUM_SCRIPT_SPHERES];
	static tUsedObject UsedObjectArray[MAX_NUM_USED_OBJECTS];
	static int32_t MultiScriptArray[MAX_NUM_MISSION_SCRIPTS];
	static tBuildingSwap BuildingSwapArray[MAX_NUM_BUILDING_SWAPS];
	static CEntity* InvisibilitySettingArray[MAX_NUM_INVISIBILITY_SETTINGS];
	static CStoredLine aStoredLines[MAX_NUM_STORED_LINES];
	static bool DbgFlag;
	static uint32_t OnAMissionFlag;
	static CMissionCleanup MissionCleanUp;
	static CStuckCarCheck StuckCars;
	static CUpsideDownCarCheck UpsideDownCars;
	static int32_t StoreVehicleIndex;
	static bool StoreVehicleWasRandom;
	static CRunningScript* pIdleScripts;
	static CRunningScript* pActiveScripts;
	static int32_t NextFreeCollectiveIndex;
	static int32_t LastRandomPedId;
	static uint16_t NumberOfUsedObjects;
	static bool bAlreadyRunningAMissionScript;
	static bool bUsingAMultiScriptFile;
	static uint16_t NumberOfMissionScripts;
	static uint32_t LargestMissionScriptSize;
	static uint32_t MainScriptSize;
	static uint8_t FailCurrentMission;
	static uint16_t NumScriptDebugLines;
	static uint16_t NumberOfIntroRectanglesThisFrame;
	static uint16_t NumberOfIntroTextLinesThisFrame;
	static uint8_t UseTextCommands;
	static uint16_t CommandsExecuted;
	static uint16_t ScriptsUpdated;
	static uint32_t LastMissionPassedTime;
	static uint16_t NumberOfExclusiveMissionScripts;
#define CARDS_IN_SUIT (13)
#define NUM_SUITS (4)
#define MAX_DECKS (6)
#define CARDS_IN_DECK (CARDS_IN_SUIT * NUM_SUITS)
#define CARDS_IN_STACK (CARDS_IN_DECK * MAX_DECKS)
	static int16_t CardStack[CARDS_IN_STACK];
	static int16_t CardStackPosition;
	static bool bPlayerIsInTheStatium;
	static uint8_t RiotIntensity;
	static bool bPlayerHasMetDebbieHarry;

	static void Init();
	static void Process();

	static CRunningScript* StartTestScript();
	static bool IsPlayerOnAMission();
	static void ClearSpaceForMissionEntity(const CVector&, CEntity*);

	static void UndoBuildingSwaps();
	static void UndoEntityInvisibilitySettings();

	static void ScriptDebugLine3D(float x1, float y1, float z1, float x2, float y2, float z2, uint32_t col, uint32_t col2);
	static void RenderTheScriptDebugLines();

	static void SaveAllScripts(uint8_t*, uint32_t*);
	static void LoadAllScripts(uint8_t*, uint32_t);

	static bool IsDebugOn() { return DbgFlag; };
	static void InvertDebugFlag() { DbgFlag = !DbgFlag; }

	static int32_t* GetPointerToScriptVariable(int32_t offset)
	{
		assert(offset >= 8 && offset < CTheScripts::GetSizeOfVariableSpace());
		return (int32_t*)&ScriptSpace[offset];
	}

	static int32_t Read4BytesFromScript(uint32_t* pIp)
	{
		int32_t retval = ScriptSpace[*pIp + 3] << 24 | ScriptSpace[*pIp + 2] << 16 | ScriptSpace[*pIp + 1] << 8 | ScriptSpace[*pIp];
		*pIp += 4;
		return retval;
	}
	static int16_t Read2BytesFromScript(uint32_t* pIp)
	{
		int16_t retval = ScriptSpace[*pIp + 1] << 8 | ScriptSpace[*pIp];
		*pIp += 2;
		return retval;
	}
	static int8_t Read1ByteFromScript(uint32_t* pIp)
	{
		int8_t retval = ScriptSpace[*pIp];
		*pIp += 1;
		return retval;
	}
	static float ReadFloatFromScript(uint32_t* pIp) { return Read2BytesFromScript(pIp) / 16.0f; }
	static void ReadTextLabelFromScript(uint32_t* pIp, char* buf) { strncpy(buf, (const char*)&CTheScripts::ScriptSpace[*pIp], KEY_LENGTH_IN_SCRIPT); }
	static wchar* GetTextByKeyFromScript(uint32_t* pIp)
	{
		wchar* text = TheText.Get((const char*)&CTheScripts::ScriptSpace[*pIp]);
		*pIp += KEY_LENGTH_IN_SCRIPT;
		return text;
	}
	static int32_t GetSizeOfVariableSpace()
	{
		uint32_t tmp = 3;
		return Read4BytesFromScript(&tmp);
	}

	static CRunningScript* StartNewScript(uint32_t);

	static void CleanUpThisVehicle(CVehicle*);
	static void CleanUpThisPed(CPed*);
	static void CleanUpThisObject(CObject*);

	static bool IsPedStopped(CPed*);
	static bool IsPlayerStopped(CPlayerInfo*);
	static bool IsVehicleStopped(CVehicle*);

	static void PrintListSizes();
	static void ReadObjectNamesFromScript();
	static void UpdateObjectIndices();
	static void ReadMultiScriptFileOffsetsFromScript();
	static void DrawScriptSpheres();
	static void HighlightImportantArea(uint32_t, float, float, float, float, float);
	static void HighlightImportantAngledArea(uint32_t, float, float, float, float, float, float, float, float, float);
	static void DrawDebugSquare(float, float, float, float);
	static void DrawDebugAngledSquare(float, float, float, float, float, float, float, float);
	static void DrawDebugCube(float, float, float, float, float, float);
	static void DrawDebugAngledCube(float, float, float, float, float, float, float, float, float, float);

	static void AddToInvisibilitySwapArray(CEntity*, bool);
	static void AddToBuildingSwapArray(CBuilding*, int32_t, int32_t);

	static int32_t GetActualScriptSphereIndex(int32_t index);
	static int32_t AddScriptSphere(int32_t id, CVector pos, float radius);
	static int32_t GetNewUniqueScriptSphereIndex(int32_t index);
	static void RemoveScriptSphere(int32_t index);
	static void RemoveScriptTextureDictionary();

public:
	static void RemoveThisPed(CPed* pPed);

	static uint32_t& GetLastMissionPassedTime() { return LastMissionPassedTime; }
	static void SwitchToMission(int32_t mission);

	static bool MissionSupportsMissionReplay(int index)
	{
		return index >= 3 && index <= 35 || index >= 51 && index <= 65 || index >= 67 && index <= 74 || index >= 83 && index <= 87;
	}

	static int ScriptToLoad;
	static int OpenScript();
};

extern int AllowMissionReplay;
extern uint32_t WaitForMissionActivate;
extern uint32_t WaitForSave;
extern uint32_t MissionStartTime;
extern int missionRetryScriptIndex;
extern bool doingMissionRetry;
extern bool gbTryingPorn4Again;
extern int IsInAmmunation;
extern int MissionSkipLevel;

extern bool UsingMobileScript;
extern bool AlreadySavedGame;

uint32_t AddExtraDeathDelay();
void RetryMission(int, int unk = 0);

enum
{
	MISSION_RETRY_TYPE_SUGGEST_TO_PLAYER = 0,
	MISSION_RETRY_TYPE_1,
	MISSION_RETRY_TYPE_BEGIN_RESTARTING
};

enum
{
	MISSION_RETRY_STAGE_NORMAL = 0,
	MISSION_RETRY_STAGE_WAIT_FOR_SCRIPT_TO_TERMINATE,
	MISSION_RETRY_STAGE_START_PROCESSING,
	MISSION_RETRY_STAGE_WAIT_FOR_DELAY,
	MISSION_RETRY_STAGE_WAIT_FOR_MENU,
	MISSION_RETRY_STAGE_WAIT_FOR_USER,
	MISSION_RETRY_STAGE_START_RESTARTING,
	MISSION_RETRY_STAGE_WAIT_FOR_TIMER_AFTER_RESTART,
};
