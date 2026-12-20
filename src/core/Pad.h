#pragma once

enum
{
	PLAYERCONTROL_ENABLED = 0,
	PLAYERCONTROL_CAMERA = 1,
	PLAYERCONTROL_UNK2 = 2,
	PLAYERCONTROL_GARAGE = 4,
	PLAYERCONTROL_UNK8 = 8,
	PLAYERCONTROL_UNK10 = 16,
	PLAYERCONTROL_PLAYERINFO = 32,
	PLAYERCONTROL_PHONE = 64,
	PLAYERCONTROL_CUTSCENE = 128,
	PLAYERCONTROL_SHORTCUT_TAXI = 256,
};

class CControllerState
{
public:
	int16_t LeftStickX, LeftStickY;
	int16_t RightStickX, RightStickY;
	int16_t LeftShoulder1, LeftShoulder2;
	int16_t RightShoulder1, RightShoulder2;
	int16_t DPadUp, DPadDown, DPadLeft, DPadRight;
	int16_t Start, Select;
	int16_t Square, Triangle, Cross, Circle;
	int16_t LeftShock, RightShock;
	int16_t NetworkTalk;
	float GetLeftStickX() { return LeftStickX / 32767.0f; };
	float GetLeftStickY() { return LeftStickY / 32767.0f; };
	float GetRightStickX() { return RightStickX / 32767.0f; };
	float GetRightStickY() { return RightStickY / 32767.0f; };

	bool CheckForInput();
	void Clear();
	bool IsAnyButtonPressed()
	{
		return RightStickX || RightStickY || LeftStickX || LeftStickY || DPadUp || DPadDown || DPadLeft || DPadRight || Triangle || Cross || Circle || Square ||
		       Start || Select || LeftShoulder1 || LeftShoulder2 || RightShoulder1 || RightShoulder2 || LeftShock || RightShock;
	}
};
VALIDATE_SIZE(CControllerState, 0x2A);

class CMouseControllerState
{
public:
	//uint32_t btns;	// bit 0-2 button 1-3

	bool LMB;
	bool RMB;
	bool MMB;
	bool WHEELUP;
	bool WHEELDN;
	bool MXB1;
	bool MXB2;
	char _pad0;

	float x, y;

	CMouseControllerState();
	void Clear();
};

VALIDATE_SIZE(CMouseControllerState, 0x10);

class CMousePointerStateHelper
{
public:
	bool bInvertHorizontally;
	bool bInvertVertically;

	CMouseControllerState GetMouseSetUp();
};

VALIDATE_SIZE(CMousePointerStateHelper, 0x2);

extern CMousePointerStateHelper MousePointerStateHelper;

class CKeyboardState
{
public:
	int16_t F[12];
	int16_t VK_KEYS[256];
	int16_t ESC;
	int16_t INS;
	int16_t DEL;
	int16_t HOME;
	int16_t END;
	int16_t PGUP;
	int16_t PGDN;
	int16_t UP;
	int16_t DOWN;
	int16_t LEFT;
	int16_t RIGHT;
	int16_t SCROLLLOCK;
	int16_t PAUSE;
	int16_t NUMLOCK;
	int16_t DIV;
	int16_t MUL;
	int16_t SUB;
	int16_t ADD;
	int16_t ENTER;
	int16_t DECIMAL;
	int16_t NUM1;
	int16_t NUM2;
	int16_t NUM3;
	int16_t NUM4;
	int16_t NUM5;
	int16_t NUM6;
	int16_t NUM7;
	int16_t NUM8;
	int16_t NUM9;
	int16_t NUM0;
	int16_t BACKSP;
	int16_t TAB;
	int16_t CAPSLOCK;
	int16_t EXTENTER;
	int16_t LSHIFT;
	int16_t RSHIFT;
	int16_t SHIFT;
	int16_t LCTRL;
	int16_t RCTRL;
	int16_t LALT;
	int16_t RALT;
	int16_t LWIN;
	int16_t RWIN;
	int16_t APPS;

	void Clear();
};

VALIDATE_SIZE(CKeyboardState, 0x270);

enum
{
	// taken from miss2
	PAD1 = 0,
	PAD2,

	MAX_PADS
};

