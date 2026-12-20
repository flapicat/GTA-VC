
#include <shlobj.h>
#include <basetsd.h>
#include <mmsystem.h>
#include <regstr.h>
#include <shellapi.h>
#include <windowsx.h>

DWORD _dwOperatingSystemVersion;
#include "resource.h"

#include "common.h"
#include <tchar.h>
#include <stdio.h>
#include "rwcore.h"
#include "skeleton.h"
#include "platform.h"
#include "crossplatform.h"

#include "main.h"
#include "FileMgr.h"
#include "Text.h"
#include "Pad.h"
#include "Timer.h"
#include "DMAudio.h"
#include "ControllerConfig.h"
#include "Frontend.h"
#include "Game.h"
#include "PCSave.h"
#include "Sprite2d.h"
#include "AnimViewer.h"
#include "Font.h"
#include "MemoryMgr.h"

#include "Application.h"
#include "Window.h"
#include "Input.h"

#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>

RwBool RwInitialised = FALSE;

size_t _dwMemAvailPhys;
GameState gGameState;

/*
 *****************************************************************************
 */
void _psCreateFolder(const char* path)
{
	HANDLE hfle = CreateFile(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_ATTRIBUTE_NORMAL, nullptr);

	if (hfle == INVALID_HANDLE_VALUE)
		CreateDirectory(path, nullptr);
	else
		CloseHandle(hfle);
}

/*
 *****************************************************************************
 */
const char* _psGetUserFilesFolder()
{
	static char szUserFiles[256];
	strcpy(szUserFiles, "userfiles");
	_psCreateFolder(szUserFiles);
	return szUserFiles;
}

/*
 *****************************************************************************
 */
RwImage* psGrabScreen(RwCamera* pCamera)
{
	rw::Image* image = RwCameraGetRaster(pCamera)->toImage();
	image->removeMask();
	if (image)
		return image;
	return nullptr;
}

/*
 *****************************************************************************
 */
#pragma comment(lib, "Winmm.lib") // Needed for time
RwUInt32 psTimer()
{
	RwUInt32 time;

	TIMECAPS TimeCaps;

	timeGetDevCaps(&TimeCaps, sizeof(TIMECAPS));

	timeBeginPeriod(TimeCaps.wPeriodMin);

	time = (RwUInt32)timeGetTime();

	timeEndPeriod(TimeCaps.wPeriodMin);

	return time;
}

/*
 *****************************************************************************
 */
RwMemoryFunctions* psGetMemoryFunctions()
{
	return nullptr;
}

/*
 *****************************************************************************
 */
RwBool psInstallFileSystem()
{
	return (TRUE);
}

/*
 *****************************************************************************
 */
RwBool psNativeTextureSupport()
{
	return true;
}

/*
 *****************************************************************************
 */
#define CMDSTR LPSTR

/*
 *****************************************************************************
 */


/*
 *****************************************************************************
 */
RwBool psInitialize()
{
	CFileMgr::Initialise();

	C_PcSave::SetSaveDirectory(_psGetUserFilesFolder());

	InitialiseLanguage();

	gGameState = GameState::InitOnce;
	TRACE("gGameState = InitOnce");
	OSVERSIONINFO verInfo;
	verInfo.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);

	GetVersionEx(&verInfo);

	_dwOperatingSystemVersion = OS_WIN95;

	if (verInfo.dwPlatformId == VER_PLATFORM_WIN32_NT)
	{
		if (verInfo.dwMajorVersion == 4)
		{
			debug("Operating System is WinNT\n");
			_dwOperatingSystemVersion = OS_WINNT;
		}
		else if (verInfo.dwMajorVersion == 5)
		{
			debug("Operating System is Win2000\n");
			_dwOperatingSystemVersion = OS_WIN2000;
		}
		else if (verInfo.dwMajorVersion > 5)
		{
			debug("Operating System is WinXP or greater\n");
			_dwOperatingSystemVersion = OS_WINXP;
		}
	}
	else if (verInfo.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS)
	{
		if (verInfo.dwMajorVersion > 4 || verInfo.dwMajorVersion == 4 && verInfo.dwMinorVersion != 0)
		{
			debug("Operating System is Win98\n");
			_dwOperatingSystemVersion = OS_WIN98;
		}
		else
		{
			debug("Operating System is Win95\n");
			_dwOperatingSystemVersion = OS_WIN95;
		}
	}

	FrontEndMenuManager.LoadSettings();

	MEMORYSTATUS memstats;
	GlobalMemoryStatus(&memstats);

	_dwMemAvailPhys = memstats.dwAvailPhys;

	debug("Physical memory size %u\n", memstats.dwTotalPhys);
	debug("Available physical memory %u\n", memstats.dwAvailPhys);

	TheText.Unload();

	return TRUE;
}

/*
 *****************************************************************************
 */
void psTerminate()
{
	return;
}

/*
 *****************************************************************************
 */

// Not "needs exclusive" on GLFW, but more like "needs to change mode"
// Called every time RenderWare (re)created the window
/*
 *****************************************************************************
 */
