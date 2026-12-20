#pragma once

// defined in RwHelpder.cpp
void PushRendergroup(const char* name);
void PopRendergroup();
#define PUSH_RENDERGROUP(str) PushRendergroup(str)
#define POP_RENDERGROUP() PopRendergroup()

struct GlobalScene
{
	RpWorld* world;
	RwCamera* camera;
};
extern GlobalScene Scene;

extern uint8_t work_buff[55000];
extern char gString[256];
extern char gString2[512];
extern wchar gUString[256];
extern wchar gUString2[256];
extern bool gbPrintShite;
extern bool gbModelViewer;
extern bool gbShowTimebars;

extern bool gbPrintMemoryUsage;

class CSprite2d;

bool DoRWStuffStartOfFrame(int16_t TopRed, int16_t TopGreen, int16_t TopBlue, int16_t BottomRed, int16_t BottomGreen, int16_t BottomBlue, int16_t Alpha);
bool DoRWStuffStartOfFrame_Horizon(int16_t TopRed, int16_t TopGreen, int16_t TopBlue, int16_t BottomRed, int16_t BottomGreen, int16_t BottomBlue,
                                   int16_t Alpha);
void DoRWStuffEndOfFrame();
void PreAllocateRwObjects();
void InitialiseGame();
void GameFrame();
void FrontendFrame();

extern bool bDisplayNumOfAtomicsRendered;
extern bool bDisplayPosn;
void LoadingScreen(const char* str1, const char* str2, const char* splashscreen);
void LoadingIslandScreen(const char* levelName);
CSprite2d* LoadSplash(const char* name);
void DestroySplashScreen();
Const char* GetLevelSplashScreen(int level);
Const char* GetRandomSplashScreen();
void LittleTest();
void ValidateVersion();
void ResetLoadingScreenBar();
void TheModelViewer();

bool LoadINISettings();
void SaveINISettings();
void LoadINIControllerSettings();
void SaveINIControllerSettings();

extern bool gbNewRenderer;
bool FredIsInFirstPersonCam();

extern bool gbDrawVersionText;

extern bool gbNoMovies;