class CPad
{
public:
	enum
	{
		HORNHISTORY_SIZE = 5,
		DRUNK_STEERING_BUFFER_SIZE = 10,
	};
	CControllerState NewState;
	CControllerState OldState;
	int16_t SteeringLeftRightBuffer[DRUNK_STEERING_BUFFER_SIZE];
	int32_t DrunkDrivingBufferUsed;
	CControllerState PCTempKeyState;
	CControllerState PCTempJoyState;
	CControllerState PCTempMouseState;
	// straight out of my IDB
	int16_t Phase;
	int16_t Mode;
	int16_t ShakeDur;
	uint16_t DisablePlayerControls;
	uint8_t ShakeFreq;
	bool bHornHistory[HORNHISTORY_SIZE];
	uint8_t iCurrHornHistory;
	int8_t JustOutOfFrontend;
	int8_t bApplyBrakes;
	char CheatString[12];
	int32_t LastTimeTouched;
	int32_t AverageWeapon;
	int32_t AverageEntries;

	static bool IsAffectedByController;
	CPad() {}
	~CPad() {}

	static bool bDisplayNoControllerMessage;
	static bool bObsoleteControllerMessage;
	static bool bOldDisplayNoControllerMessage;
	static bool m_bMapPadOneToPadTwo;
	static bool m_bDebugCamPCOn;
	static bool bHasPlayerCheated;
	static bool bInvertLook4Pad;

	static CKeyboardState OldKeyState;
	static CKeyboardState NewKeyState;
	static CKeyboardState TempKeyState;
	static char KeyBoardCheatString[30];
	static CMouseControllerState OldMouseControllerState;
	static CMouseControllerState NewMouseControllerState;
	static CMouseControllerState PCTempMouseControllerState;

	static void Initialise();
	void Clear(bool bResetPlayerControls);
	void ClearMouseHistory();
	void ClearKeyBoardHistory();
	void UpdateMouse();
	CControllerState ReconcileTwoControllersInput(CControllerState const& State1, CControllerState const& State2);
	void StartShake(int16_t nDur, uint8_t nFreq);
	void StartShake_Distance(int16_t nDur, uint8_t nFreq, float fX, float fY, float fz);
	void StartShake_Train(float fX, float fY);
	void AddToCheatString(char c);
	void AddToPCCheatString(char c);

	static void UpdatePads();
	void ProcessPCSpecificStuff();
	void Update(int16_t pad);

	static void DoCheats();
	void DoCheats(int16_t unk);

	static void StopPadsShaking();
	void StopShaking(int16_t pad);

	static CPad* GetPad(int32_t pad);

	int16_t GetSteeringLeftRight();
	int16_t GetSteeringUpDown();
	int16_t GetCarGunUpDown();
	int16_t GetCarGunLeftRight();
	int16_t GetPedWalkLeftRight();
	int16_t GetPedWalkUpDown();
	int16_t GetAnalogueUpDown();
	int16_t GetAnalogueLeftRight();
	bool GetLookLeft();
	bool GetLookRight();
	bool GetLookBehindForCar();
	bool GetLookBehindForPed();
	bool GetHorn();
	bool HornJustDown();
	bool GetCarGunFired();
	bool CarGunJustDown();
	int16_t GetHandBrake();
	int16_t GetBrake();
	bool GetExitVehicle();
	bool ExitVehicleJustDown();
	int32_t GetWeapon();
	bool WeaponJustDown();
	int16_t GetAccelerate();
	bool CycleCameraModeJustDown();
	bool CycleCameraModeUpJustDown();
	bool CycleCameraModeDownJustDown();
	bool ChangeStationJustDown();
	bool CycleWeaponLeftJustDown();
	bool CycleWeaponRightJustDown();
	bool GetTarget();
	bool TargetJustDown();
	bool DuckJustDown();
	bool CollectPickupJustDown();
	bool JumpJustDown();
	bool GetSprint();
	bool ShiftTargetLeftJustDown();
	bool ShiftTargetRightJustDown();
	bool GetAnaloguePadUp();
	bool GetAnaloguePadDown();
	bool GetAnaloguePadLeft();
	bool GetAnaloguePadRight();
	bool GetAnaloguePadLeftJustUp();
	bool GetAnaloguePadRightJustUp();
	bool ForceCameraBehindPlayer();
	bool SniperZoomIn();
	bool SniperZoomOut();
	int16_t SniperModeLookLeftRight();
	int16_t SniperModeLookUpDown();
	int16_t LookAroundLeftRight();
	int16_t LookAroundUpDown();
	void ResetAverageWeapon();
	static void FixPadsAfterSave();
	static void PrintErrorMessage();
	static void ResetCheats();
	static char* EditString(char* pStr, int32_t nSize);
	static int32_t* EditCodesForControls(int32_t* pRsKeys, int32_t nSize);
	uint32_t InputHowLongAgo();
	void SetDrunkInputDelay(int32_t delay) { DrunkDrivingBufferUsed = delay; }

