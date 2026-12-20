#include "common.h"
#include "rwcore.h"
#include "skeleton.h"
#include "platform.h"
#include "crossplatform.h"

#include "FileMgr.h"
#include "Pad.h"
#include "ControllerConfig.h"
#include "Frontend.h"

#include "Window.h"
#include "Input.h"

void Input::Init()
{
	GLFWwindow* window = Window::GetNative();
	glfwSetKeyCallback(window, OnKey);
	glfwSetScrollCallback(window, OnScroll);
	glfwSetCursorPosCallback(window, OnCursorMove);
	glfwSetCursorEnterCallback(window, OnCursorEnter);
	glfwSetWindowFocusCallback(window, OnFocus);
	glfwSetJoystickCallback(OnJoystickChange);

	InitJoysticks();
	CaptureMouse(false);
}

void Input::ReleaseAllKeys()
{
	CPad::GetPad(0)->Clear(true);
	CPad::GetPad(1)->Clear(true);
}

// ---- Keyboard ----

// GLFW key -> RenderWare key code
void Input::InitKeymap()
{
	int i;
	for (i = 0; i < GLFW_KEY_LAST + 1; i++)
		s_Keymap[i] = rsNULL;

	s_Keymap[GLFW_KEY_SPACE] = ' ';
	s_Keymap[GLFW_KEY_APOSTROPHE] = '\'';
	s_Keymap[GLFW_KEY_COMMA] = ',';
	s_Keymap[GLFW_KEY_MINUS] = '-';
	s_Keymap[GLFW_KEY_PERIOD] = '.';
	s_Keymap[GLFW_KEY_SLASH] = '/';
	s_Keymap[GLFW_KEY_0] = '0';
	s_Keymap[GLFW_KEY_1] = '1';
	s_Keymap[GLFW_KEY_2] = '2';
	s_Keymap[GLFW_KEY_3] = '3';
	s_Keymap[GLFW_KEY_4] = '4';
	s_Keymap[GLFW_KEY_5] = '5';
	s_Keymap[GLFW_KEY_6] = '6';
	s_Keymap[GLFW_KEY_7] = '7';
	s_Keymap[GLFW_KEY_8] = '8';
	s_Keymap[GLFW_KEY_9] = '9';
	s_Keymap[GLFW_KEY_SEMICOLON] = ';';
	s_Keymap[GLFW_KEY_EQUAL] = '=';
	s_Keymap[GLFW_KEY_A] = 'A';
	s_Keymap[GLFW_KEY_B] = 'B';
	s_Keymap[GLFW_KEY_C] = 'C';
	s_Keymap[GLFW_KEY_D] = 'D';
	s_Keymap[GLFW_KEY_E] = 'E';
	s_Keymap[GLFW_KEY_F] = 'F';
	s_Keymap[GLFW_KEY_G] = 'G';
	s_Keymap[GLFW_KEY_H] = 'H';
	s_Keymap[GLFW_KEY_I] = 'I';
	s_Keymap[GLFW_KEY_J] = 'J';
	s_Keymap[GLFW_KEY_K] = 'K';
	s_Keymap[GLFW_KEY_L] = 'L';
	s_Keymap[GLFW_KEY_M] = 'M';
	s_Keymap[GLFW_KEY_N] = 'N';
	s_Keymap[GLFW_KEY_O] = 'O';
	s_Keymap[GLFW_KEY_P] = 'P';
	s_Keymap[GLFW_KEY_Q] = 'Q';
	s_Keymap[GLFW_KEY_R] = 'R';
	s_Keymap[GLFW_KEY_S] = 'S';
	s_Keymap[GLFW_KEY_T] = 'T';
	s_Keymap[GLFW_KEY_U] = 'U';
	s_Keymap[GLFW_KEY_V] = 'V';
	s_Keymap[GLFW_KEY_W] = 'W';
	s_Keymap[GLFW_KEY_X] = 'X';
	s_Keymap[GLFW_KEY_Y] = 'Y';
	s_Keymap[GLFW_KEY_Z] = 'Z';
	s_Keymap[GLFW_KEY_LEFT_BRACKET] = '[';
	s_Keymap[GLFW_KEY_BACKSLASH] = '\\';
	s_Keymap[GLFW_KEY_RIGHT_BRACKET] = ']';
	s_Keymap[GLFW_KEY_GRAVE_ACCENT] = '`';
	s_Keymap[GLFW_KEY_ESCAPE] = rsESC;
	s_Keymap[GLFW_KEY_ENTER] = rsENTER;
	s_Keymap[GLFW_KEY_TAB] = rsTAB;
	s_Keymap[GLFW_KEY_BACKSPACE] = rsBACKSP;
	s_Keymap[GLFW_KEY_INSERT] = rsINS;
	s_Keymap[GLFW_KEY_DELETE] = rsDEL;
	s_Keymap[GLFW_KEY_RIGHT] = rsRIGHT;
	s_Keymap[GLFW_KEY_LEFT] = rsLEFT;
	s_Keymap[GLFW_KEY_DOWN] = rsDOWN;
	s_Keymap[GLFW_KEY_UP] = rsUP;
	s_Keymap[GLFW_KEY_PAGE_UP] = rsPGUP;
	s_Keymap[GLFW_KEY_PAGE_DOWN] = rsPGDN;
	s_Keymap[GLFW_KEY_HOME] = rsHOME;
	s_Keymap[GLFW_KEY_END] = rsEND;
	s_Keymap[GLFW_KEY_CAPS_LOCK] = rsCAPSLK;
	s_Keymap[GLFW_KEY_SCROLL_LOCK] = rsSCROLL;
	s_Keymap[GLFW_KEY_NUM_LOCK] = rsNUMLOCK;
	s_Keymap[GLFW_KEY_PRINT_SCREEN] = rsNULL;
	s_Keymap[GLFW_KEY_PAUSE] = rsPAUSE;

	s_Keymap[GLFW_KEY_F1] = rsF1;
	s_Keymap[GLFW_KEY_F2] = rsF2;
	s_Keymap[GLFW_KEY_F3] = rsF3;
	s_Keymap[GLFW_KEY_F4] = rsF4;
	s_Keymap[GLFW_KEY_F5] = rsF5;
	s_Keymap[GLFW_KEY_F6] = rsF6;
	s_Keymap[GLFW_KEY_F7] = rsF7;
	s_Keymap[GLFW_KEY_F8] = rsF8;
	s_Keymap[GLFW_KEY_F9] = rsF9;
	s_Keymap[GLFW_KEY_F10] = rsF10;
	s_Keymap[GLFW_KEY_F11] = rsF11;
	s_Keymap[GLFW_KEY_F12] = rsF12;
	s_Keymap[GLFW_KEY_F13] = rsNULL;
	s_Keymap[GLFW_KEY_F14] = rsNULL;
	s_Keymap[GLFW_KEY_F15] = rsNULL;
	s_Keymap[GLFW_KEY_F16] = rsNULL;
	s_Keymap[GLFW_KEY_F17] = rsNULL;
	s_Keymap[GLFW_KEY_F18] = rsNULL;
	s_Keymap[GLFW_KEY_F19] = rsNULL;
	s_Keymap[GLFW_KEY_F20] = rsNULL;
	s_Keymap[GLFW_KEY_F21] = rsNULL;
	s_Keymap[GLFW_KEY_F22] = rsNULL;
	s_Keymap[GLFW_KEY_F23] = rsNULL;
	s_Keymap[GLFW_KEY_F24] = rsNULL;
	s_Keymap[GLFW_KEY_F25] = rsNULL;
	s_Keymap[GLFW_KEY_KP_0] = rsPADINS;
	s_Keymap[GLFW_KEY_KP_1] = rsPADEND;
	s_Keymap[GLFW_KEY_KP_2] = rsPADDOWN;
	s_Keymap[GLFW_KEY_KP_3] = rsPADPGDN;
	s_Keymap[GLFW_KEY_KP_4] = rsPADLEFT;
	s_Keymap[GLFW_KEY_KP_5] = rsPAD5;
	s_Keymap[GLFW_KEY_KP_6] = rsPADRIGHT;
	s_Keymap[GLFW_KEY_KP_7] = rsPADHOME;
	s_Keymap[GLFW_KEY_KP_8] = rsPADUP;
	s_Keymap[GLFW_KEY_KP_9] = rsPADPGUP;
	s_Keymap[GLFW_KEY_KP_DECIMAL] = rsPADDEL;
	s_Keymap[GLFW_KEY_KP_DIVIDE] = rsDIVIDE;
	s_Keymap[GLFW_KEY_KP_MULTIPLY] = rsTIMES;
	s_Keymap[GLFW_KEY_KP_SUBTRACT] = rsMINUS;
	s_Keymap[GLFW_KEY_KP_ADD] = rsPLUS;
	s_Keymap[GLFW_KEY_KP_ENTER] = rsPADENTER;
	s_Keymap[GLFW_KEY_KP_EQUAL] = rsNULL;
	s_Keymap[GLFW_KEY_LEFT_SHIFT] = rsLSHIFT;
	s_Keymap[GLFW_KEY_LEFT_CONTROL] = rsLCTRL;
	s_Keymap[GLFW_KEY_LEFT_ALT] = rsLALT;
	s_Keymap[GLFW_KEY_LEFT_SUPER] = rsLWIN;
	s_Keymap[GLFW_KEY_RIGHT_SHIFT] = rsRSHIFT;
	s_Keymap[GLFW_KEY_RIGHT_CONTROL] = rsRCTRL;
	s_Keymap[GLFW_KEY_RIGHT_ALT] = rsRALT;
	s_Keymap[GLFW_KEY_RIGHT_SUPER] = rsRWIN;
	s_Keymap[GLFW_KEY_MENU] = rsNULL;
}

