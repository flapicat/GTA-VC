#pragma once

enum eLevelName
{
	LEVEL_IGNORE = -1, // beware, this is only used in CPhysical's m_nZoneLevel
	LEVEL_GENERIC = 0,
	LEVEL_BEACH,
	LEVEL_MAINLAND,

	NUM_LEVELS
};

enum eAreaName
{
	AREA_MAIN_MAP,
	AREA_HOTEL,
	AREA_MANSION,
	AREA_BANK,
	AREA_MALL,
	AREA_STRIP_CLUB,
	AREA_LAWYERS,
	AREA_COFFEE_SHOP,
	AREA_CONCERT_HALL,
	AREA_STUDIO,
	AREA_RIFLE_RANGE,
	AREA_BIKER_BAR,
	AREA_POLICE_STATION,
	AREA_EVERYWHERE,
	AREA_DIRT,
	AREA_BLOOD,
	AREA_OVALRING,
	AREA_MALIBU_CLUB,
	AREA_PRINT_WORKS
};

class CGame
{
public:
	static eLevelName currLevel;
	static int32_t currArea;
	static bool bDemoMode;
	static bool nastyGame;
	static bool frenchGame;
	static bool germanGame;
	static bool russianGame;
	static bool japaneseGame;
	static bool noProstitutes;
	static bool playingIntro;
	static char aDatFile[32];

	static CVector PlayerCoords;
	static bool8 VarUpdatePlayerCoords;

	static bool InitialiseOnceBeforeRW();
	static bool InitialiseRenderWare();
	static void ShutdownRenderWare();
	static bool InitialiseOnceAfterRW();
	static void FinalShutdown();
	static bool Initialise(const char* datFile);
	static bool ShutDown();
	static void ReInitGameObjectVariables();
	static void ReloadIPLs();
	static void ShutDownForRestart();
	static void InitialiseWhenRestarting();
	static void Process();

	static void InitAfterFocusLoss();

	static bool IsInInterior() { return currArea != AREA_MAIN_MAP; }
	static bool CanSeeWaterFromCurrArea();
	static bool CanSeeOutSideFromCurrArea();

	// NB: these do something on PS2
	static void TidyUpMemory(bool, bool);
	static void DrasticTidyUpMemory(bool);
	static void ProcessTidyUpMemory();
};

inline bool IsAreaVisible(int area)
{
	return area == CGame::currArea || area == AREA_EVERYWHERE;
}