	// mouse
	bool GetLeftMouseJustDown() { return !!(NewMouseControllerState.LMB && !OldMouseControllerState.LMB); }
	bool GetRightMouseJustDown() { return !!(NewMouseControllerState.RMB && !OldMouseControllerState.RMB); }
	bool GetMiddleMouseJustDown() { return !!(NewMouseControllerState.MMB && !OldMouseControllerState.MMB); }
	bool GetMouseWheelUpJustDown() { return !!(NewMouseControllerState.WHEELUP && !OldMouseControllerState.WHEELUP); }
	bool GetMouseWheelDownJustDown() { return !!(NewMouseControllerState.WHEELDN && !OldMouseControllerState.WHEELDN); }
	bool GetMouseX1JustDown() { return !!(NewMouseControllerState.MXB1 && !OldMouseControllerState.MXB1); }
	bool GetMouseX2JustDown() { return !!(NewMouseControllerState.MXB2 && !OldMouseControllerState.MXB2); }

	bool GetLeftMouseJustUp() { return !!(!NewMouseControllerState.LMB && OldMouseControllerState.LMB); }
	bool GetRightMouseJustUp() { return !!(!NewMouseControllerState.RMB && OldMouseControllerState.RMB); }
	bool GetMiddleMouseJustUp() { return !!(!NewMouseControllerState.MMB && OldMouseControllerState.MMB); }
	bool GetMouseWheelUpJustUp() { return !!(!NewMouseControllerState.WHEELUP && OldMouseControllerState.WHEELUP); }
	bool GetMouseWheelDownJustUp() { return !!(!NewMouseControllerState.WHEELDN && OldMouseControllerState.WHEELDN); }
	bool GetMouseX1JustUp() { return !!(!NewMouseControllerState.MXB1 && OldMouseControllerState.MXB1); }
	bool GetMouseX2JustUp() { return !!(!NewMouseControllerState.MXB2 && OldMouseControllerState.MXB2); }

	bool GetLeftMouse() { return NewMouseControllerState.LMB; }
	bool GetRightMouse() { return NewMouseControllerState.RMB; }
	bool GetMiddleMouse() { return NewMouseControllerState.MMB; }
	bool GetMouseWheelUp() { return NewMouseControllerState.WHEELUP; }
	bool GetMouseWheelDown() { return NewMouseControllerState.WHEELDN; }
	bool GetMouseX1() { return NewMouseControllerState.MXB1; }
	bool GetMouseX2() { return NewMouseControllerState.MXB2; }

	bool GetLeftMouseUp() { return !OldMouseControllerState.LMB; }
	bool GetRightMouseUp() { return !OldMouseControllerState.RMB; }
	bool GetMiddleMouseUp() { return !OldMouseControllerState.MMB; }
	bool GetMouseWheelUpUp() { return !OldMouseControllerState.WHEELUP; }
	bool GetMouseWheelDownUp() { return !OldMouseControllerState.WHEELDN; }
	bool GetMouseX1Up() { return !OldMouseControllerState.MXB1; }
	bool GetMouseX2Up() { return !OldMouseControllerState.MXB2; }

	float GetMouseX() { return NewMouseControllerState.x; }
	float GetMouseY() { return NewMouseControllerState.y; }

	// keyboard