void Input::OnKey(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	if (key >= 0 && key <= GLFW_KEY_LAST && action != GLFW_REPEAT)
	{
		RsKeyCodes ks = (RsKeyCodes)s_Keymap[key];

		if (key == GLFW_KEY_LEFT_SHIFT)
			s_LeftShiftDown = action != GLFW_RELEASE;

		if (key == GLFW_KEY_RIGHT_SHIFT)
			s_RightShiftDown = action != GLFW_RELEASE;

		if (action == GLFW_RELEASE)
			RsKeyboardEventHandler(rsKEYUP, &ks);
		else if (action == GLFW_PRESS)
			RsKeyboardEventHandler(rsKEYDOWN, &ks);
	}
}

void Input::TranslateShiftKeyUpDown(RsKeyCodes* rs)
{
	RsKeyboardEventHandler(s_LeftShiftDown ? rsKEYDOWN : rsKEYUP, &(*rs = rsLSHIFT));
	RsKeyboardEventHandler(s_RightShiftDown ? rsKEYDOWN : rsKEYUP, &(*rs = rsRSHIFT));
}

// ---- Mouse ----

void Input::CaptureMouse(bool exclusive)
{
	// Disabled = keep cursor centered and hide
	s_CursorMode = exclusive ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_HIDDEN;
	glfwSetInputMode(Window::GetNative(), GLFW_CURSOR, s_CursorMode);
	if (exclusive && glfwGetWindowAttrib(Window::GetNative(), GLFW_FOCUSED))
		s_CursorInWindow = true;
}

