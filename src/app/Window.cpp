#include "common.h"
#include "rwcore.h"
#include "skeleton.h"
#include "platform.h"
#include "crossplatform.h"

#include "main.h"
#include "Frontend.h"
#include "resource.h"

#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>

#include "glfw.h"
#include "Window.h"
#include "Input.h"

bool Window::Open()
{
	s_OpenParams.width = RsGlobal.maximumWidth;
	s_OpenParams.height = RsGlobal.maximumHeight;
	s_OpenParams.windowtitle = RsGlobal.appName;
	s_OpenParams.window = &s_Native;

	return RsEventHandler(rsRWINITIALIZE, &s_OpenParams) != rsEVENTERROR;
}

bool Window::SelectDevice()
{
	RwVideoMode vm;

	const GLFWvidmode* desktopMode = glfwGetVideoMode(glfwGetPrimaryMonitor());
	if (desktopMode)
	{
		s_DesktopWidth = desktopMode->width;
		s_DesktopHeight = desktopMode->height;
	}

	if (!s_Reopening)
	{
		RwInt32 numSubSystems = RwEngineGetNumSubSystems();
		if (!numSubSystems)
			return false;

		// Get the default selection
		s_SubSystem = RwEngineGetCurrentSubSystem();
		if (FrontEndMenuManager.m_nPrefsSubsystem < numSubSystems)
			s_SubSystem = FrontEndMenuManager.m_nPrefsSubsystem;
	}

	// Set the driver to use the correct sub system
	if (!RwEngineSetSubSystem(s_SubSystem))
		return false;

	FrontEndMenuManager.m_nPrefsSubsystem = s_SubSystem;

	if (!s_Reopening)
	{
		if (FrontEndMenuManager.m_nPrefsWidth == 0 || FrontEndMenuManager.m_nPrefsHeight == 0 || FrontEndMenuManager.m_nPrefsDepth == 0)
		{
			const GLFWvidmode* mode = glfwGetVideoMode(glfwGetPrimaryMonitor());
			FrontEndMenuManager.m_nPrefsWidth = mode->width;
			FrontEndMenuManager.m_nPrefsHeight = mode->height;
			FrontEndMenuManager.m_nPrefsDepth = 32;
		}

		// Find the videomode that best fits what we got from the settings file
		s_BestWindowedMode = -1;
		RwInt32 bestFsMode = -1;
		RwInt32 firstFsMode = -1;
		RwInt32 bestWidth = -1;
		RwInt32 bestHeight = -1;
		RwInt32 bestDepth = -1;
		for (s_VideoMode = 0; s_VideoMode < RwEngineGetNumVideoModes(); s_VideoMode++)
		{
			RwEngineGetVideoModeInfo(&vm, s_VideoMode);

			if (!(vm.flags & rwVIDEOMODEEXCLUSIVE))
			{
				s_BestWindowedMode = s_VideoMode;
			}
			else
			{
				if (firstFsMode < 0)
					firstFsMode = s_VideoMode;
				// try the largest one that isn't larger than what we wanted
				if (vm.width >= bestWidth && vm.width <= FrontEndMenuManager.m_nPrefsWidth && vm.height >= bestHeight &&
				    vm.height <= FrontEndMenuManager.m_nPrefsHeight && vm.depth >= bestDepth && vm.depth <= FrontEndMenuManager.m_nPrefsDepth)
				{
					bestWidth = vm.width;
					bestHeight = vm.height;
					bestDepth = vm.depth;
					bestFsMode = s_VideoMode;
				}
			}
		}

		RwInt32 selectedFsMode = bestFsMode >= 0 ? bestFsMode : firstFsMode;
		s_VideoMode = selectedFsMode;
		if (s_VideoMode < 0 && FrontEndMenuManager.m_nPrefsWindowed)
			s_VideoMode = s_BestWindowedMode;
		if (s_VideoMode < 0)
		{
			printf("WARNING: Cannot find desired video mode, selecting device cancelled\n");
			return false;
		}

		if (selectedFsMode >= 0)
		{
			FrontEndMenuManager.m_nDisplayVideoMode = selectedFsMode;
			FrontEndMenuManager.m_nPrefsVideoMode = FrontEndMenuManager.m_nDisplayVideoMode;
		}

		FrontEndMenuManager.m_nSelectedScreenMode = FrontEndMenuManager.m_nPrefsWindowed;
	}

	if (FrontEndMenuManager.m_nPrefsWindowed && s_BestWindowedMode < 0)
	{
		printf("WARNING: Cannot find windowed video mode, selecting device cancelled\n");
		return false;
	}

	RwEngineGetVideoModeInfo(&vm, s_VideoMode);

	if ((!FrontEndMenuManager.m_nPrefsWindowed || (vm.flags & rwVIDEOMODEEXCLUSIVE)) && vm.width > 0 && vm.height > 0 && vm.depth > 0)
	{
		FrontEndMenuManager.m_nPrefsWidth = vm.width;
		FrontEndMenuManager.m_nPrefsHeight = vm.height;
		FrontEndMenuManager.m_nPrefsDepth = vm.depth;
	}
	if (FrontEndMenuManager.m_nPrefsWindowed)
		s_VideoMode = s_BestWindowedMode;

	if (!s_Reopening)
		FrontEndMenuManager.m_nCurrOption = 0;

	// Set up the video mode and set the apps window dimensions to match
	if (!RwEngineSetVideoMode(s_VideoMode))
		return false;

	RsGlobal.maximumWidth = FrontEndMenuManager.m_nPrefsWidth;
	RsGlobal.maximumHeight = FrontEndMenuManager.m_nPrefsHeight;
	RsGlobal.width = FrontEndMenuManager.m_nPrefsWidth;
	RsGlobal.height = FrontEndMenuManager.m_nPrefsHeight;

	s_Fullscreen = !FrontEndMenuManager.m_nPrefsWindowed;

	RwD3D8EngineSetMultiSamplingLevels(1 << FrontEndMenuManager.m_nPrefsMSAALevel);
	return true;
}

