#pragma once

// based on x-gtasa

enum eControllerType
{
	KEYBOARD = 0,
	OPTIONAL_EXTRA,
	MOUSE,
	JOYSTICK,
	MAX_CONTROLLERTYPES,
};

enum e_ControllerAction
{
	PED_FIREWEAPON = 0,
	PED_CYCLE_WEAPON_RIGHT,
	PED_CYCLE_WEAPON_LEFT,
	GO_FORWARD,
	GO_BACK,
	GO_LEFT,
	GO_RIGHT,
	PED_SNIPER_ZOOM_IN,
	PED_SNIPER_ZOOM_OUT,
	VEHICLE_ENTER_EXIT,
	CAMERA_CHANGE_VIEW_ALL_SITUATIONS,
	PED_JUMPING,
	PED_SPRINT,
	PED_LOOKBEHIND,
	PED_DUCK,
	PED_ANSWER_PHONE,
	VEHICLE_FIREWEAPON,
	VEHICLE_ACCELERATE,
	VEHICLE_BRAKE,
	VEHICLE_CHANGE_RADIO_STATION,
	VEHICLE_HORN,
	TOGGLE_SUBMISSIONS,
	VEHICLE_HANDBRAKE,
	PED_1RST_PERSON_LOOK_LEFT,
	PED_1RST_PERSON_LOOK_RIGHT,
	VEHICLE_LOOKLEFT,
	VEHICLE_LOOKRIGHT,
	VEHICLE_LOOKBEHIND,
	VEHICLE_TURRETLEFT,
	VEHICLE_TURRETRIGHT,
	VEHICLE_TURRETUP,
	VEHICLE_TURRETDOWN,
	PED_CYCLE_TARGET_LEFT,
	PED_CYCLE_TARGET_RIGHT,
	PED_CENTER_CAMERA_BEHIND_PLAYER,
	PED_LOCK_TARGET,
	NETWORK_TALK,
	PED_1RST_PERSON_LOOK_UP,
	PED_1RST_PERSON_LOOK_DOWN,
	_CONTROLLERACTION_36, // Unused
	TOGGLE_DPAD,
	SWITCH_DEBUG_CAM_ON,
	TAKE_SCREEN_SHOT,
	SHOW_MOUSE_POINTER_TOGGLE,
	UNKNOWN_ACTION,
	MAX_CONTROLLERACTIONS,
};

enum e_ControllerActionType
{
	ACTIONTYPE_1RSTPERSON = 0,
	ACTIONTYPE_3RDPERSON,
	ACTIONTYPE_VEHICLE,
	ACTIONTYPE_VEHICLE_3RDPERSON,
	ACTIONTYPE_COMMON,
	ACTIONTYPE_1RST3RDPERSON,
	ACTIONTYPE_NONE,
};

enum eContSetOrder
{
	SETORDER_NONE = 0,
	SETORDER_1,
	SETORDER_2,
	SETORDER_3,
	SETORDER_4,
	MAX_SETORDERS,
};

enum eSimCheckers
{
	SIM_X1 = 0,
	SIM_Y1, // DPad
	SIM_X2,
	SIM_Y2, // LeftStick

	MAX_SIMS
};

class CMouseControllerState;
class CControllerState;

#define JOY_BUTTONS 32
#define MAX_BUTTONS (JOY_BUTTONS + 1)

#define ACTIONNAME_LENGTH 40

struct JoyState
{
	int8_t id;
	bool isGamepad;
	uint8_t numButtons;
	uint8_t buttons[MAX_BUTTONS];
	bool mappedButtons[MAX_BUTTONS];
};

class CControllerConfigManager
{
public:
	struct tControllerConfigBind
	{
		int32_t m_Key;
		int32_t m_ContSetOrder;

		tControllerConfigBind()
		{
			m_Key = 0;
			m_ContSetOrder = 0;
		}
	};

	bool m_bFirstCapture;
	JoyState m_OldState;
	JoyState m_NewState;
	wchar m_aActionNames[MAX_CONTROLLERACTIONS][ACTIONNAME_LENGTH];
	bool m_aButtonStates[MAX_BUTTONS];
	tControllerConfigBind m_aSettings[MAX_CONTROLLERACTIONS][MAX_CONTROLLERTYPES];
	bool m_aSimCheckers[MAX_SIMS][MAX_CONTROLLERTYPES];
	bool m_bMouseAssociated;
	float m_lStickSensX, m_lStickSensY, m_rStickSensX, m_rStickSensY;
	float m_lStickDeadzone, m_rStickDeadzone;