void Input::ReleaseMouse()
{
	s_CursorMode = GLFW_CURSOR_NORMAL;
	glfwSetInputMode(Window::GetNative(), GLFW_CURSOR, s_CursorMode);
}

// Not "needs exclusive" on GLFW, but more like "needs to change mode"
bool Input::MouseModeNeedsChange()
{
	// That was the cause of infamous mouse bug on Win.

	RwVideoMode vm;
	RwEngineGetVideoModeInfo(&vm, Window::GetVideoMode());

	// If windowed, free the cursor on menu(where this func. is called and DISABLED-HIDDEN transition is done accordingly)
	// If it's fullscreen, be sure that it didn't stuck on HIDDEN.
	return !(vm.flags & rwVIDEOMODEEXCLUSIVE) || s_CursorMode == GLFW_CURSOR_HIDDEN;
}

void Input::SetMousePos(RwV2d* pos)
{
	int winw, winh;
	glfwGetWindowSize(Window::GetNative(), &winw, &winh);
	glfwSetCursorPos(Window::GetNative(), pos->x * (double)winw / RsGlobal.maximumWidth, pos->y * (double)winh / RsGlobal.maximumHeight);
	FrontEndMenuManager.m_nMouseTempPosX = pos->x;
	FrontEndMenuManager.m_nMouseTempPosY = pos->y;
	FrontEndMenuManager.m_nMousePosX = pos->x;
	FrontEndMenuManager.m_nMousePosY = pos->y;
	FrontEndMenuManager.m_nMouseOldPosX = pos->x;
	FrontEndMenuManager.m_nMouseOldPosY = pos->y;
	if (glfwGetWindowAttrib(Window::GetNative(), GLFW_FOCUSED))
		s_CursorInWindow = true;

	s_LastMousePos.x = (RwInt32)pos->x;

	s_LastMousePos.y = (RwInt32)pos->y;
}

void Input::SetLastMousePos(double x, double y)
{
	s_LastMousePos.x = x;
	s_LastMousePos.y = y;
}

double Input::ConsumeMouseWheel()
{
	double wheel = s_MouseWheel;
	s_MouseWheel = 0.0;
	return wheel;
}

