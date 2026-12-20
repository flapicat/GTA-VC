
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

// This is defined on project-level, via premake5 or cmake

#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>

#define MAX_SUBSYSTEMS (16)

rw::EngineOpenParams openParams;

static RwBool ForegroundApp = TRUE;
static RwBool WindowIconified = FALSE;
static RwBool WindowFocused = TRUE;

static RwBool RwInitialised = FALSE;

static RwSubSystemInfo GsubSysInfo[MAX_SUBSYSTEMS];
static RwInt32 GnumSubSystems = 0;
static RwInt32 GcurSel = 0, GcurSelVM = 0;
static RwInt32 desktopWidth = 0, desktopHeight = 0;

static RwBool useDefault;

// What is that for anyway?
static RwBool defaultFullscreenRes = FALSE;
static RwInt32 bestWndMode = -1;

static psGlobalType PsGlobal;

#define PSGLOBAL(var) (((psGlobalType*)(RsGlobal.ps))->var)

size_t _dwMemAvailPhys;
RwUInt32 gGameState;

char gSelectedJoystickName[128] = "";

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
RwBool psCameraBeginUpdate(RwCamera* camera)
{
	if (!RwCameraBeginUpdate(Scene.camera))
	{
		ForegroundApp = FALSE;
		RsEventHandler(rsACTIVATE, (void*)FALSE);
		return FALSE;
	}

	return TRUE;
}

/*
 *****************************************************************************
 */
