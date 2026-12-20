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

void Application::Run()
{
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

void Application::UpdateState()
{}