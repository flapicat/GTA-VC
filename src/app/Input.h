#pragma once

// Keyboard, mouse and joystick input from GLFW.
//
// Keys and joystick buttons are passed to the handlers in skel/events.cpp (HandleKeyDown / HandlePadButtonDown, ...),
// CPad reads the mouse state from here every frame and calls CapturePad for the joystick.
// Everything is static because GLFW callbacks and the old C-style game code need it from anywhere.
class Input
{
public:
	// Called every time the window was (re)created: install callbacks, find joysticks, hide the cursor
	static void Init();
	static void ReleaseAllKeys();
	static void InitKeymap();

	// Mouse cursor: exclusive = hidden and locked to the window (in game), otherwise hidden but free (menu)
	static void CaptureMouse(bool exclusive);
	// Back to the normal visible cursor
	static void ReleaseMouse();
	// True when CaptureMouse has to be called again after opening / closing the menu
	static bool MouseModeNeedsChange();
	static void SetMousePos(RwV2d* pos);

	static bool IsCursorInWindow() { return s_CursorInWindow; }
	static const RwV2d& GetLastMousePos() { return s_LastMousePos; }
	static void SetLastMousePos(double x, double y);
	// Scroll since the last call
	static double ConsumeMouseWheel();

	// GLFW joystick id used for pad 0 / pad 1, -1 = none
	static RwInt8 GetJoystickId(int pad) { return s_JoystickId[pad]; }
	static void SetJoystickId(int pad, RwInt8 id) { s_JoystickId[pad] = id; }
	// Name of the joystick chosen in the menu, saved in reVC.ini
	static char* GetJoystickName() { return s_JoystickName; }
	static void CapturePad(RwInt32 padID);

	// Re-sends the current shift key states (R* calls that in ControllerConfig)
	static void SendShiftKeys();

private:
	static void SendKey(RsKeyCodes key, bool down);
	static void InitJoysticks();
	static bool IsJoystickBlacklisted(int jid);

	static void OnKey(GLFWwindow* window, int key, int scancode, int action, int mods);
	static void OnScroll(GLFWwindow* window, double xoffset, double yoffset);
	static void OnCursorMove(GLFWwindow* window, double xpos, double ypos);
	static void OnCursorEnter(GLFWwindow* window, int entered);
	static void OnFocus(GLFWwindow* window, int focused);
	static void OnJoystickChange(int jid, int event);

private:
	inline static int s_CursorMode = GLFW_CURSOR_HIDDEN;
	inline static bool s_CursorInWindow = false;
	inline static RwV2d s_LastMousePos = { 0.0f, 0.0f };
	inline static double s_MouseWheel = 0.0; // GLFW doesn't cache it

	inline static RwInt8 s_JoystickId[2] = { -1, -1 };
	inline static char s_JoystickName[128] = "";

	inline static int s_Keymap[GLFW_KEY_LAST + 1];
	inline static bool s_LeftShiftDown = false;
	inline static bool s_RightShiftDown = false;
};