// Called every time RenderWare (re)created the window
// (changing the video mode creates a new window, so the icon has to be set again too)
void Window::OnCreated()
{
	SetIcon();
	InstallCallbacks();
	Input::Init();
	ApplyWindowedSize();
	Input::ReleaseAllKeys(); // make sure all keys are released
}

void Window::InstallCallbacks()
{
	glfwSetFramebufferSizeCallback(s_Native, OnResize);
	glfwSetWindowIconifyCallback(s_Native, OnIconify);
}

void Window::ApplyWindowedSize()
{
	RwVideoMode vm;
	RwEngineGetVideoModeInfo(&vm, s_VideoMode);

	if (!(vm.flags & rwVIDEOMODEEXCLUSIVE))
		glfwSetWindowSize(s_Native, RsGlobal.maximumWidth, RsGlobal.maximumHeight);
}

void Window::SetIcon()
{
	HWND wnd = glfwGetWin32Window(s_Native);
	HICON icon = LoadIcon(GetModuleHandle(nullptr), MAKEINTRESOURCE(IDI_MAIN_ICON));

	SendMessage(wnd, WM_SETICON, ICON_BIG, (LPARAM)icon);
	SendMessage(wnd, WM_SETICON, ICON_SMALL, (LPARAM)icon);
}

// Changing the video mode shuts RenderWare down and starts it again, which recreates the window
void Window::SetVideoMode(RwInt32 videoMode)
{
	RwTexDictionarySetCurrent(nullptr);

	FrontEndMenuManager.UnloadTextures();

	if (!Reopen(RwEngineGetCurrentSubSystem(), videoMode))
	{
		RsGlobal.quit = TRUE;

		printf("ERROR: Failed to select new screen resolution\n");
	}
	else
		FrontEndMenuManager.LoadAllTextures();
}

bool Window::Reopen(RwInt32 subSystem, RwInt32 videoMode)
{
	RwInitialised = FALSE;

	Input::ReleaseMouse();
	CenterCursorOnDesktop();
	RsEventHandler(rsRWTERMINATE, nullptr);

	s_SubSystem = subSystem;
	s_VideoMode = videoMode;

	s_Reopening = true;

	if (RsEventHandler(rsRWINITIALIZE, &s_OpenParams) == rsEVENTERROR)
		return false;

	RwInitialised = TRUE;
	s_Reopening = false;

	RwRect r;

	r.x = 0;
	r.y = 0;
	r.w = RsGlobal.maximumWidth;
	r.h = RsGlobal.maximumHeight;

	RsEventHandler(rsCAMERASIZE, &r);

	OnCreated();

	return true;
}

RwInt32 Window::GetNumVideoModes()
{
	return RwEngineGetNumVideoModes();
}

// "640 X 480 X 32" style names for the fullscreen modes; windowed modes are nullptr
RwChar** Window::GetVideoModeNames()
{
	if (s_VideoModeNames != nullptr)
		return s_VideoModeNames;

	RwInt32 numModes = RwEngineGetNumVideoModes();

	s_VideoModeNames = (RwChar**)RwCalloc(numModes, sizeof(RwChar*));

	for (RwInt32 i = 0; i < numModes; i++)
	{
		RwVideoMode vm;

		RwEngineGetVideoModeInfo(&vm, i);

		if (vm.flags & rwVIDEOMODEEXCLUSIVE)
		{
			s_VideoModeNames[i] = (RwChar*)RwCalloc(100, sizeof(RwChar));
			rwsprintf(s_VideoModeNames[i], "%d X %d X %d", vm.width, vm.height, vm.depth);
		}
		else
			s_VideoModeNames[i] = nullptr;
	}

	return s_VideoModeNames;
}

void Window::FreeVideoModeNames()
{
	if (s_VideoModeNames == nullptr)
		return;

	RwInt32 numModes = GetNumVideoModes();

	for (RwInt32 i = 0; i < numModes; i++)
		RwFree(s_VideoModeNames[i]);

	RwFree(s_VideoModeNames);

	s_VideoModeNames = nullptr;
}

void Window::PollEvents()
{
	glfwPollEvents();
}

bool Window::ShouldClose()
{
	return glfwWindowShouldClose(s_Native);
}

bool Window::BeginFrame(RwCamera* camera)
{
	if (!RwCameraBeginUpdate(camera))
	{
		s_Foreground = false;
		RsEventHandler(rsACTIVATE, (void*)FALSE);
		return false;
	}

	return true;
}

void Window::Present(RwCamera* camera)
{
	if (FrontEndMenuManager.m_PrefsVsync || FrontEndMenuManager.m_bMenuActive)
		RwCameraShowRaster(camera, s_Native, rwRASTERFLIPWAITVSYNC);
	else
		RwCameraShowRaster(camera, s_Native, rwRASTERFLIPDONTWAIT);
}

void Window::CenterCursorOnDesktop()
{
	if (s_DesktopWidth > 0 && s_DesktopHeight > 0)
		glfwSetCursorPos(s_Native, s_DesktopWidth * 0.5, s_DesktopHeight * 0.5);
}

void Window::OnResize(GLFWwindow* window, int width, int height)
{
	// Redraw while resizing, so the window contents stay visible
	if (RwInitialised && gGameState == GameState::Playing)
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
}

void Window::OnIconify(GLFWwindow* window, int iconified)
{
	s_Iconified = !!iconified;
}