	bool GetCharJustDown(int32_t c) { return !!(NewKeyState.VK_KEYS[c] && !OldKeyState.VK_KEYS[c]); }
	bool GetFJustDown(int32_t n) { return !!(NewKeyState.F[n] && !OldKeyState.F[n]); }
	bool GetEscapeJustDown() { return !!(NewKeyState.ESC && !OldKeyState.ESC); }
	bool GetInsertJustDown() { return !!(NewKeyState.INS && !OldKeyState.INS); }
	bool GetDeleteJustDown() { return !!(NewKeyState.DEL && !OldKeyState.DEL); }
	bool GetHomeJustDown() { return !!(NewKeyState.HOME && !OldKeyState.HOME); }
	bool GetEndJustDown() { return !!(NewKeyState.END && !OldKeyState.END); }
	bool GetPageUpJustDown() { return !!(NewKeyState.PGUP && !OldKeyState.PGUP); }
	bool GetPageDownJustDown() { return !!(NewKeyState.PGDN && !OldKeyState.PGDN); }
	bool GetUpJustDown() { return !!(NewKeyState.UP && !OldKeyState.UP); }
	bool GetDownJustDown() { return !!(NewKeyState.DOWN && !OldKeyState.DOWN); }
	bool GetLeftJustDown() { return !!(NewKeyState.LEFT && !OldKeyState.LEFT); }
	bool GetRightJustDown() { return !!(NewKeyState.RIGHT && !OldKeyState.RIGHT); }
	bool GetScrollLockJustDown() { return !!(NewKeyState.SCROLLLOCK && !OldKeyState.SCROLLLOCK); }
	bool GetPauseJustDown() { return !!(NewKeyState.PAUSE && !OldKeyState.PAUSE); }
	bool GetNumLockJustDown() { return !!(NewKeyState.NUMLOCK && !OldKeyState.NUMLOCK); }
	bool GetDivideJustDown() { return !!(NewKeyState.DIV && !OldKeyState.DIV); }
	bool GetTimesJustDown() { return !!(NewKeyState.MUL && !OldKeyState.MUL); }
	bool GetMinusJustDown() { return !!(NewKeyState.SUB && !OldKeyState.SUB); }
	bool GetPlusJustDown() { return !!(NewKeyState.ADD && !OldKeyState.ADD); }
	bool GetPadEnterJustDown() { return !!(NewKeyState.ENTER && !OldKeyState.ENTER); }
	bool GetPadDelJustDown() { return !!(NewKeyState.DECIMAL && !OldKeyState.DECIMAL); }
	bool GetPad1JustDown() { return !!(NewKeyState.NUM1 && !OldKeyState.NUM1); }
	bool GetPad2JustDown() { return !!(NewKeyState.NUM2 && !OldKeyState.NUM2); }
	bool GetPad3JustDown() { return !!(NewKeyState.NUM3 && !OldKeyState.NUM3); }
	bool GetPad4JustDown() { return !!(NewKeyState.NUM4 && !OldKeyState.NUM4); }
	bool GetPad5JustDown() { return !!(NewKeyState.NUM5 && !OldKeyState.NUM5); }
	bool GetPad6JustDown() { return !!(NewKeyState.NUM6 && !OldKeyState.NUM6); }
	bool GetPad7JustDown() { return !!(NewKeyState.NUM7 && !OldKeyState.NUM7); }
	bool GetPad8JustDown() { return !!(NewKeyState.NUM8 && !OldKeyState.NUM8); }
	bool GetPad9JustDown() { return !!(NewKeyState.NUM9 && !OldKeyState.NUM9); }
	bool GetPad0JustDown() { return !!(NewKeyState.NUM0 && !OldKeyState.NUM0); }
	bool GetBackspaceJustDown() { return !!(NewKeyState.BACKSP && !OldKeyState.BACKSP); }
	bool GetTabJustDown() { return !!(NewKeyState.TAB && !OldKeyState.TAB); }
	bool GetCapsLockJustDown() { return !!(NewKeyState.CAPSLOCK && !OldKeyState.CAPSLOCK); }
	bool GetReturnJustDown() { return !!(NewKeyState.EXTENTER && !OldKeyState.EXTENTER); }
	bool GetLeftShiftJustDown() { return !!(NewKeyState.LSHIFT && !OldKeyState.LSHIFT); }
	bool GetShiftJustDown() { return !!(NewKeyState.SHIFT && !OldKeyState.SHIFT); }
	bool GetRightShiftJustDown() { return !!(NewKeyState.RSHIFT && !OldKeyState.RSHIFT); }
	bool GetLeftCtrlJustDown() { return !!(NewKeyState.LCTRL && !OldKeyState.LCTRL); }
	bool GetRightCtrlJustDown() { return !!(NewKeyState.RCTRL && !OldKeyState.RCTRL); }
	bool GetLeftAltJustDown() { return !!(NewKeyState.LALT && !OldKeyState.LALT); }
	bool GetRightAltJustDown() { return !!(NewKeyState.RALT && !OldKeyState.RALT); }
	bool GetLeftWinJustDown() { return !!(NewKeyState.LWIN && !OldKeyState.LWIN); }
	bool GetRightWinJustDown() { return !!(NewKeyState.RWIN && !OldKeyState.RWIN); }
	bool GetAppsJustDown() { return !!(NewKeyState.APPS && !OldKeyState.APPS); }
	bool GetEnterJustDown() { return GetPadEnterJustDown() || GetReturnJustDown(); }
	bool GetAltJustDown() { return GetLeftAltJustDown() || GetRightAltJustDown(); }