	static uint32_t ms_padButtonsInited;

	CControllerConfigManager();

	void MakeControllerActionsBlank();

	int32_t GetJoyButtonJustDown();

	void SaveSettings(int32_t file);
	void LoadSettings(int32_t file);

	void InitDefaultControlConfiguration();
	void InitDefaultControlConfigMouse(CMouseControllerState const& availableButtons);
	void InitDefaultControlConfigJoyPad(uint32_t buttons);
	void InitialiseControllerActionNameArray();

	void UpdateJoyInConfigMenus_ButtonDown(int32_t button, int32_t padnumber);
	void AffectControllerStateOn_ButtonDown(int32_t button, eControllerType type);
	void AffectControllerStateOn_ButtonDown_Driving(int32_t button, eControllerType type, CControllerState& state);
	void AffectControllerStateOn_ButtonDown_FirstPersonOnly(int32_t button, eControllerType type, CControllerState& state);
	void AffectControllerStateOn_ButtonDown_ThirdPersonOnly(int32_t button, eControllerType type, CControllerState& state);
	void AffectControllerStateOn_ButtonDown_FirstAndThirdPersonOnly(int32_t button, eControllerType type, CControllerState& state);
	void AffectControllerStateOn_ButtonDown_AllStates(int32_t button, eControllerType type, CControllerState& state);
	void AffectControllerStateOn_ButtonDown_VehicleAndThirdPersonOnly(int32_t button, eControllerType type, CControllerState& state);

	void UpdateJoyInConfigMenus_ButtonUp(int32_t button, int32_t padnumber);
	void AffectControllerStateOn_ButtonUp(int32_t button, eControllerType type);
	void AffectControllerStateOn_ButtonUp_All_Player_States(int32_t button, eControllerType type, CControllerState& state);

	void AffectPadFromKeyBoard();
	void AffectPadFromMouse();

	void ClearSimButtonPressCheckers();

	bool GetIsKeyboardKeyDown(RsKeyCodes keycode);
	bool GetIsKeyboardKeyJustDown(RsKeyCodes keycode);
	bool GetIsMouseButtonDown(RsKeyCodes keycode);
	bool GetIsMouseButtonUp(RsKeyCodes keycode);

	void DeleteMatchingCommonControls(e_ControllerAction action, int32_t key, eControllerType type);
	void DeleteMatching3rdPersonControls(e_ControllerAction action, int32_t key, eControllerType type);
	void DeleteMatching1rst3rdPersonControls(e_ControllerAction action, int32_t key, eControllerType type);
	void DeleteMatchingVehicleControls(e_ControllerAction action, int32_t key, eControllerType type);
	void DeleteMatchingVehicle_3rdPersonControls(e_ControllerAction action, int32_t key, eControllerType type);
	void DeleteMatching1rstPersonControls(e_ControllerAction action, int32_t key, eControllerType type);
	void DeleteMatchingActionInitiators(e_ControllerAction action, int32_t key, eControllerType type);

	bool IsAnyVehicleActionAssignedToMouseKey(int32_t key);

	bool GetIsKeyBlank(int32_t key, eControllerType type);
	e_ControllerActionType GetActionType(e_ControllerAction action);

	void ClearSettingsAssociatedWithAction(e_ControllerAction action, eControllerType type);
	wchar* GetControllerSettingTextWithOrderNumber(e_ControllerAction action, eContSetOrder setorder);
	wchar* GetControllerSettingTextKeyBoard(e_ControllerAction action, eControllerType type);
	wchar* GetControllerSettingTextMouse(e_ControllerAction action);
	wchar* GetControllerSettingTextJoystick(e_ControllerAction action);

	int32_t GetNumOfSettingsForAction(e_ControllerAction action);
	void GetWideStringOfCommandKeys(uint16_t action, wchar* text, uint16_t leight);
	int32_t GetControllerKeyAssociatedWithAction(e_ControllerAction action, eControllerType type);

	void UpdateJoyButtonState(int32_t padnumber);

	bool GetIsActionAButtonCombo(e_ControllerAction action);
	wchar* GetButtonComboText(e_ControllerAction action);
	void SetControllerKeyAssociatedWithAction(e_ControllerAction action, int32_t key, eControllerType type);
	int32_t GetMouseButtonAssociatedWithAction(e_ControllerAction action);
	void SetMouseButtonAssociatedWithAction(e_ControllerAction action, int32_t button);
	void ResetSettingOrder(e_ControllerAction action);
};

extern CControllerConfigManager ControlsManager;
