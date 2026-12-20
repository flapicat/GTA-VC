#pragma once

#include <time.h>
#include <limits.h>

// This is the common include for platform/renderer specific skeletons(glfw.cpp, win.cpp etc.) and using cross platform things (like Windows directories wrapper, platform specific global arrays etc.)
// Functions that's different on glfw and win but have same signature, should be located on platform.h.

enum eWinVersion
{
	OS_WIN95 = 0,
	OS_WIN98,
	OS_WINNT,
	OS_WIN2000,
	OS_WINXP,
};

// As long as WITHWINDOWS isn't defined / <Windows.h> isn't included, we only need type definitions so let's include <IntSafe.h>.
// NOTE: It's perfectly fine to include <Windows.h> here, but it can increase build size and time in *some* conditions, and maybe substantially in future if we'll use crossplatform.h more.
#ifndef _INC_WINDOWS
#include <IntSafe.h>
#endif
extern DWORD _dwOperatingSystemVersion;
#define fcaseopen fopen
#define caserename rename

typedef struct
{
	GLFWwindow* window;
	RwBool fullScreen;
	RwV2d lastMousePos;
	double mouseWheel; // glfw doesn't cache it
	bool cursorIsInWindow;
	RwInt8 joy1id;
	RwInt8 joy2id;
} psGlobalType;

#define PSGLOBAL(var) (((psGlobalType*)(RsGlobal.ps))->var)

void CapturePad(RwInt32 padID);
void joysChangeCB(int jid, int event);

extern char gSelectedJoystickName[128];

enum class GameState
{
	InitOnce,     // load what stays loaded for the whole run
	InitFrontend, // prepare the startup main menu
	Frontend,     // main menu, no game loaded
	InitPlaying,  // load the world
	Playing,      // in game
};
extern GameState gGameState;

RwBool IsForegroundApp();

#ifndef MAX_PATH
#define MAX_PATH 260
#endif

// Codes compatible with Windows and Linux

// Compatible with Linux/POSIX and MinGW on Windows