	bool GetLeftJustUp() { return !!(!NewKeyState.LEFT && OldKeyState.LEFT); }
	bool GetRightJustUp() { return !!(!NewKeyState.RIGHT && OldKeyState.RIGHT); }
	bool GetEnterJustUp() { return GetPadEnterJustUp() || GetReturnJustUp(); }
	bool GetReturnJustUp() { return !!(!NewKeyState.EXTENTER && OldKeyState.EXTENTER); }
	bool GetPadEnterJustUp() { return !!(!NewKeyState.ENTER && OldKeyState.ENTER); }

	bool GetChar(int32_t c) { return NewKeyState.VK_KEYS[c]; }
	bool GetF(int32_t n) { return NewKeyState.F[n]; }
	bool GetEscape() { return NewKeyState.ESC; }
	bool GetInsert() { return NewKeyState.INS; }
	bool GetDelete() { return NewKeyState.DEL; }
	bool GetHome() { return NewKeyState.HOME; }
	bool GetEnd() { return NewKeyState.END; }
	bool GetPageUp() { return NewKeyState.PGUP; }
	bool GetPageDown() { return NewKeyState.PGDN; }
	bool GetUp() { return NewKeyState.UP; }
	bool GetDown() { return NewKeyState.DOWN; }
	bool GetLeft() { return NewKeyState.LEFT; }
	bool GetRight() { return NewKeyState.RIGHT; }
	bool GetScrollLock() { return NewKeyState.SCROLLLOCK; }
	bool GetPause() { return NewKeyState.PAUSE; }
	bool GetNumLock() { return NewKeyState.NUMLOCK; }
	bool GetDivide() { return NewKeyState.DIV; }
	bool GetTimes() { return NewKeyState.MUL; }
	bool GetMinus() { return NewKeyState.SUB; }
	bool GetPlus() { return NewKeyState.ADD; }
	bool GetPadEnter() { return NewKeyState.ENTER; } //  GetEnterJustDown
	bool GetPadDel() { return NewKeyState.DECIMAL; }
	bool GetPad1() { return NewKeyState.NUM1; }
	bool GetPad2() { return NewKeyState.NUM2; }
	bool GetPad3() { return NewKeyState.NUM3; }
	bool GetPad4() { return NewKeyState.NUM4; }
	bool GetPad5() { return NewKeyState.NUM5; }
	bool GetPad6() { return NewKeyState.NUM6; }
	bool GetPad7() { return NewKeyState.NUM7; }
	bool GetPad8() { return NewKeyState.NUM8; }
	bool GetPad9() { return NewKeyState.NUM9; }
	bool GetPad0() { return NewKeyState.NUM0; }
	bool GetBackspace() { return NewKeyState.BACKSP; }
	bool GetTab() { return NewKeyState.TAB; }
	bool GetCapsLock() { return NewKeyState.CAPSLOCK; }
	bool GetEnter() { return NewKeyState.EXTENTER; }
	bool GetLeftShift() { return NewKeyState.LSHIFT; }
	bool GetShift() { return NewKeyState.SHIFT; }
	bool GetRightShift() { return NewKeyState.RSHIFT; }
	bool GetLeftCtrl() { return NewKeyState.LCTRL; }
	bool GetRightCtrl() { return NewKeyState.RCTRL; }
	bool GetLeftAlt() { return NewKeyState.LALT; }
	bool GetRightAlt() { return NewKeyState.RALT; }
	bool GetLeftWin() { return NewKeyState.LWIN; }
	bool GetRightWin() { return NewKeyState.RWIN; }
	bool GetApps() { return NewKeyState.APPS; }
	// pad