void psCameraShowRaster(RwCamera* camera)
{
	if (FrontEndMenuManager.m_PrefsVsync || FrontEndMenuManager.m_bMenuActive)
		RwCameraShowRaster(camera, PSGLOBAL(window), rwRASTERFLIPWAITVSYNC);
	else
		RwCameraShowRaster(camera, PSGLOBAL(window), rwRASTERFLIPDONTWAIT);

	return;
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
void psMouseSetPos(RwV2d* pos)
{
	int winw, winh;
	glfwGetWindowSize(PSGLOBAL(window), &winw, &winh);
	glfwSetCursorPos(PSGLOBAL(window), pos->x * (double)winw / RsGlobal.maximumWidth, pos->y * (double)winh / RsGlobal.maximumHeight);
	FrontEndMenuManager.m_nMouseTempPosX = pos->x;
	FrontEndMenuManager.m_nMouseTempPosY = pos->y;
	FrontEndMenuManager.m_nMousePosX = pos->x;
	FrontEndMenuManager.m_nMousePosY = pos->y;
	FrontEndMenuManager.m_nMouseOldPosX = pos->x;
	FrontEndMenuManager.m_nMouseOldPosY = pos->y;
	if (glfwGetWindowAttrib(PSGLOBAL(window), GLFW_FOCUSED))
		PSGLOBAL(cursorIsInWindow) = true;

	PSGLOBAL(lastMousePos.x) = (RwInt32)pos->x;

	PSGLOBAL(lastMousePos.y) = (RwInt32)pos->y;

	return;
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

static void _psInitializeVibration()
{}
static void _psHandleVibration()
{}

/*
 *****************************************************************************
 */
RwBool psInitialize()
{
	PsGlobal.lastMousePos.x = PsGlobal.lastMousePos.y = 0.0f;

	RsGlobal.ps = &PsGlobal;

	PsGlobal.fullScreen = FALSE;
	PsGlobal.cursorIsInWindow = FALSE;
	WindowFocused = TRUE;
	WindowIconified = FALSE;

	PsGlobal.joy1id = -1;
	PsGlobal.joy2id = -1;

	CFileMgr::Initialise();

	C_PcSave::SetSaveDirectory(_psGetUserFilesFolder());

	InitialiseLanguage();

	_psInitializeVibration();

	gGameState = GS_START_UP;
	TRACE("gGameState = GS_START_UP");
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
static RwChar** _VMList;

RwInt32 _psGetNumVideModes()
{
	return RwEngineGetNumVideoModes();
}

/*
 *****************************************************************************
 */
RwBool _psFreeVideoModeList()
{
	RwInt32 numModes;
	RwInt32 i;

	numModes = _psGetNumVideModes();

	if (_VMList == nullptr)
		return TRUE;

	for (i = 0; i < numModes; i++)
	{
		RwFree(_VMList[i]);
	}

	RwFree(_VMList);

	_VMList = nullptr;

	return TRUE;
}

/*
 *****************************************************************************
 */
RwChar** _psGetVideoModeList()
{
	RwInt32 numModes;
	RwInt32 i;

	if (_VMList != nullptr)
	{
		return _VMList;
	}

	numModes = RwEngineGetNumVideoModes();

	_VMList = (RwChar**)RwCalloc(numModes, sizeof(RwChar*));

	for (i = 0; i < numModes; i++)
	{
		RwVideoMode vm;

		RwEngineGetVideoModeInfo(&vm, i);

		if (vm.flags & rwVIDEOMODEEXCLUSIVE)
		{
			_VMList[i] = (RwChar*)RwCalloc(100, sizeof(RwChar));
			rwsprintf(_VMList[i], "%d X %d X %d", vm.width, vm.height, vm.depth);
		}
		else
			_VMList[i] = nullptr;
	}

	return _VMList;
}

/*
 *****************************************************************************
 */
void _psSelectScreenVM(RwInt32 videoMode)
{
	RwTexDictionarySetCurrent(nullptr);

	FrontEndMenuManager.UnloadTextures();

	if (!_psSetVideoMode(RwEngineGetCurrentSubSystem(), videoMode))
	{
		RsGlobal.quit = TRUE;

		printf("ERROR: Failed to select new screen resolution\n");
	}
	else
		FrontEndMenuManager.LoadAllTextures();
}

/*
 *****************************************************************************
 */

RwBool IsForegroundApp()
{
	return !!ForegroundApp;
}
/*
UINT GetBestRefreshRate(UINT width, UINT height, UINT depth)
{
	LPDIRECT3D8 d3d = Direct3DCreate8(D3D_SDK_VERSION);
	
	ASSERT(d3d != nullptr);
	
	UINT refreshRate = INT_MAX;
	D3DFORMAT format;

	if ( depth == 32 )
		format = D3DFMT_X8R8G8B8;
	else if ( depth == 24 )
		format = D3DFMT_R8G8B8;
	else
		format = D3DFMT_R5G6B5;
	
	UINT modeCount = d3d->GetAdapterModeCount(GcurSel);
	
	for ( UINT i = 0; i < modeCount; i++ )
	{
		D3DDISPLAYMODE mode;
		
		d3d->EnumAdapterModes(GcurSel, i, &mode);
		
		if ( mode.Width == width && mode.Height == height && mode.Format == format )
		{
			if ( mode.RefreshRate == 0 )
				return 0;

			if ( mode.RefreshRate < refreshRate && mode.RefreshRate >= 60 )
				refreshRate = mode.RefreshRate;
		}
	}
	
	d3d->Release();
	
	if ( refreshRate == -1 )
		return -1;

	return refreshRate;
}
*/
/*
 *****************************************************************************
 */
RwBool psSelectDevice()
{
	RwVideoMode vm;
	RwInt32 subSysNum;
	RwInt32 AutoRenderer = 0;

	const GLFWvidmode* desktopMode = glfwGetVideoMode(glfwGetPrimaryMonitor());
	if (desktopMode)
	{
		desktopWidth = desktopMode->width;
		desktopHeight = desktopMode->height;
	}

	RwBool modeFound = FALSE;

	if (!useDefault)
	{
		GnumSubSystems = RwEngineGetNumSubSystems();
		if (!GnumSubSystems)
		{
			return FALSE;
		}

		/* Just to be sure ... */
		GnumSubSystems = (GnumSubSystems > MAX_SUBSYSTEMS) ? MAX_SUBSYSTEMS : GnumSubSystems;

		/* Get the names of all the sub systems */
		for (subSysNum = 0; subSysNum < GnumSubSystems; subSysNum++)
		{
			RwEngineGetSubSystemInfo(&GsubSysInfo[subSysNum], subSysNum);
		}

		/* Get the default selection */
		GcurSel = RwEngineGetCurrentSubSystem();
		if (FrontEndMenuManager.m_nPrefsSubsystem < GnumSubSystems)
			GcurSel = FrontEndMenuManager.m_nPrefsSubsystem;
	}

	/* Set the driver to use the correct sub system */
	if (!RwEngineSetSubSystem(GcurSel))
	{
		return FALSE;
	}

	FrontEndMenuManager.m_nPrefsSubsystem = GcurSel;

	if (!useDefault)
	{
		if (FrontEndMenuManager.m_nPrefsWidth == 0 || FrontEndMenuManager.m_nPrefsHeight == 0 || FrontEndMenuManager.m_nPrefsDepth == 0)
		{
			const GLFWvidmode* mode = glfwGetVideoMode(glfwGetPrimaryMonitor());
			FrontEndMenuManager.m_nPrefsWidth = mode->width;
			FrontEndMenuManager.m_nPrefsHeight = mode->height;
			FrontEndMenuManager.m_nPrefsDepth = 32;
		}

		// Find the videomode that best fits what we got from the settings file
		bestWndMode = -1;
		RwInt32 bestFsMode = -1;
		RwInt32 firstFsMode = -1;
		RwInt32 bestWidth = -1;
		RwInt32 bestHeight = -1;
		RwInt32 bestDepth = -1;
		for (GcurSelVM = 0; GcurSelVM < RwEngineGetNumVideoModes(); GcurSelVM++)
		{
			RwEngineGetVideoModeInfo(&vm, GcurSelVM);

			if (!(vm.flags & rwVIDEOMODEEXCLUSIVE))
			{
				bestWndMode = GcurSelVM;
			}
			else
			{
				if (firstFsMode < 0)
					firstFsMode = GcurSelVM;
				// try the largest one that isn't larger than what we wanted
				if (vm.width >= bestWidth && vm.width <= FrontEndMenuManager.m_nPrefsWidth && vm.height >= bestHeight &&
				    vm.height <= FrontEndMenuManager.m_nPrefsHeight && vm.depth >= bestDepth && vm.depth <= FrontEndMenuManager.m_nPrefsDepth)
				{
					bestWidth = vm.width;
					bestHeight = vm.height;
					bestDepth = vm.depth;
					bestFsMode = GcurSelVM;
				}
			}
		}

		RwInt32 selectedFsMode = bestFsMode >= 0 ? bestFsMode : firstFsMode;
		GcurSelVM = selectedFsMode;
		if (GcurSelVM < 0 && FrontEndMenuManager.m_nPrefsWindowed)
			GcurSelVM = bestWndMode;
		if (GcurSelVM < 0)
		{
			printf("WARNING: Cannot find desired video mode, selecting device cancelled\n");
			return FALSE;
		}

		if (selectedFsMode >= 0)
		{
			FrontEndMenuManager.m_nDisplayVideoMode = selectedFsMode;
			FrontEndMenuManager.m_nPrefsVideoMode = FrontEndMenuManager.m_nDisplayVideoMode;
		}

		FrontEndMenuManager.m_nSelectedScreenMode = FrontEndMenuManager.m_nPrefsWindowed;
	}

	if (FrontEndMenuManager.m_nPrefsWindowed && bestWndMode < 0)
	{
		printf("WARNING: Cannot find windowed video mode, selecting device cancelled\n");
		return FALSE;
	}

	RwEngineGetVideoModeInfo(&vm, GcurSelVM);

	if ((!FrontEndMenuManager.m_nPrefsWindowed || (vm.flags & rwVIDEOMODEEXCLUSIVE)) && vm.width > 0 && vm.height > 0 && vm.depth > 0)
	{
		FrontEndMenuManager.m_nPrefsWidth = vm.width;
		FrontEndMenuManager.m_nPrefsHeight = vm.height;
		FrontEndMenuManager.m_nPrefsDepth = vm.depth;
	}
	if (FrontEndMenuManager.m_nPrefsWindowed)
		GcurSelVM = bestWndMode;

	if (!useDefault)
		FrontEndMenuManager.m_nCurrOption = 0;

	/* Set up the video mode and set the apps window
	* dimensions to match */
	if (!RwEngineSetVideoMode(GcurSelVM))
	{
		return FALSE;
	}
	/*
	TODO
	if (vm.flags & rwVIDEOMODEEXCLUSIVE)
	{
		debug("%dx%dx%d", vm.width, vm.height, vm.depth);
		
		UINT refresh = GetBestRefreshRate(vm.width, vm.height, vm.depth);
		
		if ( refresh != (UINT)-1 )
		{
			debug("refresh %d", refresh);
			RwD3D8EngineSetRefreshRate((RwUInt32)refresh);
		}
	}
	*/
	RsGlobal.maximumWidth = FrontEndMenuManager.m_nPrefsWidth;
	RsGlobal.maximumHeight = FrontEndMenuManager.m_nPrefsHeight;
	RsGlobal.width = FrontEndMenuManager.m_nPrefsWidth;
	RsGlobal.height = FrontEndMenuManager.m_nPrefsHeight;

	PSGLOBAL(fullScreen) = !FrontEndMenuManager.m_nPrefsWindowed;

	RwD3D8EngineSetMultiSamplingLevels(1 << FrontEndMenuManager.m_nPrefsMSAALevel);
	return TRUE;
}

void keypressCB(GLFWwindow* window, int key, int scancode, int action, int mods);
void resizeCB(GLFWwindow* window, int width, int height);
void scrollCB(GLFWwindow* window, double xoffset, double yoffset);
void cursorCB(GLFWwindow* window, double xpos, double ypos);
void cursorEnterCB(GLFWwindow* window, int entered);
void windowFocusCB(GLFWwindow* window, int focused);
void windowIconifyCB(GLFWwindow* window, int iconified);
void joysChangeCB(int jid, int event);

bool IsThisJoystickBlacklisted(int i)
{
	if (glfwJoystickIsGamepad(i))
		return false;

	const char* joyname = glfwGetJoystickName(i);

	if (gSelectedJoystickName[0] != '\0' && strncmp(joyname, gSelectedJoystickName, strlen(gSelectedJoystickName)) == 0)
		return false;

	return true;
}

void _InputInitialiseJoys()
{
	PSGLOBAL(joy1id) = -1;
	PSGLOBAL(joy2id) = -1;

	// Load our gamepad mappings.
	char bundledPath[FILEMGR_PATH_SIZE];
	const char* gamepadDbPath =
	    CFileMgr::ResolveBundledGameFile("gamecontrollerdb.txt", bundledPath, sizeof(bundledPath)) ? bundledPath : "gamecontrollerdb.txt";
	FILE* f = fcaseopen(gamepadDbPath, "rb");
	if (f)
	{
		fseek(f, 0, SEEK_END);
		size_t fsize = ftell(f);
		fseek(f, 0, SEEK_SET);

		char* db = (char*)malloc(fsize + 1);
		if (fread(db, 1, fsize, f) == fsize)
		{
			db[fsize] = '\0';

			if (glfwUpdateGamepadMappings(db) == GLFW_FALSE)
				Error("glfwUpdateGamepadMappings didn't succeed, check %s.\n", gamepadDbPath);
		}
		else
			Error("fread on %s wasn't successful.\n", gamepadDbPath);

		free(db);
		fclose(f);
	}
	else
		printf("You don't seem to have copied %s file from reVC/gamefiles to GTA: Vice City directory. Some gamepads may not be recognized.\n", gamepadDbPath);

	// But always overwrite it with the one in SDL_GAMECONTROLLERCONFIG.
	char const* EnvControlConfig = getenv("SDL_GAMECONTROLLERCONFIG");
	if (EnvControlConfig != nullptr)
	{
		glfwUpdateGamepadMappings(EnvControlConfig);
	}

	for (int i = 0; i <= GLFW_JOYSTICK_LAST; i++)
	{
		if (glfwJoystickPresent(i) && !IsThisJoystickBlacklisted(i))
		{
			if (PSGLOBAL(joy1id) == -1)
				PSGLOBAL(joy1id) = i;
			else if (PSGLOBAL(joy2id) == -1)
				PSGLOBAL(joy2id) = i;
			else
				break;
		}
	}

	if (PSGLOBAL(joy1id) != -1)
	{
		int count;
		glfwGetJoystickButtons(PSGLOBAL(joy1id), &count);
		strcpy(gSelectedJoystickName, glfwGetJoystickName(PSGLOBAL(joy1id)));
		ControlsManager.InitDefaultControlConfigJoyPad(count);
	}
}

int lastCursorMode = GLFW_CURSOR_HIDDEN;
long _InputInitialiseMouse(bool exclusive)
{
	// Disabled = keep cursor centered and hide
	lastCursorMode = exclusive ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_HIDDEN;
	glfwSetInputMode(PSGLOBAL(window), GLFW_CURSOR, lastCursorMode);
	if (exclusive && glfwGetWindowAttrib(PSGLOBAL(window), GLFW_FOCUSED))
		PSGLOBAL(cursorIsInWindow) = true;
	return 0;
}

void _InputShutdownMouse()
{
	lastCursorMode = GLFW_CURSOR_NORMAL;
	glfwSetInputMode(PSGLOBAL(window), GLFW_CURSOR, lastCursorMode);
}

static void centreMouseForDesktop()
{
	if (desktopWidth > 0 && desktopHeight > 0)
		glfwSetCursorPos(PSGLOBAL(window), desktopWidth * 0.5, desktopHeight * 0.5);
}

// Not "needs exclusive" on GLFW, but more like "needs to change mode"
bool _InputMouseNeedsExclusive()
{
	// That was the cause of infamous mouse bug on Win.

	RwVideoMode vm;
	RwEngineGetVideoModeInfo(&vm, GcurSelVM);

	// If windowed, free the cursor on menu(where this func. is called and DISABLED-HIDDEN transition is done accordingly)
	// If it's fullscreen, be sure that it didn't stuck on HIDDEN.
	return !(vm.flags & rwVIDEOMODEEXCLUSIVE) || lastCursorMode == GLFW_CURSOR_HIDDEN;
}

void psPostRWinit()
{
	RwVideoMode vm;
	RwEngineGetVideoModeInfo(&vm, GcurSelVM);

	glfwSetFramebufferSizeCallback(PSGLOBAL(window), resizeCB);
	glfwSetKeyCallback(PSGLOBAL(window), keypressCB);
	glfwSetScrollCallback(PSGLOBAL(window), scrollCB);
	glfwSetCursorPosCallback(PSGLOBAL(window), cursorCB);
	glfwSetCursorEnterCallback(PSGLOBAL(window), cursorEnterCB);
	glfwSetWindowIconifyCallback(PSGLOBAL(window), windowIconifyCB);
	glfwSetWindowFocusCallback(PSGLOBAL(window), windowFocusCB);
	glfwSetJoystickCallback(joysChangeCB);

	_InputInitialiseJoys();
	_InputInitialiseMouse(false);

	if (!(vm.flags & rwVIDEOMODEEXCLUSIVE))
		glfwSetWindowSize(PSGLOBAL(window), RsGlobal.maximumWidth, RsGlobal.maximumHeight);

	// Make sure all keys are released
	CPad::GetPad(0)->Clear(true);
	CPad::GetPad(1)->Clear(true);
}

/*
 *****************************************************************************
 */
RwBool _psSetVideoMode(RwInt32 subSystem, RwInt32 videoMode)
{
	RwInitialised = FALSE;

	_InputShutdownMouse();
	centreMouseForDesktop();
	RsEventHandler(rsRWTERMINATE, nullptr);

	GcurSel = subSystem;
	GcurSelVM = videoMode;

	useDefault = TRUE;

	if (RsEventHandler(rsRWINITIALIZE, &openParams) == rsEVENTERROR)
		return FALSE;

	RwInitialised = TRUE;
	useDefault = FALSE;

	RwRect r;

	r.x = 0;
	r.y = 0;
	r.w = RsGlobal.maximumWidth;
	r.h = RsGlobal.maximumHeight;

	RsEventHandler(rsCAMERASIZE, &r);

	psPostRWinit();

	return TRUE;
}

/*
 *****************************************************************************
 */
static RwChar** CommandLineToArgv(RwChar* cmdLine, RwInt32* argCount)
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

void resizeCB(GLFWwindow* window, int width, int height)
{
	/*
	* Handle event to ensure window contents are displayed during re-size
	* as this can be disabled by the user, then if there is not enough
	* memory things don't work.
	*/
	/* redraw window */

	if (RwInitialised && gGameState == GS_PLAYING_GAME)
	{
		RsEventHandler(rsIDLE, (void*)TRUE);
	}

	if (RwInitialised && height > 0 && width > 0)
	{
		RwRect r;

		// TODO fix artifacts of resizing with mouse
		RsGlobal.maximumHeight = height;
		RsGlobal.maximumWidth = width;

		r.x = 0;
		r.y = 0;
		r.w = width;
		r.h = height;

		RsEventHandler(rsCAMERASIZE, &r);
	}
	//	glfwSetWindowPos(window, 0, 0);
}

void scrollCB(GLFWwindow* window, double xoffset, double yoffset)
{
	PSGLOBAL(mouseWheel) = yoffset;
}

bool lshiftStatus = false;
bool rshiftStatus = false;

int keymap[GLFW_KEY_LAST + 1];

static void initkeymap()
{
	int i;
	for (i = 0; i < GLFW_KEY_LAST + 1; i++)
		keymap[i] = rsNULL;

	keymap[GLFW_KEY_SPACE] = ' ';
	keymap[GLFW_KEY_APOSTROPHE] = '\'';
	keymap[GLFW_KEY_COMMA] = ',';
	keymap[GLFW_KEY_MINUS] = '-';
	keymap[GLFW_KEY_PERIOD] = '.';
	keymap[GLFW_KEY_SLASH] = '/';
	keymap[GLFW_KEY_0] = '0';
	keymap[GLFW_KEY_1] = '1';
	keymap[GLFW_KEY_2] = '2';
	keymap[GLFW_KEY_3] = '3';
	keymap[GLFW_KEY_4] = '4';
	keymap[GLFW_KEY_5] = '5';
	keymap[GLFW_KEY_6] = '6';
	keymap[GLFW_KEY_7] = '7';
	keymap[GLFW_KEY_8] = '8';
	keymap[GLFW_KEY_9] = '9';
	keymap[GLFW_KEY_SEMICOLON] = ';';
	keymap[GLFW_KEY_EQUAL] = '=';
	keymap[GLFW_KEY_A] = 'A';
	keymap[GLFW_KEY_B] = 'B';
	keymap[GLFW_KEY_C] = 'C';
	keymap[GLFW_KEY_D] = 'D';
	keymap[GLFW_KEY_E] = 'E';
	keymap[GLFW_KEY_F] = 'F';
	keymap[GLFW_KEY_G] = 'G';
	keymap[GLFW_KEY_H] = 'H';
	keymap[GLFW_KEY_I] = 'I';
	keymap[GLFW_KEY_J] = 'J';
	keymap[GLFW_KEY_K] = 'K';
	keymap[GLFW_KEY_L] = 'L';
	keymap[GLFW_KEY_M] = 'M';
	keymap[GLFW_KEY_N] = 'N';
	keymap[GLFW_KEY_O] = 'O';
	keymap[GLFW_KEY_P] = 'P';
	keymap[GLFW_KEY_Q] = 'Q';
	keymap[GLFW_KEY_R] = 'R';
	keymap[GLFW_KEY_S] = 'S';
	keymap[GLFW_KEY_T] = 'T';
	keymap[GLFW_KEY_U] = 'U';
	keymap[GLFW_KEY_V] = 'V';
	keymap[GLFW_KEY_W] = 'W';
	keymap[GLFW_KEY_X] = 'X';
	keymap[GLFW_KEY_Y] = 'Y';
	keymap[GLFW_KEY_Z] = 'Z';
	keymap[GLFW_KEY_LEFT_BRACKET] = '[';
	keymap[GLFW_KEY_BACKSLASH] = '\\';
	keymap[GLFW_KEY_RIGHT_BRACKET] = ']';
	keymap[GLFW_KEY_GRAVE_ACCENT] = '`';
	keymap[GLFW_KEY_ESCAPE] = rsESC;
	keymap[GLFW_KEY_ENTER] = rsENTER;
	keymap[GLFW_KEY_TAB] = rsTAB;
	keymap[GLFW_KEY_BACKSPACE] = rsBACKSP;
	keymap[GLFW_KEY_INSERT] = rsINS;
	keymap[GLFW_KEY_DELETE] = rsDEL;
	keymap[GLFW_KEY_RIGHT] = rsRIGHT;
	keymap[GLFW_KEY_LEFT] = rsLEFT;
	keymap[GLFW_KEY_DOWN] = rsDOWN;
	keymap[GLFW_KEY_UP] = rsUP;
	keymap[GLFW_KEY_PAGE_UP] = rsPGUP;
	keymap[GLFW_KEY_PAGE_DOWN] = rsPGDN;
	keymap[GLFW_KEY_HOME] = rsHOME;
	keymap[GLFW_KEY_END] = rsEND;
	keymap[GLFW_KEY_CAPS_LOCK] = rsCAPSLK;
	keymap[GLFW_KEY_SCROLL_LOCK] = rsSCROLL;
	keymap[GLFW_KEY_NUM_LOCK] = rsNUMLOCK;
	keymap[GLFW_KEY_PRINT_SCREEN] = rsNULL;
	keymap[GLFW_KEY_PAUSE] = rsPAUSE;

	keymap[GLFW_KEY_F1] = rsF1;
	keymap[GLFW_KEY_F2] = rsF2;
	keymap[GLFW_KEY_F3] = rsF3;
	keymap[GLFW_KEY_F4] = rsF4;
	keymap[GLFW_KEY_F5] = rsF5;
	keymap[GLFW_KEY_F6] = rsF6;
	keymap[GLFW_KEY_F7] = rsF7;
	keymap[GLFW_KEY_F8] = rsF8;
	keymap[GLFW_KEY_F9] = rsF9;
	keymap[GLFW_KEY_F10] = rsF10;
	keymap[GLFW_KEY_F11] = rsF11;
	keymap[GLFW_KEY_F12] = rsF12;
	keymap[GLFW_KEY_F13] = rsNULL;
	keymap[GLFW_KEY_F14] = rsNULL;
	keymap[GLFW_KEY_F15] = rsNULL;
	keymap[GLFW_KEY_F16] = rsNULL;
	keymap[GLFW_KEY_F17] = rsNULL;
	keymap[GLFW_KEY_F18] = rsNULL;
	keymap[GLFW_KEY_F19] = rsNULL;
	keymap[GLFW_KEY_F20] = rsNULL;
	keymap[GLFW_KEY_F21] = rsNULL;
	keymap[GLFW_KEY_F22] = rsNULL;
	keymap[GLFW_KEY_F23] = rsNULL;
	keymap[GLFW_KEY_F24] = rsNULL;
	keymap[GLFW_KEY_F25] = rsNULL;
	keymap[GLFW_KEY_KP_0] = rsPADINS;
	keymap[GLFW_KEY_KP_1] = rsPADEND;
	keymap[GLFW_KEY_KP_2] = rsPADDOWN;
	keymap[GLFW_KEY_KP_3] = rsPADPGDN;
	keymap[GLFW_KEY_KP_4] = rsPADLEFT;
	keymap[GLFW_KEY_KP_5] = rsPAD5;
	keymap[GLFW_KEY_KP_6] = rsPADRIGHT;
	keymap[GLFW_KEY_KP_7] = rsPADHOME;
	keymap[GLFW_KEY_KP_8] = rsPADUP;
	keymap[GLFW_KEY_KP_9] = rsPADPGUP;
	keymap[GLFW_KEY_KP_DECIMAL] = rsPADDEL;
	keymap[GLFW_KEY_KP_DIVIDE] = rsDIVIDE;
	keymap[GLFW_KEY_KP_MULTIPLY] = rsTIMES;
	keymap[GLFW_KEY_KP_SUBTRACT] = rsMINUS;
	keymap[GLFW_KEY_KP_ADD] = rsPLUS;
	keymap[GLFW_KEY_KP_ENTER] = rsPADENTER;
	keymap[GLFW_KEY_KP_EQUAL] = rsNULL;
	keymap[GLFW_KEY_LEFT_SHIFT] = rsLSHIFT;
	keymap[GLFW_KEY_LEFT_CONTROL] = rsLCTRL;
	keymap[GLFW_KEY_LEFT_ALT] = rsLALT;
	keymap[GLFW_KEY_LEFT_SUPER] = rsLWIN;
	keymap[GLFW_KEY_RIGHT_SHIFT] = rsRSHIFT;
	keymap[GLFW_KEY_RIGHT_CONTROL] = rsRCTRL;
	keymap[GLFW_KEY_RIGHT_ALT] = rsRALT;
	keymap[GLFW_KEY_RIGHT_SUPER] = rsRWIN;
	keymap[GLFW_KEY_MENU] = rsNULL;
}

void keypressCB(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	if (key >= 0 && key <= GLFW_KEY_LAST && action != GLFW_REPEAT)
	{
		RsKeyCodes ks = (RsKeyCodes)keymap[key];

		if (key == GLFW_KEY_LEFT_SHIFT)
			lshiftStatus = action != GLFW_RELEASE;

		if (key == GLFW_KEY_RIGHT_SHIFT)
			rshiftStatus = action != GLFW_RELEASE;

		if (action == GLFW_RELEASE)
			RsKeyboardEventHandler(rsKEYUP, &ks);
		else if (action == GLFW_PRESS)
			RsKeyboardEventHandler(rsKEYDOWN, &ks);
	}
}

// R* calls that in ControllerConfig, idk why
void _InputTranslateShiftKeyUpDown(RsKeyCodes* rs)
{
	RsKeyboardEventHandler(lshiftStatus ? rsKEYDOWN : rsKEYUP, &(*rs = rsLSHIFT));
	RsKeyboardEventHandler(rshiftStatus ? rsKEYDOWN : rsKEYUP, &(*rs = rsRSHIFT));
}

// TODO this only works in frontend(and luckily only frontend use this). Fun fact: if I get pos manually in game, glfw reports that it's > 32000
void cursorCB(GLFWwindow* window, double xpos, double ypos)
{
	if (!FrontEndMenuManager.m_bMenuActive)
		return;

	int winw, winh;
	glfwGetWindowSize(PSGLOBAL(window), &winw, &winh);
	FrontEndMenuManager.m_nMouseTempPosX = xpos * ((double)RsGlobal.maximumWidth / winw);
	FrontEndMenuManager.m_nMouseTempPosY = ypos * ((double)RsGlobal.maximumHeight / winh);
}

void cursorEnterCB(GLFWwindow* window, int entered)
{
	PSGLOBAL(cursorIsInWindow) = !!entered;
}

void windowFocusCB(GLFWwindow* window, int focused)
{
	WindowFocused = !!focused;
	if (!focused)
		PSGLOBAL(cursorIsInWindow) = false;
	else if (lastCursorMode == GLFW_CURSOR_DISABLED || glfwGetWindowAttrib(window, GLFW_HOVERED))
		PSGLOBAL(cursorIsInWindow) = true;
}

void windowIconifyCB(GLFWwindow* window, int iconified)
{
	WindowIconified = !!iconified;
}

/*
 *****************************************************************************
 */
int PASCAL WinMain(HINSTANCE instance, HINSTANCE prevInstance __RWUNUSED__, CMDSTR cmdLine, int cmdShow)
{
	RwInt32 argc;
	RwChar** argv;
	SystemParametersInfo(SPI_SETFOREGROUNDLOCKTIMEOUT, 0, nullptr, SPIF_SENDCHANGE);

	if (strstr(cmdLine, "-console"))
	{
		AllocConsole();
		freopen("CONIN$", "r", stdin);
		freopen("CONOUT$", "w", stdout);
		freopen("CONOUT$", "w", stderr);
	}

	RwV2d pos;
	RwInt32 i;

	/* 
	 * Initialize the platform independent data.
	 * This will in turn initialize the platform specific data...
	 */
	if (RsEventHandler(rsINITIALIZE, nullptr) == rsEVENTERROR)
	{
		return FALSE;
	}

	/*
	 * Get proper command line params, cmdLine passed to us does not
	 * work properly under all circumstances...
	 */
	cmdLine = GetCommandLine();

	/*
	 * Parse command line into standard (argv, argc) parameters...
	 */
	argv = CommandLineToArgv(cmdLine, &argc);

	/* 
	 * Parse command line parameters (except program name) one at 
	 * a time BEFORE RenderWare initialization...
	 */
	for (i = 1; i < argc; i++)
	{
		RsEventHandler(rsPREINITCOMMANDLINE, argv[i]);
	}

	/*
	 * Parameters to be used in RwEngineOpen / rsRWINITIALISE event
	 */

	openParams.width = RsGlobal.maximumWidth;
	openParams.height = RsGlobal.maximumHeight;
	openParams.windowtitle = RsGlobal.appName;
	openParams.window = &PSGLOBAL(window);

	ControlsManager.MakeControllerActionsBlank();
	ControlsManager.InitDefaultControlConfiguration();

	/* 
	 * Initialize the 3D (RenderWare) components of the app...
	 */
	if (rsEVENTERROR == RsEventHandler(rsRWINITIALIZE, &openParams))
	{
		RsEventHandler(rsTERMINATE, nullptr);

		return 0;
	}

	HWND wnd = glfwGetWin32Window(PSGLOBAL(window));

	HICON icon = LoadIcon(instance, MAKEINTRESOURCE(IDI_MAIN_ICON));

	SendMessage(wnd, WM_SETICON, ICON_BIG, (LPARAM)icon);
	SendMessage(wnd, WM_SETICON, ICON_SMALL, (LPARAM)icon);

	psPostRWinit();

	ControlsManager.InitDefaultControlConfigMouse(MousePointerStateHelper.GetMouseSetUp());

	//	glfwSetWindowPos(PSGLOBAL(window), 0, 0);

	/* 
	 * Parse command line parameters (except program name) one at 
	 * a time AFTER RenderWare initialization...
	 */
	for (i = 1; i < argc; i++)
	{
		RsEventHandler(rsCOMMANDLINE, argv[i]);
	}

	/* 
	 * Force a camera resize event...
	 */
	{
		RwRect r;

		r.x = 0;
		r.y = 0;
		r.w = RsGlobal.maximumWidth;
		r.h = RsGlobal.maximumHeight;

		RsEventHandler(rsCAMERASIZE, &r);
	}
	SystemParametersInfo(SPI_SETPOWEROFFACTIVE, FALSE, nullptr, SPIF_SENDCHANGE);
	SystemParametersInfo(SPI_SETLOWPOWERACTIVE, FALSE, nullptr, SPIF_SENDCHANGE);

	STICKYKEYS SavedStickyKeys;
	SavedStickyKeys.cbSize = sizeof(STICKYKEYS);

	SystemParametersInfo(SPI_GETSTICKYKEYS, sizeof(STICKYKEYS), &SavedStickyKeys, SPIF_SENDCHANGE);

	STICKYKEYS NewStickyKeys;
	NewStickyKeys.cbSize = sizeof(STICKYKEYS);
	NewStickyKeys.dwFlags = SKF_TWOKEYSOFF;

	SystemParametersInfo(SPI_SETSTICKYKEYS, sizeof(STICKYKEYS), &NewStickyKeys, SPIF_SENDCHANGE);

	{
		CFileMgr::SetDirMyDocuments();

		// At this point InitDefaultControlConfigJoyPad must have set all bindings to default and ms_padButtonsInited to number of detected buttons.
		// We will load stored bindings below, but let's cache ms_padButtonsInited before LoadINIControllerSettings and LoadSettings clears it,
		// so we can add new joy bindings **on top of** stored bindings.
		int connectedPadButtons = ControlsManager.ms_padButtonsInited;

		int32_t gta3set = CFileMgr::OpenFile("gta_vc.set", "r");

		if (gta3set)
		{
			ControlsManager.LoadSettings(gta3set);
			CFileMgr::CloseFile(gta3set);
		}

		CFileMgr::SetDir("");

		LoadINIControllerSettings();
		if (connectedPadButtons != 0)
			ControlsManager.InitDefaultControlConfigJoyPad(connectedPadButtons); // add (connected-saved) amount of new button assignments on top of ours

		// these have 2 purposes: creating .ini at the start, and adding newly introduced settings to old .ini at the start
		SaveINISettings();
		SaveINIControllerSettings();
	}

	SetErrorMode(SEM_FAILCRITICALERRORS);

	initkeymap();

	while (TRUE)
	{
		RwInitialised = TRUE;

		/* 
		* Set the initial mouse position...
		*/
		pos.x = RsGlobal.maximumWidth * 0.5f;
		pos.y = RsGlobal.maximumHeight * 0.5f;

		RsMouseSetPos(&pos);

		/*
		* Enter the message processing loop...
		*/

		if (gbModelViewer)
		{
			// This is TheModelViewer in LCS
			LoadingScreen("Loading the ModelViewer", nullptr, GetRandomSplashScreen());
			CAnimViewer::Initialise();
			CTimer::Update();
			FrontEndMenuManager.m_bGameNotLoaded = false;
		}

		while (!RsGlobal.quit && !FrontEndMenuManager.m_bWantToRestart && !glfwWindowShouldClose(PSGLOBAL(window)))
		{
			glfwPollEvents();
			if (gbModelViewer)
			{
				// This is TheModelViewerCore in LCS
				TheModelViewer();
			}
			else if (ForegroundApp)
			{
				switch (gGameState)
				{
					case GS_START_UP:
					{
						gGameState = GS_INIT_ONCE;
						TRACE("gGameState = GS_INIT_ONCE");
						break;
					}

					case GS_INIT_LOGO_MPEG:
					{
						//if (!startupDeactivate)
						//    PlayMovieInWindow(cmdShow, "movies\\Logo.mpg");
						gGameState = GS_LOGO_MPEG;
						TRACE("gGameState = GS_LOGO_MPEG;");
						break;
					}

					case GS_LOGO_MPEG:
					{
						//					    CPad::UpdatePads();

						//					    if (startupDeactivate || ControlsManager.GetJoyButtonJustDown() != 0)
						++gGameState;
						//					    else if (CPad::GetPad(0)->GetLeftMouseJustDown())
						//						    ++gGameState;
						//					    else if (CPad::GetPad(0)->GetEnterJustDown())
						//						    ++gGameState;
						//					    else if (CPad::GetPad(0)->GetCharJustDown(' '))
						//						    ++gGameState;
						//					    else if (CPad::GetPad(0)->GetAltJustDown())
						//						    ++gGameState;
						//					    else if (CPad::GetPad(0)->GetTabJustDown())
						//						    ++gGameState;

						break;
					}

					case GS_INIT_INTRO_MPEG:
					{
						//#ifndef NO_MOVIES
						//					    CloseClip();
						//					    CoUninitialize();
						//#endif
						//
						//					    if (CMenuManager::OS_Language == LANG_FRENCH || CMenuManager::OS_Language == LANG_GERMAN)
						//						    PlayMovieInWindow(cmdShow, "movies\\GTAtitlesGER.mpg");
						//					    else
						//						    PlayMovieInWindow(cmdShow, "movies\\GTAtitles.mpg");

						gGameState = GS_INTRO_MPEG;
						TRACE("gGameState = GS_INTRO_MPEG;");
						break;
					}

					case GS_INTRO_MPEG:
					{
						//					    CPad::UpdatePads();
						//
						//					    if (startupDeactivate || ControlsManager.GetJoyButtonJustDown() != 0)
						++gGameState;
						//					    else if (CPad::GetPad(0)->GetLeftMouseJustDown())
						//						    ++gGameState;
						//					    else if (CPad::GetPad(0)->GetEnterJustDown())
						//						    ++gGameState;
						//					    else if (CPad::GetPad(0)->GetCharJustDown(' '))
						//						    ++gGameState;
						//					    else if (CPad::GetPad(0)->GetAltJustDown())
						//						    ++gGameState;
						//					    else if (CPad::GetPad(0)->GetTabJustDown())
						//						    ++gGameState;

						break;
					}

					case GS_INIT_ONCE:
					{
						//CoUninitialize();

						LoadingScreen(nullptr, nullptr, "loadsc0");
						// LoadingScreen(nullptr, nullptr, "loadsc0"); // duplicate
						if (!CGame::InitialiseOnceAfterRW())
							RsGlobal.quit = TRUE;

						gGameState = GS_INIT_FRONTEND;
						TRACE("gGameState = GS_INIT_FRONTEND;");
						break;
					}
					case GS_INIT_FRONTEND:
					{
						LoadingScreen(nullptr, nullptr, "loadsc0");
						// LoadingScreen(nullptr, nullptr, "loadsc0"); // duplicate

						FrontEndMenuManager.m_bGameNotLoaded = true;

						FrontEndMenuManager.m_bStartUpFrontEndRequested = true;

						if (defaultFullscreenRes)
						{
							defaultFullscreenRes = FALSE;
							FrontEndMenuManager.m_nPrefsVideoMode = GcurSelVM;
							FrontEndMenuManager.m_nDisplayVideoMode = GcurSelVM;
						}

						gGameState = GS_FRONTEND;
						TRACE("gGameState = GS_FRONTEND;");
						break;
					}

					case GS_FRONTEND:
					{
						if (!WindowIconified)
							RsEventHandler(rsFRONTENDIDLE, nullptr);

						if (!FrontEndMenuManager.m_bMenuActive || FrontEndMenuManager.m_bWantToLoad)
						{
							gGameState = GS_INIT_PLAYING_GAME;
							TRACE("gGameState = GS_INIT_PLAYING_GAME;");
						}

						if (FrontEndMenuManager.m_bWantToLoad)
						{
							InitialiseGame();
							FrontEndMenuManager.m_bGameNotLoaded = false;
							gGameState = GS_PLAYING_GAME;
							TRACE("gGameState = GS_PLAYING_GAME;");
						}
						break;
					}

					case GS_INIT_PLAYING_GAME:
					{
						InitialiseGame();

						FrontEndMenuManager.m_bGameNotLoaded = false;
						gGameState = GS_PLAYING_GAME;
						TRACE("gGameState = GS_PLAYING_GAME;");
						break;
					}

					case GS_PLAYING_GAME:
					{
						float ms = (float)CTimer::GetCurrentTimeInCycles() / (float)CTimer::GetCyclesPerMillisecond();
						if (RwInitialised)
						{
							if (!FrontEndMenuManager.m_PrefsFrameLimiter || (1000.0f / (float)RsGlobal.maxFPS) < ms)
								RsEventHandler(rsIDLE, (void*)TRUE);
						}
						break;
					}
				}
			}
			else
			{
				if (RwCameraBeginUpdate(Scene.camera))
				{
					RwCameraEndUpdate(Scene.camera);
					ForegroundApp = TRUE;
					RsEventHandler(rsACTIVATE, (void*)TRUE);
				}
			}
		}

		/* 
		* About to shut down - block resize events again...
		*/
		RwInitialised = FALSE;

		FrontEndMenuManager.UnloadTextures();
		if (!FrontEndMenuManager.m_bWantToRestart)
			break;

		CPad::ResetCheats();
		CPad::StopPadsShaking();

		DMAudio.ChangeMusicMode(MUSICMODE_DISABLE);

		CTimer::Stop();

		if (FrontEndMenuManager.m_bWantToLoad)
		{
			CGame::ShutDownForRestart();
			CGame::InitialiseWhenRestarting();
			DMAudio.ChangeMusicMode(MUSICMODE_GAME);
			LoadSplash(GetLevelSplashScreen(CGame::currLevel));
			FrontEndMenuManager.m_bWantToLoad = false;
		}
		else
		{
			if (gbModelViewer)
				CAnimViewer::Shutdown();
			else if (gGameState == GS_PLAYING_GAME)
				CGame::ShutDown();

			CTimer::Stop();

			if (FrontEndMenuManager.m_bFirstTime == true)
			{
				gGameState = GS_INIT_FRONTEND;
				TRACE("gGameState = GS_INIT_FRONTEND;");
			}
			else
			{
				gGameState = GS_INIT_PLAYING_GAME;
				TRACE("gGameState = GS_INIT_PLAYING_GAME;");
			}
		}

		FrontEndMenuManager.m_bFirstTime = false;
		FrontEndMenuManager.m_bWantToRestart = false;
	}

	if (gbModelViewer)
		CAnimViewer::Shutdown();
	else if (gGameState == GS_PLAYING_GAME)
		CGame::ShutDown();

	DMAudio.Terminate();

	_psFreeVideoModeList();

	/*
	 * Tidy up the 3D (RenderWare) components of the application...
	 */
	_InputShutdownMouse();
	centreMouseForDesktop();
	RsEventHandler(rsRWTERMINATE, nullptr);

	/*
	 * Free the platform dependent data...
	 */
	RsEventHandler(rsTERMINATE, nullptr);

	/* 
	 * Free the argv strings...
	 */
	free(argv);

	SystemParametersInfo(SPI_SETSTICKYKEYS, sizeof(STICKYKEYS), &SavedStickyKeys, SPIF_SENDCHANGE);
	SystemParametersInfo(SPI_SETPOWEROFFACTIVE, TRUE, nullptr, SPIF_SENDCHANGE);
	SystemParametersInfo(SPI_SETLOWPOWERACTIVE, TRUE, nullptr, SPIF_SENDCHANGE);
	SetErrorMode(0);

	return 0;
}

/*
 *****************************************************************************
 */

RwV2d leftStickPos;
RwV2d rightStickPos;

void CapturePad(RwInt32 padID)
{
	int8_t glfwPad = -1;

	if (padID == 0)
		glfwPad = PSGLOBAL(joy1id);
	else if (padID == 1)
		glfwPad = PSGLOBAL(joy2id);
	else
		assert("invalid padID");

	if (glfwPad == -1)
		return;

	int numButtons, numAxes;
	const uint8_t* buttons = glfwGetJoystickButtons(glfwPad, &numButtons);
	const float* axes = glfwGetJoystickAxes(glfwPad, &numAxes);
	GLFWgamepadstate gamepadState;

	if (ControlsManager.m_bFirstCapture == false)
	{
		memcpy(&ControlsManager.m_OldState, &ControlsManager.m_NewState, sizeof(ControlsManager.m_NewState));
	}
	else
	{
		// In case connected gamepad doesn't have L-R trigger axes.
		ControlsManager.m_NewState.mappedButtons[15] = ControlsManager.m_NewState.mappedButtons[16] = 0;
	}

	memcpy(ControlsManager.m_NewState.buttons, buttons, sizeof(ControlsManager.m_NewState.buttons));
	ControlsManager.m_NewState.numButtons = numButtons;
	ControlsManager.m_NewState.id = glfwPad;
	ControlsManager.m_NewState.isGamepad = glfwGetGamepadState(glfwPad, &gamepadState);
	if (ControlsManager.m_NewState.isGamepad)
	{
		memcpy(&ControlsManager.m_NewState.mappedButtons, gamepadState.buttons, sizeof(gamepadState.buttons));
		float lt = gamepadState.axes[GLFW_GAMEPAD_AXIS_LEFT_TRIGGER], rt = gamepadState.axes[GLFW_GAMEPAD_AXIS_RIGHT_TRIGGER];

		// glfw returns 0.0 for non-existent axises(which is bullocks) so we treat it as deadzone, and keep value of previous frame.
		// otherwise if this axis is present, -1 = released, 1 = pressed
		if (lt != 0.0f)
			ControlsManager.m_NewState.mappedButtons[15] = lt > -0.8f;

		if (rt != 0.0f)
			ControlsManager.m_NewState.mappedButtons[16] = rt > -0.8f;
	}
	// TODO? L2-R2 axes(not buttons-that's fine) on joysticks that don't have SDL gamepad mapping AREN'T handled, and I think it's impossible to do without mapping.

	if (ControlsManager.m_bFirstCapture == true)
	{
		memcpy(&ControlsManager.m_OldState, &ControlsManager.m_NewState, sizeof(ControlsManager.m_NewState));

		ControlsManager.m_bFirstCapture = false;
	}

	RsPadButtonStatus bs;
	bs.padID = padID;

	RsPadEventHandler(rsPADBUTTONUP, (void*)&bs);

	// Gamepad axes are guaranteed to return 0.0f if that particular gamepad doesn't have that axis.
	// And that's really good for sticks, because gamepads return 0.0 for them when sticks are in released state.
	if (glfwPad != -1)
	{
		leftStickPos.x = ControlsManager.m_NewState.isGamepad ? gamepadState.axes[GLFW_GAMEPAD_AXIS_LEFT_X] : numAxes >= 1 ? axes[0] : 0.0f;
		leftStickPos.y = ControlsManager.m_NewState.isGamepad ? gamepadState.axes[GLFW_GAMEPAD_AXIS_LEFT_Y] : numAxes >= 2 ? axes[1] : 0.0f;

		rightStickPos.x = ControlsManager.m_NewState.isGamepad ? gamepadState.axes[GLFW_GAMEPAD_AXIS_RIGHT_X] : numAxes >= 3 ? axes[2] : 0.0f;
		rightStickPos.y = ControlsManager.m_NewState.isGamepad ? gamepadState.axes[GLFW_GAMEPAD_AXIS_RIGHT_Y] : numAxes >= 4 ? axes[3] : 0.0f;
	}

	{
		if (CPad::m_bMapPadOneToPadTwo)
			bs.padID = 1;

		RsPadEventHandler(rsPADBUTTONUP, (void*)&bs);
		RsPadEventHandler(rsPADBUTTONDOWN, (void*)&bs);
	}

	{
		if (CPad::m_bMapPadOneToPadTwo)
			bs.padID = 1;

		CPad* pad = CPad::GetPad(bs.padID);

		if (Abs(leftStickPos.x) > 0.3f)
			pad->PCTempJoyState.LeftStickX = (int32_t)(leftStickPos.x * 128.0f);

		if (Abs(leftStickPos.y) > 0.3f)
			pad->PCTempJoyState.LeftStickY = (int32_t)(leftStickPos.y * 128.0f);

		if (Abs(rightStickPos.x) > 0.3f)
			pad->PCTempJoyState.RightStickX = (int32_t)(rightStickPos.x * 128.0f);

		if (Abs(rightStickPos.y) > 0.3f)
			pad->PCTempJoyState.RightStickY = (int32_t)(rightStickPos.y * 128.0f);
	}

	_psHandleVibration();

	return;
}

void joysChangeCB(int jid, int event)
{
	if (event == GLFW_CONNECTED && !IsThisJoystickBlacklisted(jid))
	{
		if (PSGLOBAL(joy1id) == -1)
		{
			PSGLOBAL(joy1id) = jid;
			strcpy(gSelectedJoystickName, glfwGetJoystickName(jid));
			// This is behind LOAD_INI_SETTINGS, because otherwise the Init call below will destroy/overwrite your bindings.
			int count;
			glfwGetJoystickButtons(PSGLOBAL(joy1id), &count);
			ControlsManager.InitDefaultControlConfigJoyPad(count);
		}
		else if (PSGLOBAL(joy2id) == -1)
			PSGLOBAL(joy2id) = jid;
	}
	else if (event == GLFW_DISCONNECTED)
	{
		if (PSGLOBAL(joy1id) == jid)
		{
			PSGLOBAL(joy1id) = -1;
		}
		else if (PSGLOBAL(joy2id) == jid)
			PSGLOBAL(joy2id) = -1;
	}
}

int strcasecmp(const char* str1, const char* str2)
{
	return _strcmpi(str1, str2);
}
int strncasecmp(const char* str1, const char* str2, size_t len)
{
	return _strnicmp(str1, str2, len);
}