void Input::OnScroll(GLFWwindow* window, double xoffset, double yoffset)
{
	s_MouseWheel = yoffset;
}

// TODO this only works in frontend(and luckily only frontend use this). Fun fact: if I get pos manually in game, glfw reports that it's > 32000
void Input::OnCursorMove(GLFWwindow* window, double xpos, double ypos)
{
	if (!FrontEndMenuManager.m_bMenuActive)
		return;

	int winw, winh;
	glfwGetWindowSize(Window::GetNative(), &winw, &winh);
	FrontEndMenuManager.m_nMouseTempPosX = xpos * ((double)RsGlobal.maximumWidth / winw);
	FrontEndMenuManager.m_nMouseTempPosY = ypos * ((double)RsGlobal.maximumHeight / winh);
}

void Input::OnCursorEnter(GLFWwindow* window, int entered)
{
	s_CursorInWindow = !!entered;
}

void Input::OnFocus(GLFWwindow* window, int focused)
{
	if (!focused)
		s_CursorInWindow = false;
	else if (s_CursorMode == GLFW_CURSOR_DISABLED || glfwGetWindowAttrib(window, GLFW_HOVERED))
		s_CursorInWindow = true;
}

// ---- Joysticks ----

// Only gamepads with a known mapping, or the joystick chosen in the menu, are used
bool Input::IsJoystickBlacklisted(int jid)
{
	if (glfwJoystickIsGamepad(jid))
		return false;

	const char* joyname = glfwGetJoystickName(jid);

	if (s_JoystickName[0] != '\0' && strncmp(joyname, s_JoystickName, strlen(s_JoystickName)) == 0)
		return false;

	return true;
}

void Input::InitJoysticks()
{
	s_JoystickId[0] = -1;
	s_JoystickId[1] = -1;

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
		if (glfwJoystickPresent(i) && !IsJoystickBlacklisted(i))
		{
			if (s_JoystickId[0] == -1)
				s_JoystickId[0] = i;
			else if (s_JoystickId[1] == -1)
				s_JoystickId[1] = i;
			else
				break;
		}
	}

	if (s_JoystickId[0] != -1)
	{
		int count;
		glfwGetJoystickButtons(s_JoystickId[0], &count);
		strcpy(s_JoystickName, glfwGetJoystickName(s_JoystickId[0]));
		ControlsManager.InitDefaultControlConfigJoyPad(count);
	}
}

void Input::OnJoystickChange(int jid, int event)
{
	if (event == GLFW_CONNECTED && !IsJoystickBlacklisted(jid))
	{
		if (s_JoystickId[0] == -1)
		{
			s_JoystickId[0] = jid;
			strcpy(s_JoystickName, glfwGetJoystickName(jid));
			// This is behind LOAD_INI_SETTINGS, because otherwise the Init call below will destroy/overwrite your bindings.
			int count;
			glfwGetJoystickButtons(s_JoystickId[0], &count);
			ControlsManager.InitDefaultControlConfigJoyPad(count);
		}
		else if (s_JoystickId[1] == -1)
			s_JoystickId[1] = jid;
	}
	else if (event == GLFW_DISCONNECTED)
	{
		if (s_JoystickId[0] == jid)
		{
			s_JoystickId[0] = -1;
		}
		else if (s_JoystickId[1] == jid)
			s_JoystickId[1] = -1;
	}
}

void Input::CapturePad(RwInt32 padID)
{
	int8_t glfwPad = -1;

	if (padID == 0)
		glfwPad = s_JoystickId[0];
	else if (padID == 1)
		glfwPad = s_JoystickId[1];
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
	RwV2d leftStickPos, rightStickPos;
	leftStickPos.x = ControlsManager.m_NewState.isGamepad ? gamepadState.axes[GLFW_GAMEPAD_AXIS_LEFT_X] : numAxes >= 1 ? axes[0] : 0.0f;
	leftStickPos.y = ControlsManager.m_NewState.isGamepad ? gamepadState.axes[GLFW_GAMEPAD_AXIS_LEFT_Y] : numAxes >= 2 ? axes[1] : 0.0f;

	rightStickPos.x = ControlsManager.m_NewState.isGamepad ? gamepadState.axes[GLFW_GAMEPAD_AXIS_RIGHT_X] : numAxes >= 3 ? axes[2] : 0.0f;
	rightStickPos.y = ControlsManager.m_NewState.isGamepad ? gamepadState.axes[GLFW_GAMEPAD_AXIS_RIGHT_Y] : numAxes >= 4 ? axes[3] : 0.0f;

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
}