	bool GetTriangleJustDown() { return !!(NewState.Triangle && !OldState.Triangle); }
	bool GetCircleJustDown() { return !!(NewState.Circle && !OldState.Circle); }
	bool GetCrossJustDown() { return !!(NewState.Cross && !OldState.Cross); }
	bool GetSquareJustDown() { return !!(NewState.Square && !OldState.Square); }
	bool GetDPadUpJustDown() { return !!(NewState.DPadUp && !OldState.DPadUp); }
	bool GetDPadDownJustDown() { return !!(NewState.DPadDown && !OldState.DPadDown); }
	bool GetDPadLeftJustDown() { return !!(NewState.DPadLeft && !OldState.DPadLeft); }
	bool GetDPadRightJustDown() { return !!(NewState.DPadRight && !OldState.DPadRight); }
	bool GetLeftShoulder1JustDown() { return !!(NewState.LeftShoulder1 && !OldState.LeftShoulder1); }
	bool GetLeftShoulder2JustDown() { return !!(NewState.LeftShoulder2 && !OldState.LeftShoulder2); }
	bool GetRightShoulder1JustDown() { return !!(NewState.RightShoulder1 && !OldState.RightShoulder1); }
	bool GetRightShoulder2JustDown() { return !!(NewState.RightShoulder2 && !OldState.RightShoulder2); }
	bool GetLeftShockJustDown() { return !!(NewState.LeftShock && !OldState.LeftShock); }
	bool GetRightShockJustDown() { return !!(NewState.RightShock && !OldState.RightShock); }
	bool GetStartJustDown() { return !!(NewState.Start && !OldState.Start); }
	bool GetSelectJustDown() { return !!(NewState.Select && !OldState.Select); }
	bool GetLeftStickXJustDown() { return !!(NewState.LeftStickX && !OldState.LeftStickX); }
	bool GetLeftStickYJustDown() { return !!(NewState.LeftStickY && !OldState.LeftStickY); }

	bool GetTriangleJustUp() { return !!(!NewState.Triangle && OldState.Triangle); }
	bool GetCircleJustUp() { return !!(!NewState.Circle && OldState.Circle); }
	bool GetCrossJustUp() { return !!(!NewState.Cross && OldState.Cross); }
	bool GetSquareJustUp() { return !!(!NewState.Square && OldState.Square); }
	bool GetDPadUpJustUp() { return !!(!NewState.DPadUp && OldState.DPadUp); }
	bool GetDPadDownJustUp() { return !!(!NewState.DPadDown && OldState.DPadDown); }
	bool GetDPadLeftJustUp() { return !!(!NewState.DPadLeft && OldState.DPadLeft); }
	bool GetDPadRightJustUp() { return !!(!NewState.DPadRight && OldState.DPadRight); }

	bool GetTriangle() { return !!NewState.Triangle; }
	bool GetCircle() { return !!NewState.Circle; }
	bool GetCross() { return !!NewState.Cross; }
	bool GetSquare() { return !!NewState.Square; }
	bool GetDPadUp() { return !!NewState.DPadUp; }
	bool GetDPadDown() { return !!NewState.DPadDown; }
	bool GetDPadLeft() { return !!NewState.DPadLeft; }
	bool GetDPadRight() { return !!NewState.DPadRight; }
	bool GetLeftShoulder1() { return !!NewState.LeftShoulder1; }
	bool GetLeftShoulder2() { return !!NewState.LeftShoulder2; }
	bool GetRightShoulder1() { return !!NewState.RightShoulder1; }
	bool GetRightShoulder2() { return !!NewState.RightShoulder2; }
	bool GetStart() { return !!NewState.Start; }
	bool GetSelect() { return !!NewState.Select; }
	int16_t GetLeftStickX() { return NewState.LeftStickX; }
	int16_t GetLeftStickY() { return NewState.LeftStickY; }
	int16_t GetRightStickX() { return NewState.RightStickX; }
	int16_t GetRightStickY() { return NewState.RightStickY; }

	bool ArePlayerControlsDisabled() { return DisablePlayerControls != PLAYERCONTROL_ENABLED; }
	void SetDisablePlayerControls(uint16_t who) { DisablePlayerControls |= who; }
	void SetEnablePlayerControls(uint16_t who) { DisablePlayerControls &= ~who; }
	bool IsPlayerControlsDisabledBy(uint16_t who) { return DisablePlayerControls & who; }

	int16_t GetMode() { return Mode; }
	void SetMode(int16_t mode) { Mode = mode; }

	static bool IsNoOrObsolete() { return bDisplayNoControllerMessage || bObsoleteControllerMessage; }
};

VALIDATE_SIZE(CPad, 0xFC);
extern CPad Pads[MAX_PADS];