RwChar** CommandLineToArgv(RwChar* cmdLine, RwInt32* argCount)
{
	RwInt32 numArgs = 0;
	RwBool inArg, inString;
	RwInt32 i, len;
	RwChar *res, *str, **aptr;

	len = strlen(cmdLine);

	/* 
	 * Count the number of arguments...
	 */
	inString = FALSE;
	inArg = FALSE;

	for (i = 0; i <= len; i++)
	{
		if (cmdLine[i] == '"')
		{
			inString = !inString;
		}

		if ((cmdLine[i] <= ' ' && !inString) || i == len)
		{
			if (inArg)
			{
				inArg = FALSE;

				numArgs++;
			}
		}
		else if (!inArg)
		{
			inArg = TRUE;
		}
	}

	/* 
	 * Allocate memory for result...
	 */
	res = (RwChar*)malloc(sizeof(RwChar*) * numArgs + len + 1);
	str = res + sizeof(RwChar*) * numArgs;
	aptr = (RwChar**)res;

	strcpy(str, cmdLine);

	/*
	 * Walk through cmdLine again this time setting pointer to each arg...
	 */
	inArg = FALSE;
	inString = FALSE;

	for (i = 0; i <= len; i++)
	{
		if (cmdLine[i] == '"')
		{
			inString = !inString;
		}

		if ((cmdLine[i] <= ' ' && !inString) || i == len)
		{
			if (inArg)
			{
				if (str[i - 1] == '"')
				{
					str[i - 1] = '\0';
				}
				else
				{
					str[i] = '\0';
				}

				inArg = FALSE;
			}
		}
		else if (!inArg && cmdLine[i] != '"')
		{
			inArg = TRUE;

			*aptr++ = &str[i];
		}
	}

	*argCount = numArgs;

	return (RwChar**)res;
}

/*
 *****************************************************************************
 */
void InitialiseLanguage()
{
	WORD primUserLCID = PRIMARYLANGID(GetSystemDefaultLCID());
	WORD primSystemLCID = PRIMARYLANGID(GetUserDefaultLCID());
	WORD primLayout = PRIMARYLANGID((DWORD)GetKeyboardLayout(0));

	WORD subUserLCID = SUBLANGID(GetSystemDefaultLCID());
	WORD subSystemLCID = SUBLANGID(GetUserDefaultLCID());
	WORD subLayout = SUBLANGID((DWORD)GetKeyboardLayout(0));
	if (primUserLCID == LANG_GERMAN || primSystemLCID == LANG_GERMAN || primLayout == LANG_GERMAN)
	{
		CGame::nastyGame = false;
		FrontEndMenuManager.m_PrefsAllowNastyGame = false;
		CGame::germanGame = true;
	}

	if (primUserLCID == LANG_FRENCH || primSystemLCID == LANG_FRENCH || primLayout == LANG_FRENCH)
	{
		CGame::nastyGame = false;
		FrontEndMenuManager.m_PrefsAllowNastyGame = false;
		CGame::frenchGame = true;
	}

	if (subUserLCID == SUBLANG_ENGLISH_AUS || subSystemLCID == SUBLANG_ENGLISH_AUS || subLayout == SUBLANG_ENGLISH_AUS)
		CGame::noProstitutes = true;

	CGame::nastyGame = true;
	FrontEndMenuManager.m_PrefsAllowNastyGame = true;
	CGame::noProstitutes = false;

	int32_t lang;

	switch (primSystemLCID)
	{
		case LANG_GERMAN:
		{
			lang = LANG_GERMAN;
			break;
		}
		case LANG_FRENCH:
		{
			lang = LANG_FRENCH;
			break;
		}
		case LANG_SPANISH:
		{
			lang = LANG_SPANISH;
			break;
		}
		case LANG_ITALIAN:
		{
			lang = LANG_ITALIAN;
			break;
		}
		default:
		{
			lang = (subSystemLCID == SUBLANG_ENGLISH_AUS) ? -99 : LANG_ENGLISH;
			break;
		}
	}

	FrontEndMenuManager.OS_Language = primUserLCID;

	switch (lang)
	{
		case LANG_GERMAN:
		{
			FrontEndMenuManager.m_PrefsLanguage = CMenuManager::LANGUAGE_GERMAN;
			break;
		}
		case LANG_SPANISH:
		{
			FrontEndMenuManager.m_PrefsLanguage = CMenuManager::LANGUAGE_SPANISH;
			break;
		}
		case LANG_FRENCH:
		{
			FrontEndMenuManager.m_PrefsLanguage = CMenuManager::LANGUAGE_FRENCH;
			break;
		}
		case LANG_ITALIAN:
		{
			FrontEndMenuManager.m_PrefsLanguage = CMenuManager::LANGUAGE_ITALIAN;
			break;
		}
		default:
		{
			FrontEndMenuManager.m_PrefsLanguage = CMenuManager::LANGUAGE_AMERICAN;
			break;
		}
	}

	TheText.Unload();
	TheText.Load();
}

/*
 *****************************************************************************
 */

void HandleExit()
{
	MSG message;
	while (PeekMessage(&message, nullptr, 0U, 0U, PM_REMOVE | PM_NOYIELD))
	{
		if (message.message == WM_QUIT)
		{
			RsGlobal.quit = TRUE;
		}
		else
		{
			TranslateMessage(&message);
			DispatchMessage(&message);
		}
	}
}

/*
 *****************************************************************************
 */

int PASCAL WinMain(HINSTANCE instance, HINSTANCE prevInstance __RWUNUSED__, CMDSTR cmdLine, int cmdShow)
{
	Application* app = new Application();
	if (!app->Init(instance, cmdLine))
	{
		delete app;
		return 0;
	}
	app->Run();
	app->Shutdown();
	delete app;

	return 0;
}

/*
 *****************************************************************************
 */

int strcasecmp(const char* str1, const char* str2)
{
	return _strcmpi(str1, str2);
}
int strncasecmp(const char* str1, const char* str2, size_t len)
{
	return _strnicmp(str1, str2, len);
}
