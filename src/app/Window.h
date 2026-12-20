#pragma once

struct GLFWwindow;

// The game window: video mode selection, focus / minimize state and presenting frames.
//
// RenderWare (librw) creates the actual GLFW window inside rsRWINITIALIZE and destroys it
// in rsRWTERMINATE, so changing the video mode recreates the window (see SetVideoMode).
// Everything is static because GLFW callbacks and the old C-style game code need it from anywhere.
class Window
{
public:
	// Starts RenderWare, which picks the video mode (SelectDevice) and creates the window
	static bool Open();
	// Called by RenderWare during startup: chooses subsystem and video mode from the saved settings
	static bool SelectDevice();
	// Called every time RenderWare (re)created the window: icon, callbacks, input, window size
	static void OnCreated();

	// Video modes, as listed in the Display Setup menu
	static void SetVideoMode(RwInt32 videoMode);
	static RwInt32 GetVideoMode() { return s_VideoMode; }
	static RwInt32 GetNumVideoModes();
	static RwChar** GetVideoModeNames();
	static void FreeVideoModeNames();

	// Frame
	static void PollEvents();
	static bool ShouldClose();
	static bool BeginFrame(RwCamera* camera);
	static void Present(RwCamera* camera);

	static GLFWwindow* GetNative() { return s_Native; }
	static bool IsFullscreen() { return s_Fullscreen; }
	static bool IsIconified() { return s_Iconified; }

	// False after rendering failed (e.g. the window lost its context); Application::TryReactivate brings it back
	static bool IsForeground() { return s_Foreground; }
	static void SetForeground(bool foreground) { s_Foreground = foreground; }

	// Fit the RenderWare camera to a new window size
	static void ResizeCamera(RwInt32 width, RwInt32 height);
	static void CenterCursorOnDesktop();

private:
	static void SetIcon();
	static void InstallCallbacks();
	// In windowed mode, resize the window to the selected resolution
	static void ApplyWindowedSize();
	static bool Reopen(RwInt32 subSystem, RwInt32 videoMode);

	static void OnResize(GLFWwindow* window, int width, int height);
	static void OnIconify(GLFWwindow* window, int iconified);

private:
	inline static GLFWwindow* s_Native = nullptr; // written by librw when it creates the window
	inline static rw::EngineOpenParams s_OpenParams;

	inline static bool s_Foreground = true;
	inline static bool s_Iconified = false;
	inline static bool s_Fullscreen = false;

	inline static RwInt32 s_SubSystem = 0;
	inline static RwInt32 s_VideoMode = 0;
	inline static RwInt32 s_BestWindowedMode = -1;
	inline static bool s_Reopening = false; // SelectDevice keeps s_SubSystem / s_VideoMode instead of reading the settings
	inline static RwChar** s_VideoModeNames = nullptr;

	inline static RwInt32 s_DesktopWidth = 0;
	inline static RwInt32 s_DesktopHeight = 0;
};
