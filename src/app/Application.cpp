#include "Application.h"

#include <shlobj.h>
#include <basetsd.h>
#include <mmsystem.h>
#include <regstr.h>
#include <shellapi.h>
#include <windowsx.h>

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

#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>

#include "glfw.h"

// Former WinMain locals, shared between Init, Run and Shutdown
static RwInt32 argc;
static RwChar** argv;
static STICKYKEYS SavedStickyKeys;
static RwV2d pos;

bool Application::Init(HINSTANCE instance, CMDSTR cmdLine)
{
	s_Instance = this;

	SystemParametersInfo(SPI_SETFOREGROUNDLOCKTIMEOUT, 0, nullptr, SPIF_SENDCHANGE);

	if (strstr(cmdLine, "-console"))
	{
		AllocConsole();
		freopen("CONIN$", "r", stdin);
		freopen("CONOUT$", "w", stdout);
		freopen("CONOUT$", "w", stderr);
	}

	RwInt32 i;

	/* 
	 * Initialize the platform independent data.
	 * This will in turn initialize the platform specific data...
	 */
	if (RsEventHandler(rsINITIALIZE, nullptr) == rsEVENTERROR)
	{
		return false;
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

		return false;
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

	return true;
}

static const char* GetStateName(RwUInt32 state)
{
	switch (state)
	{
		case GS_START_UP:
			return "GS_START_UP";
		case GS_INIT_LOGO_MPEG:
			return "GS_INIT_LOGO_MPEG";
		case GS_LOGO_MPEG:
			return "GS_LOGO_MPEG";
		case GS_INIT_INTRO_MPEG:
			return "GS_INIT_INTRO_MPEG";
		case GS_INTRO_MPEG:
			return "GS_INTRO_MPEG";
		case GS_INIT_ONCE:
			return "GS_INIT_ONCE";
		case GS_INIT_FRONTEND:
			return "GS_INIT_FRONTEND";
		case GS_FRONTEND:
			return "GS_FRONTEND";
		case GS_INIT_PLAYING_GAME:
			return "GS_INIT_PLAYING_GAME";
		case GS_PLAYING_GAME:
			return "GS_PLAYING_GAME";
		default:
			return "?";
	}
}

static void SetState(RwUInt32 state)
{
	gGameState = state;
	TRACE("gGameState = %s", GetStateName(state));
}

void Application::Run()
{
	while (true)
	{
		RunSession();

		if (!FrontEndMenuManager.m_bWantToRestart)
			break; // normal quit

		Restart();
	}
}

void Application::Shutdown()
{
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
}

void Application::RunSession()
{
	BeginSession();

	while (!RsGlobal.quit && !FrontEndMenuManager.m_bWantToRestart && !glfwWindowShouldClose(PSGLOBAL(window)))
	{
		glfwPollEvents();

		if (gbModelViewer)
			TheModelViewer(); // This is TheModelViewerCore in LCS
		else if (ForegroundApp)
			UpdateState();
		else
			TryReactivate();
	}

	// About to shut down - block resize events again
	RwInitialised = FALSE;

	FrontEndMenuManager.UnloadTextures();
}

void Application::BeginSession()
{
	RwInitialised = TRUE;

	// Set the initial mouse position
	pos.x = RsGlobal.maximumWidth * 0.5f;
	pos.y = RsGlobal.maximumHeight * 0.5f;
	RsMouseSetPos(&pos);

	if (gbModelViewer)
	{
		// This is TheModelViewer in LCS
		LoadingScreen("Loading the ModelViewer", nullptr, GetRandomSplashScreen());
		CAnimViewer::Initialise();
		CTimer::Update();
		FrontEndMenuManager.m_bGameNotLoaded = false;
	}
}

// The window lost focus earlier: wait until we can render again, then resume
void Application::TryReactivate()
{
	if (RwCameraBeginUpdate(Scene.camera))
	{
		RwCameraEndUpdate(Scene.camera);
		ForegroundApp = TRUE;
		RsEventHandler(rsACTIVATE, (void*)TRUE);
	}
}

void Application::Restart()
{
	CPad::ResetCheats();
	CPad::StopPadsShaking();

	DMAudio.ChangeMusicMode(MUSICMODE_DISABLE);

	CTimer::Stop();

	if (FrontEndMenuManager.m_bWantToLoad)
		ReloadSavedGame();
	else
		RestartGame();

	FrontEndMenuManager.m_bFirstTime = false;
	FrontEndMenuManager.m_bWantToRestart = false;
}

// "Load Game" from the pause menu: reload the world with the chosen save
void Application::ReloadSavedGame()
{
	CGame::ShutDownForRestart();
	CGame::InitialiseWhenRestarting();
	DMAudio.ChangeMusicMode(MUSICMODE_GAME);
	LoadSplash(GetLevelSplashScreen(CGame::currLevel));
	FrontEndMenuManager.m_bWantToLoad = false;
}

// "New Game" (or quitting the model viewer): shut the game down and start again
void Application::RestartGame()
{
	if (gbModelViewer)
		CAnimViewer::Shutdown();
	else if (gGameState == GS_PLAYING_GAME)
		CGame::ShutDown();

	CTimer::Stop();

	if (FrontEndMenuManager.m_bFirstTime == true)
		SetState(GS_INIT_FRONTEND);
	else
		SetState(GS_INIT_PLAYING_GAME);
}

void Application::UpdateState()
{
	switch (gGameState)
	{
		case GS_START_UP:
			SetState(GS_INIT_ONCE);
			break;
		case GS_INIT_LOGO_MPEG:
			SetState(GS_LOGO_MPEG);
			break;
		case GS_LOGO_MPEG:
			++gGameState;
			break;
		case GS_INIT_INTRO_MPEG:
			SetState(GS_INTRO_MPEG);
			break;
		case GS_INTRO_MPEG:
			++gGameState;
			break;
		case GS_INIT_ONCE:
			InitOnce();
			break;
		case GS_INIT_FRONTEND:
			InitFrontend();
			break;
		case GS_FRONTEND:
			UpdateFrontend();
			break;
		case GS_INIT_PLAYING_GAME:
			InitPlaying();
			break;
		case GS_PLAYING_GAME:
			UpdatePlaying();
			break;
	}
}

// Load everything that stays loaded for the whole run (text, fonts, audio, ...)
void Application::InitOnce()
{
	LoadingScreen(nullptr, nullptr, "loadsc0");
	if (!CGame::InitialiseOnceAfterRW())
		RsGlobal.quit = TRUE;

	SetState(GS_INIT_FRONTEND);
}

// Prepare the main menu shown at startup
void Application::InitFrontend()
{
	LoadingScreen(nullptr, nullptr, "loadsc0");

	FrontEndMenuManager.m_bGameNotLoaded = true;
	FrontEndMenuManager.m_bStartUpFrontEndRequested = true;

	if (defaultFullscreenRes)
	{
		defaultFullscreenRes = FALSE;
		FrontEndMenuManager.m_nPrefsVideoMode = GcurSelVM;
		FrontEndMenuManager.m_nDisplayVideoMode = GcurSelVM;
	}

	SetState(GS_FRONTEND);
}

// Main menu without a loaded game: wait for "New Game" or "Load Game"
void Application::UpdateFrontend()
{
	if (!WindowIconified)
		RsEventHandler(rsFRONTENDIDLE, nullptr);

	if (!FrontEndMenuManager.m_bMenuActive || FrontEndMenuManager.m_bWantToLoad)
		SetState(GS_INIT_PLAYING_GAME);

	if (FrontEndMenuManager.m_bWantToLoad)
	{
		InitialiseGame();
		FrontEndMenuManager.m_bGameNotLoaded = false;
		SetState(GS_PLAYING_GAME);
	}
}

// Load the world (new game, or the save chosen in the main menu)
void Application::InitPlaying()
{
	InitialiseGame();

	FrontEndMenuManager.m_bGameNotLoaded = false;
	SetState(GS_PLAYING_GAME);
}

// One frame of the game, respecting the frame limiter
void Application::UpdatePlaying()
{
	float ms = (float)CTimer::GetCurrentTimeInCycles() / (float)CTimer::GetCyclesPerMillisecond();
	if (RwInitialised)
	{
		if (!FrontEndMenuManager.m_PrefsFrameLimiter || (1000.0f / (float)RsGlobal.maxFPS) < ms)
			RsEventHandler(rsIDLE, (void*)TRUE);
	}
}
