#include "common.h"
#include "platform.h"
#include "crossplatform.h"
#include "Renderer.h"
#include "Frontend.h"
#include "Window.h"
#include "Input.h"
#include "Font.h"
#include "Camera.h"
#include "main.h"
#include "MBlur.h"
#include "postfx.h"
#include "custompipes.h"
#include "RwHelper.h"
#include "Text.h"
#include "Streaming.h"
#include "FileLoader.h"
#include "Collision.h"
#include "ModelInfo.h"
#include "Pad.h"
#include "ControllerConfig.h"
#include "DMAudio.h"
#include "IniFile.h"
#include "CarCtrl.h"
#include "Population.h"

// Menu screens array is at the bottom of the file.

#define VIDEOMODE_SELECTOR \
	MENUACTION_CFO_SELECT, "FEM_SCF", \
	    { new CCFOSelect((int8_t*)&FrontEndMenuManager.m_nPrefsWindowed, "VideoMode", "Windowed", screenModes, 2, true, ScreenModeAfterChange, true) }, 0, 0, \
	    MENUALIGN_LEFT,

#define MULTISAMPLING_SELECTOR \
	MENUACTION_CFO_DYNAMIC, "FED_AAS", \
	    { new CCFODynamic((int8_t*)&FrontEndMenuManager.m_nPrefsMSAALevel, "Graphics", "MultiSampling", MultiSamplingDraw, MultiSamplingButtonPress) }, 0, 0, \
	    MENUALIGN_LEFT,

#define CUTSCENE_BORDERS_TOGGLE \
	MENUACTION_CFO_SELECT, "FEM_CSB", \
	    { new CCFOSelect((int8_t*)&FrontEndMenuManager.m_PrefsCutsceneBorders, "Display", "CutsceneBorders", off_on, 2, false) }, 0, 0, MENUALIGN_LEFT,

#define FREE_CAM_TOGGLE \
	MENUACTION_CFO_SELECT, "FEC_FRC", { new CCFOSelect((int8_t*)&TheCamera.bFreeCam, "Display", "FreeCam", off_on, 2, false) }, 0, 0, MENUALIGN_LEFT,

#define DUALPASS_SELECTOR \
	MENUACTION_CFO_SELECT, "FEM_2PR", { new CCFOSelect((int8_t*)&gPS2alphaTest, "Graphics", "PS2AlphaTest", off_on, 2, false) }, 0, 0, MENUALIGN_LEFT,

// 0.2f - 3.4f makes it possible to have 1.0f somewhere inbetween
#define DENSITY_SLIDERS \
	MENUACTION_CFO_SLIDER, "FEM_PED", { new CCFOSlider(&CIniFile::PedNumberMultiplier, "Display", "PedDensity", 0.2f, 3.4f, PedDensityChange) }, 0, 0, \
	    MENUALIGN_LEFT, MENUACTION_CFO_SLIDER, "FEM_CAR", \
	    { new CCFOSlider(&CIniFile::CarNumberMultiplier, "Display", "CarDensity", 0.2f, 3.4f, CarDensityChange) }, 0, 0, MENUALIGN_LEFT,

#define ISLAND_LOADING_SELECTOR \
	MENUACTION_CFO_SELECT, "FEM_ISL", \
	    { new CCFOSelect((int8_t*)&FrontEndMenuManager.m_PrefsIslandLoading, "Graphics", "IslandLoading", islandLoadingOpts, ARRAY_SIZE(islandLoadingOpts), \
		                 true, IslandLoadingAfterChange) }, \
	    0, 0, MENUALIGN_LEFT,

#define POSTFX_SELECTORS \
	MENUACTION_CFO_SELECT, "FED_CLF", \
	    { new CCFOSelect((int8_t*)&CPostFX::EffectSwitch, "Graphics", "ColourFilter", filterNames, ARRAY_SIZE(filterNames), false) }, 0, 0, MENUALIGN_LEFT, \
	    MENUACTION_CFO_SELECT, "FED_MBL", { new CCFOSelect((int8_t*)&CPostFX::MotionBlurOn, "Graphics", "MotionBlur", off_on, 2, false) }, 0, 0, \
	    MENUALIGN_LEFT,

#define INVERT_PAD_SELECTOR \
	MENUACTION_CFO_SELECT, "FEC_ILU", { new CCFOSelect((int8_t*)&CPad::bInvertLook4Pad, "Controller", "InvertPad", off_on, 2, false) }, 0, 0, MENUALIGN_LEFT,

#define SELECT_CONTROLLER_TYPE

const char* filterNames[] = { "FEM_NON", "FEM_SIM", "FEM_NRM", "FEM_MOB" };
const char* off_on[] = { "FEM_OFF", "FEM_ON" };

void RestoreDefGraphics(int8_t action)
{
	if (action != FEOPTION_ACTION_SELECT)
		return;

	gPS2alphaTest = false;
	FrontEndMenuManager.m_nPrefsMSAALevel = FrontEndMenuManager.m_nDisplayMSAALevel = 0;
	if (!FrontEndMenuManager.m_bGameNotLoaded)
	{
		FrontEndMenuManager.m_PrefsIslandLoading = FrontEndMenuManager.ISLAND_LOADING_LOW;
		CStreaming::RemoveUnusedBigBuildings(CGame::currLevel);
		CStreaming::RemoveUnusedBuildings(CGame::currLevel);
		CStreaming::RequestIslands(CGame::currLevel);
		CStreaming::LoadAllRequestedModels(true);
	}
	else
		FrontEndMenuManager.m_PrefsIslandLoading = FrontEndMenuManager.ISLAND_LOADING_LOW;
	FrontEndMenuManager.m_PrefsFrameLimiter = true;
	FrontEndMenuManager.m_PrefsVsyncDisp = true;
	FrontEndMenuManager.m_PrefsVsync = true;
	FrontEndMenuManager.m_PrefsUseWideScreen = false;
	FrontEndMenuManager.m_nDisplayVideoMode = FrontEndMenuManager.m_nPrefsVideoMode;
	CMBlur::BlurOn = false;
	FrontEndMenuManager.SaveSettings();
}

void RestoreDefDisplay(int8_t action)
{
	if (action != FEOPTION_ACTION_SELECT)
		return;

	FrontEndMenuManager.m_PrefsCutsceneBorders = true;
	TheCamera.bFreeCam = false;
	CIniFile::LoadIniFile();
	FrontEndMenuManager.m_PrefsBrightness = 256;
	FrontEndMenuManager.m_PrefsLOD = 1.2f;
	CRenderer::ms_lodDistScale = 1.2f;
	FrontEndMenuManager.m_PrefsShowSubtitles = false;
	FrontEndMenuManager.m_PrefsShowLegends = true;
	FrontEndMenuManager.m_PrefsRadarMode = 0;
	FrontEndMenuManager.m_PrefsShowHud = true;
	FrontEndMenuManager.SaveSettings();
}

const char* islandLoadingOpts[] = { "FEM_LOW", "FEM_MED", "FEM_HIG" };
void IslandLoadingAfterChange(int8_t before, int8_t after)
{
	if (!FrontEndMenuManager.m_bGameNotLoaded)
	{
		if (after > FrontEndMenuManager.ISLAND_LOADING_LOW)
		{
			FrontEndMenuManager.m_PrefsIslandLoading = before; // calls below needs previous mode :shrug:

			if (after == FrontEndMenuManager.ISLAND_LOADING_HIGH)
			{
				CStreaming::RemoveIslandsNotUsed(LEVEL_BEACH);
				CStreaming::RemoveIslandsNotUsed(LEVEL_MAINLAND);
			}
			if (before == FrontEndMenuManager.ISLAND_LOADING_LOW)
			{
				FrontEndMenuManager.m_PrefsIslandLoading = after;
				CStreaming::RequestBigBuildings(CGame::currLevel);
			}
			else if (before == FrontEndMenuManager.ISLAND_LOADING_HIGH)
			{
				FrontEndMenuManager.m_PrefsIslandLoading = after;
				CStreaming::RequestIslands(CGame::currLevel);
			}
			else
				FrontEndMenuManager.m_PrefsIslandLoading = after;
		}
		else
		{ // low
			CStreaming::RemoveUnusedBigBuildings(CGame::currLevel);
			CStreaming::RemoveUnusedBuildings(CGame::currLevel);
			CStreaming::RequestIslands(CGame::currLevel);
		}

		CStreaming::LoadAllRequestedModels(true);
	}

	FrontEndMenuManager.SetHelperText(0);
}

void PedDensityChange(float before, float after)
{
	CPopulation::MaxNumberOfPedsInUse = DEFAULT_MAX_NUMBER_OF_PEDS * after;
	CPopulation::MaxNumberOfPedsInUseInterior = DEFAULT_MAX_NUMBER_OF_PEDS_INTERIOR * after;
}

void CarDensityChange(float before, float after)
{
	CCarCtrl::MaxNumberOfCarsInUse = DEFAULT_MAX_NUMBER_OF_CARS * after;
}

void GraphicsGoBack()
{
	FrontEndMenuManager.m_nDisplayMSAALevel = FrontEndMenuManager.m_nPrefsMSAALevel;
}

void MultiSamplingButtonPress(int8_t action)
{
	if (action == FEOPTION_ACTION_SELECT)
	{
		if (FrontEndMenuManager.m_nDisplayMSAALevel != FrontEndMenuManager.m_nPrefsMSAALevel)
		{
			FrontEndMenuManager.m_nPrefsMSAALevel = FrontEndMenuManager.m_nDisplayMSAALevel;
			Window::SetVideoMode(FrontEndMenuManager.m_nPrefsVideoMode);
			DMAudio.ChangeMusicMode(MUSICMODE_FRONTEND);
			DMAudio.Service();
			FrontEndMenuManager.SetHelperText(0);
			FrontEndMenuManager.SaveSettings();
		}
	}
	else if (action == FEOPTION_ACTION_LEFT || action == FEOPTION_ACTION_RIGHT)
	{
		if (FrontEndMenuManager.m_bGameNotLoaded)
		{
			FrontEndMenuManager.m_nDisplayMSAALevel += (action == FEOPTION_ACTION_RIGHT ? 1 : -1);

			int i = 0;
			int maxAA = RwD3D8EngineGetMaxMultiSamplingLevels();
			while (maxAA != 1)
			{
				i++;
				maxAA >>= 1;
			}

			if (FrontEndMenuManager.m_nDisplayMSAALevel < 0)
				FrontEndMenuManager.m_nDisplayMSAALevel = i;
			else if (FrontEndMenuManager.m_nDisplayMSAALevel > i)
				FrontEndMenuManager.m_nDisplayMSAALevel = 0;
		}
	}
	else if (action == FEOPTION_ACTION_FOCUSLOSS)
	{
		if (FrontEndMenuManager.m_nDisplayMSAALevel != FrontEndMenuManager.m_nPrefsMSAALevel)
		{
			FrontEndMenuManager.m_nDisplayMSAALevel = FrontEndMenuManager.m_nPrefsMSAALevel;
			FrontEndMenuManager.SetHelperText(3);
		}
	}
}

wchar* MultiSamplingDraw(bool* disabled, bool userHovering)
{
	static wchar unicodeTemp[64];
	if (userHovering)
	{
		if (FrontEndMenuManager.m_nDisplayMSAALevel == FrontEndMenuManager.m_nPrefsMSAALevel)
		{
			if (FrontEndMenuManager.m_nHelperTextMsgId == 1) // Press enter to apply
				FrontEndMenuManager.ResetHelperText();
		}
		else
		{
			FrontEndMenuManager.SetHelperText(1);
		}
	}
	else
	{
		if (FrontEndMenuManager.m_nDisplayMSAALevel != FrontEndMenuManager.m_nPrefsMSAALevel)
		{
			FrontEndMenuManager.m_nDisplayMSAALevel = FrontEndMenuManager.m_nPrefsMSAALevel;
		}
	}

	if (!FrontEndMenuManager.m_bGameNotLoaded)
		*disabled = true;

	switch (FrontEndMenuManager.m_nDisplayMSAALevel)
	{
		case 0:
			return TheText.Get("FEM_OFF");
		default:
			sprintf(gString, "%iX", 1 << (FrontEndMenuManager.m_nDisplayMSAALevel));
			AsciiToUnicode(gString, unicodeTemp);
			return unicodeTemp;
	}
}

const char* screenModes[] = { "FED_FLS", "FED_WND" };
void ScreenModeAfterChange(int8_t before, int8_t after)
{
	Window::SetVideoMode(FrontEndMenuManager.m_nPrefsVideoMode); // apply same resolution
	DMAudio.ChangeMusicMode(MUSICMODE_FRONTEND);
	DMAudio.Service();
	FrontEndMenuManager.SetHelperText(0);
}

wchar selectedJoystickUnicode[128];
int cachedButtonNum = -1;

wchar* DetectJoystickDraw(bool* disabled, bool userHovering)
{
	int numButtons;
	int found = -1;
	const char* joyname;
	if (userHovering)
	{
		for (int i = 0; i <= GLFW_JOYSTICK_LAST; i++)
		{
			if ((joyname = glfwGetJoystickName(i)))
			{
				const uint8_t* buttons = glfwGetJoystickButtons(i, &numButtons);
				for (int j = 0; j < numButtons; j++)
				{
					if (buttons[j])
					{
						found = i;
						break;
					}
				}
				if (found != -1)
					break;
			}
		}

		if (found != -1 && Input::GetJoystickId(0) != found)
		{
			if (Input::GetJoystickId(0) != -1 && Input::GetJoystickId(0) != found)
				Input::SetJoystickId(1, Input::GetJoystickId(0));
			else
				Input::SetJoystickId(1, -1);

			strcpy(Input::GetJoystickName(), joyname);
			Input::SetJoystickId(0, found);
			cachedButtonNum = numButtons;
		}
	}
	if (Input::GetJoystickId(0) == -1)
		AsciiToUnicode("Not found", selectedJoystickUnicode);
	else
		AsciiToUnicode(Input::GetJoystickName(), selectedJoystickUnicode);

	return selectedJoystickUnicode;
}

void DetectJoystickGoBack()
{
	if (cachedButtonNum != -1)
	{
		ControlsManager.InitDefaultControlConfigJoyPad(cachedButtonNum);
		SaveINIControllerSettings();
		cachedButtonNum = -1;
	}
}

CMenuScreenCustom aScreens[] = {
	// MENUPAGE_STATS = 0
	{
	    "FEH_STA",
	    MENUPAGE_NONE,
	    nullptr,
	    nullptr,
	    MENUACTION_GOBACK,
	    "FEDS_TB",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    190,
	    320,
	    MENUALIGN_RIGHT,
	},

	// MENUPAGE_NEW_GAME = 1
	{
	    "FEP_STG",
	    MENUPAGE_NONE,
	    nullptr,
	    nullptr,
	    MENUACTION_CHANGEMENU,
	    "FES_NGA",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NEW_GAME_RELOAD },
	    320,
	    155,
	    MENUALIGN_CENTER,
	    MENUACTION_CHANGEMENU,
	    "FES_LOA",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CHOOSE_LOAD_SLOT },
	    0,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_CHANGEMENU,
	    "FES_DEL",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CHOOSE_DELETE_SLOT },
	    0,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_GOBACK,
	    "FEDS_TB",
	    { nullptr, SAVESLOT_NONE, 0 },
	    0,
	    0,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_BRIEFS = 2
	{
	    "FEH_BRI",
	    MENUPAGE_NONE,
	    nullptr,
	    nullptr,
	    MENUACTION_GOBACK,
	    "FEDS_TB",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    190,
	    320,
	    MENUALIGN_RIGHT,
	},

	// MENUPAGE_SOUND_SETTINGS = 3
	{
	    "FEH_AUD",
	    MENUPAGE_OPTIONS,
	    nullptr,
	    nullptr,
	    MENUACTION_MUSICVOLUME,
	    "FEA_MUS",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_SOUND_SETTINGS },
	    40,
	    76,
	    MENUALIGN_LEFT,
	    MENUACTION_SFXVOLUME,
	    "FEA_SFX",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_SOUND_SETTINGS },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_MP3VOLUMEBOOST,
	    "FEA_MPB",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_SOUND_SETTINGS },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_AUDIOHW,
	    "FEA_3DH",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_SOUND_SETTINGS },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_SPEAKERCONF,
	    "FEA_SPK",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_SOUND_SETTINGS },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_DYNAMICACOUSTIC,
	    "FET_DAM",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_SOUND_SETTINGS },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_RADIO,
	    "FEA_RSS",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_SOUND_SETTINGS },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_RESTOREDEF,
	    "FET_DEF",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_SOUND_SETTINGS },
	    320,
	    367,
	    MENUALIGN_CENTER,
	    MENUACTION_GOBACK,
	    "FEDS_TB",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    0,
	    0,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_DISPLAY_SETTINGS = 4
	{
	    "FEH_DIS",
	    MENUPAGE_OPTIONS,
	    new CCustomScreenLayout({ 40, 78, 25, true }),
	    nullptr,
	    MENUACTION_BRIGHTNESS,
	    "FED_BRI",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_DISPLAY_SETTINGS },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_DRAWDIST,
	    "FEM_LOD",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_DISPLAY_SETTINGS },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    DENSITY_SLIDERS CUTSCENE_BORDERS_TOGGLE FREE_CAM_TOGGLE MENUACTION_LEGENDS,
	    "MAP_LEG",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_DISPLAY_SETTINGS },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_RADARMODE,
	    "FED_RDR",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_DISPLAY_SETTINGS },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_HUD,
	    "FED_HUD",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_DISPLAY_SETTINGS },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_SUBTITLES,
	    "FED_SUB",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_DISPLAY_SETTINGS },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_CFO_DYNAMIC,
	    "FET_DEF",
	    { new CCFODynamic(nullptr, nullptr, nullptr, nullptr, RestoreDefDisplay) },
	    320,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_GOBACK,
	    "FEDS_TB",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    320,
	    0,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_LANGUAGE_SETTINGS = 5
	{
	    "FEH_LAN",
	    MENUPAGE_OPTIONS,
	    nullptr,
	    nullptr,
	    MENUACTION_LANG_ENG,
	    "FEL_ENG",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_LANGUAGE_SETTINGS },
	    320,
	    132,
	    MENUALIGN_CENTER,
	    MENUACTION_LANG_FRE,
	    "FEL_FRE",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_LANGUAGE_SETTINGS },
	    0,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_LANG_GER,
	    "FEL_GER",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_LANGUAGE_SETTINGS },
	    0,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_LANG_ITA,
	    "FEL_ITA",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_LANGUAGE_SETTINGS },
	    0,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_LANG_SPA,
	    "FEL_SPA",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_LANGUAGE_SETTINGS },
	    0,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_GOBACK,
	    "FEDS_TB",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    0,
	    0,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_MAP = 6
	{
	    "FEH_MAP",
	    MENUPAGE_NONE,
	    nullptr,
	    nullptr,
	    MENUACTION_GOBACK,
	    "FEDS_TB",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    70,
	    380,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_NEW_GAME_RELOAD = 7
	{
	    "FES_NGA",
	    MENUPAGE_NEW_GAME,
	    nullptr,
	    nullptr,
	    MENUACTION_LABEL,
	    "FESZ_QR",
	    { nullptr, SAVESLOT_NONE, 0 },
	    0,
	    0,
	    0,
	    MENUACTION_NO,
	    "FEM_NO",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NEW_GAME },
	    320,
	    200,
	    MENUALIGN_CENTER,
	    MENUACTION_NEWGAME,
	    "FEM_YES",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NEW_GAME_RELOAD },
	    320,
	    225,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_CHOOSE_LOAD_SLOT = 8
	{
	    "FET_LG",
	    MENUPAGE_NEW_GAME,
	    nullptr,
	    nullptr,
	    MENUACTION_CHECKSAVE,
	    "FEM_SL1",
	    { nullptr, SAVESLOT_1, 0 },
	    40,
	    90,
	    MENUALIGN_LEFT,
	    MENUACTION_CHECKSAVE,
	    "FEM_SL2",
	    { nullptr, SAVESLOT_2, 0 },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_CHECKSAVE,
	    "FEM_SL3",
	    { nullptr, SAVESLOT_3, 0 },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_CHECKSAVE,
	    "FEM_SL4",
	    { nullptr, SAVESLOT_4, 0 },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_CHECKSAVE,
	    "FEM_SL5",
	    { nullptr, SAVESLOT_5, 0 },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_CHECKSAVE,
	    "FEM_SL6",
	    { nullptr, SAVESLOT_6, 0 },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_CHECKSAVE,
	    "FEM_SL7",
	    { nullptr, SAVESLOT_7, 0 },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_CHECKSAVE,
	    "FEM_SL8",
	    { nullptr, SAVESLOT_8, 0 },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_GOBACK,
	    "FEDS_TB",
	    { nullptr, SAVESLOT_NONE, 0 },
	    320,
	    345,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_CHOOSE_DELETE_SLOT = 9
	{
	    "FES_DEL",
	    MENUPAGE_NEW_GAME,
	    nullptr,
	    nullptr,
	    MENUACTION_CHECKSAVE,
	    "FEM_SL1",
	    { nullptr, SAVESLOT_1, 0 },
	    40,
	    90,
	    MENUALIGN_LEFT,
	    MENUACTION_CHECKSAVE,
	    "FEM_SL2",
	    { nullptr, SAVESLOT_2, 0 },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_CHECKSAVE,
	    "FEM_SL3",
	    { nullptr, SAVESLOT_3, 0 },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_CHECKSAVE,
	    "FEM_SL4",
	    { nullptr, SAVESLOT_4, 0 },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_CHECKSAVE,
	    "FEM_SL5",
	    { nullptr, SAVESLOT_5, 0 },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_CHECKSAVE,
	    "FEM_SL6",
	    { nullptr, SAVESLOT_6, 0 },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_CHECKSAVE,
	    "FEM_SL7",
	    { nullptr, SAVESLOT_7, 0 },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_CHECKSAVE,
	    "FEM_SL8",
	    { nullptr, SAVESLOT_8, 0 },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_GOBACK,
	    "FEDS_TB",
	    { nullptr, SAVESLOT_NONE, 0 },
	    320,
	    345,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_LOAD_SLOT_CONFIRM = 10
	{
	    "FET_LG",
	    MENUPAGE_CHOOSE_LOAD_SLOT,
	    nullptr,
	    nullptr,
	    MENUACTION_LABEL,
	    "FESZ_QL",
	    { nullptr, SAVESLOT_NONE, 0 },
	    0,
	    0,
	    0,
	    MENUACTION_NO,
	    "FEM_NO",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CHOOSE_LOAD_SLOT },
	    320,
	    200,
	    MENUALIGN_CENTER,
	    MENUACTION_YES,
	    "FEM_YES",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_LOADING_IN_PROGRESS },
	    320,
	    225,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_DELETE_SLOT_CONFIRM = 11
	{
	    "FES_DEL",
	    MENUPAGE_CHOOSE_DELETE_SLOT,
	    nullptr,
	    nullptr,
	    MENUACTION_LABEL,
	    "FESZ_QD",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    0,
	    0,
	    0,
	    MENUACTION_NO,
	    "FEM_NO",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CHOOSE_DELETE_SLOT },
	    320,
	    200,
	    MENUALIGN_CENTER,
	    MENUACTION_YES,
	    "FEM_YES",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_DELETING_IN_PROGRESS },
	    320,
	    225,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_LOADING_IN_PROGRESS = 12
	{
	    "FET_LG",
	    MENUPAGE_CHOOSE_LOAD_SLOT,
	    nullptr,
	    nullptr,
	},

	// MENUPAGE_DELETING_IN_PROGRESS = 13
	{
	    "FES_DEL",
	    MENUPAGE_CHOOSE_DELETE_SLOT,
	    nullptr,
	    nullptr,
	},

	// MENUPAGE_DELETE_SUCCESSFUL = 14
	{
	    "FES_DEL",
	    MENUPAGE_NEW_GAME,
	    nullptr,
	    nullptr,
	    MENUACTION_LABEL,
	    "FES_DSC",
	    { nullptr, SAVESLOT_NONE, 0 },
	    0,
	    0,
	    0,
	    MENUACTION_CHANGEMENU,
	    "FEM_OK",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NEW_GAME },
	    320,
	    225,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_CHOOSE_SAVE_SLOT = 15
	{
	    "FET_SG",
	    MENUPAGE_DISABLED,
	    nullptr,
	    nullptr,
	    MENUACTION_SAVEGAME,
	    "FEM_SL1",
	    { nullptr, SAVESLOT_1, MENUPAGE_SAVE_OVERWRITE_CONFIRM },
	    40,
	    90,
	    MENUALIGN_LEFT,
	    MENUACTION_SAVEGAME,
	    "FEM_SL2",
	    { nullptr, SAVESLOT_2, MENUPAGE_SAVE_OVERWRITE_CONFIRM },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_SAVEGAME,
	    "FEM_SL3",
	    { nullptr, SAVESLOT_3, MENUPAGE_SAVE_OVERWRITE_CONFIRM },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_SAVEGAME,
	    "FEM_SL4",
	    { nullptr, SAVESLOT_4, MENUPAGE_SAVE_OVERWRITE_CONFIRM },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_SAVEGAME,
	    "FEM_SL5",
	    { nullptr, SAVESLOT_5, MENUPAGE_SAVE_OVERWRITE_CONFIRM },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_SAVEGAME,
	    "FEM_SL6",
	    { nullptr, SAVESLOT_6, MENUPAGE_SAVE_OVERWRITE_CONFIRM },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_SAVEGAME,
	    "FEM_SL7",
	    { nullptr, SAVESLOT_7, MENUPAGE_SAVE_OVERWRITE_CONFIRM },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_SAVEGAME,
	    "FEM_SL8",
	    { nullptr, SAVESLOT_8, MENUPAGE_SAVE_OVERWRITE_CONFIRM },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_RESUME_FROM_SAVEZONE,
	    "FESZ_CA",
	    { nullptr, SAVESLOT_NONE, 0 },
	    320,
	    345,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_SAVE_OVERWRITE_CONFIRM = 16
	{
	    "FET_SG",
	    MENUPAGE_CHOOSE_SAVE_SLOT,
	    nullptr,
	    nullptr,
	    MENUACTION_LABEL,
	    "FESZ_QZ",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    0,
	    0,
	    0,
	    MENUACTION_NO,
	    "FEM_NO",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CHOOSE_SAVE_SLOT },
	    320,
	    200,
	    MENUALIGN_CENTER,
	    MENUACTION_YES,
	    "FEM_YES",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_SAVING_IN_PROGRESS },
	    320,
	    225,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_SAVING_IN_PROGRESS = 17
	{
	    "FET_SG",
	    MENUPAGE_CHOOSE_SAVE_SLOT,
	    nullptr,
	    nullptr,
	},

	// MENUPAGE_SAVE_SUCCESSFUL = 18
	{
	    "FET_SG",
	    MENUPAGE_CHOOSE_SAVE_SLOT,
	    nullptr,
	    nullptr,
	    MENUACTION_LABEL,
	    "FES_SSC",
	    { nullptr, SAVESLOT_LABEL, MENUPAGE_NONE },
	    0,
	    0,
	    0,
	    MENUACTION_RESUME_FROM_SAVEZONE,
	    "FEM_OK",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CHOOSE_SAVE_SLOT },
	    320,
	    225,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_SAVE_CUSTOM_WARNING = 19
	{
	    "FET_SG",
	    MENUPAGE_NONE,
	    nullptr,
	    nullptr,
	    MENUACTION_LABEL,
	    "",
	    { nullptr, SAVESLOT_NONE, 0 },
	    0,
	    0,
	    0,
	    MENUACTION_CHANGEMENU,
	    "FEM_OK",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CHOOSE_SAVE_SLOT },
	    320,
	    225,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_SAVE_CHEAT_WARNING = 20
	{
	    "FET_SG",
	    MENUPAGE_NEW_GAME,
	    nullptr,
	    nullptr,
	    MENUACTION_LABEL,
	    "FES_CHE",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    0,
	    0,
	    0,
	    MENUACTION_CHANGEMENU,
	    "FEM_OK",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CHOOSE_SAVE_SLOT },
	    320,
	    225,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_SKIN_SELECT = 21
	{
	    "FET_PS",
	    MENUPAGE_OPTIONS,
	    nullptr,
	    nullptr,
	    MENUACTION_GOBACK,
	    "FEDS_TB",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_OPTIONS },
	    0,
	    0,
	    0,
	},

	// MENUPAGE_SAVE_UNUSED = 22
	{
	    "FET_SG",
	    MENUPAGE_NEW_GAME,
	    nullptr,
	    nullptr,
	    MENUACTION_LABEL,
	    "FED_LWR",
	    { nullptr, SAVESLOT_NONE, 0 },
	    0,
	    0,
	    0,
	    MENUACTION_CHANGEMENU,
	    "FEC_OKK",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CHOOSE_SAVE_SLOT },
	    0,
	    0,
	    0,
	},

	// MENUPAGE_SAVE_FAILED = 23
	{
	    "FET_SG",
	    MENUPAGE_CHOOSE_SAVE_SLOT,
	    nullptr,
	    nullptr,
	    MENUACTION_LABEL,
	    "FEC_SVU",
	    { nullptr, SAVESLOT_NONE, 0 },
	    0,
	    0,
	    0,
	    MENUACTION_CHANGEMENU,
	    "FEC_OKK",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CHOOSE_SAVE_SLOT },
	    0,
	    0,
	    0,
	},

	// MENUPAGE_SAVE_FAILED_2 = 24
	{
	    "FET_LG",
	    MENUPAGE_CHOOSE_SAVE_SLOT,
	    nullptr,
	    nullptr,
	    MENUACTION_LABEL,
	    "FEC_SVU",
	    { nullptr, SAVESLOT_NONE, 0 },
	    0,
	    0,
	    0,
	},

	// MENUPAGE_LOAD_FAILED = 25
	{
	    "FET_LG",
	    MENUPAGE_NEW_GAME,
	    nullptr,
	    nullptr,
	    MENUACTION_LABEL,
	    "FEC_LUN",
	    { nullptr, SAVESLOT_NONE, 0 },
	    0,
	    0,
	    0,
	    MENUACTION_GOBACK,
	    "FEDS_TB",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NEW_GAME },
	    0,
	    0,
	    0,
	},

	// MENUPAGE_CONTROLLER_PC = 26
	{
	    "FET_CTL",
	    MENUPAGE_OPTIONS,
	    new CCustomScreenLayout({ 0, 0, MENU_DEFAULT_LINE_HEIGHT, false, false, 150 }),
	    nullptr,
	    MENUACTION_CTRLMETHOD,
	    "FET_STI",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CONTROLLER_PC },
	    320,
	    150,
	    MENUALIGN_CENTER,
	    MENUACTION_KEYBOARDCTRLS,
	    "FEC_RED",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_KEYBOARD_CONTROLS },
	    0,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_CHANGEMENU,
	    "FEC_JOD",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_DETECT_JOYSTICK },
	    0,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_CHANGEMENU,
	    "FEC_MOU",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_MOUSE_CONTROLS },
	    0,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_RESTOREDEF,
	    "FET_DEF",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CONTROLLER_PC },
	    320,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_GOBACK,
	    "FEDS_TB",
	    { nullptr, SAVESLOT_NONE, 0 },
	    320,
	    0,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_OPTIONS = 27
	{
	    "FET_OPT",
	    MENUPAGE_NONE,
	    nullptr,
	    nullptr,
	    MENUACTION_CHANGEMENU,
	    "FEO_CON",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CONTROLLER_PC },
	    320,
	    132,
	    MENUALIGN_CENTER,
	    MENUACTION_LOADRADIO,
	    "FEO_AUD",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_SOUND_SETTINGS },
	    0,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_CHANGEMENU,
	    "FEO_DIS",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_DISPLAY_SETTINGS },
	    0,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_CHANGEMENU,
	    "FET_GFX",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_GRAPHICS_SETTINGS },
	    0,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_CHANGEMENU,
	    "FEO_LAN",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_LANGUAGE_SETTINGS },
	    0,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_PLAYERSETUP,
	    "FET_PS",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_SKIN_SELECT },
	    0,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_GOBACK,
	    "FEDS_TB",
	    { nullptr, SAVESLOT_NONE, 0 },
	    0,
	    0,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_EXIT = 28
	{
	    "FET_QG",
	    MENUPAGE_NONE,
	    nullptr,
	    nullptr,
	    MENUACTION_LABEL,
	    "FEQ_SRE",
	    { nullptr, SAVESLOT_NONE, 0 },
	    0,
	    0,
	    0,
	    MENUACTION_DONTCANCEL,
	    "FEM_NO",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    320,
	    200,
	    MENUALIGN_CENTER,
	    MENUACTION_CANCELGAME,
	    "FEM_YES",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    320,
	    225,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_START_MENU = 29
	{
	    "FEM_MM",
	    MENUPAGE_DISABLED,
	    nullptr,
	    nullptr,
	    MENUACTION_CHANGEMENU,
	    "FEP_STG",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NEW_GAME },
	    320,
	    170,
	    MENUALIGN_CENTER,
	    MENUACTION_CHANGEMENU,
	    "FEP_OPT",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_OPTIONS },
	    0,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_CHANGEMENU,
	    "FEP_QUI",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_EXIT },
	    0,
	    0,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_KEYBOARD_CONTROLS = 30
	{
	    "FET_STI",
	    MENUPAGE_CONTROLLER_PC,
	    nullptr,
	    nullptr,
	},

	// MENUPAGE_MOUSE_CONTROLS = 31
	{
	    "FEC_MOU",
	    MENUPAGE_CONTROLLER_PC,
	    nullptr,
	    nullptr,
	    MENUACTION_MOUSESENS,
	    "FEC_MSH",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_MOUSE_CONTROLS },
	    40,
	    170,
	    MENUALIGN_LEFT,
	    MENUACTION_INVVERT,
	    "FEC_IVV",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_MOUSE_CONTROLS },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    INVERT_PAD_SELECTOR MENUACTION_MOUSESTEER,
	    "FET_MST",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_MOUSE_CONTROLS },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_GOBACK,
	    "FEDS_TB",
	    { nullptr, SAVESLOT_NONE, 0 },
	    320,
	    0,
	    MENUALIGN_CENTER,
	    //MENUACTION_GOBACK,		"FEDS_TB",	{nullptr, SAVESLOT_NONE, 0}, 320, 260, MENUALIGN_CENTER, // original y
	},

	// MENUPAGE_PAUSE_MENU = 32
	{
	    "FET_PAU",
	    MENUPAGE_DISABLED,
	    nullptr,
	    nullptr,
	    MENUACTION_RESUME,
	    "FEP_RES",
	    { nullptr, SAVESLOT_NONE, 0 },
	    320,
	    120,
	    MENUALIGN_CENTER,
	    MENUACTION_CHANGEMENU,
	    "FEH_SGA",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NEW_GAME },
	    0,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_CHANGEMENU,
	    "FEH_MAP",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_MAP },
	    0,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_CHANGEMENU,
	    "FEP_STA",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_STATS },
	    0,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_CHANGEMENU,
	    "FEH_BRI",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_BRIEFS },
	    0,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_CHANGEMENU,
	    "FET_OPT",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_OPTIONS },
	    0,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_CHANGEMENU,
	    "FEP_QUI",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_EXIT },
	    0,
	    0,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_NONE = 33
	{
	    "",
	    0,
	    nullptr,
	    nullptr,
	},

	// MENUPAGE_DEBUG_MENU = 18
	{
	    "FED_DBG",
	    MENUPAGE_NONE,
	    nullptr,
	    nullptr,
	    MENUACTION_RELOADIDE,
	    "FED_RID",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    0,
	    0,
	    0,
	    MENUACTION_SETDBGFLAG,
	    "FED_DFL",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    0,
	    0,
	    0,
	    MENUACTION_SWITCHBIGWHITEDEBUGLIGHT,
	    "FED_DLS",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    0,
	    0,
	    0,
	    MENUACTION_COLLISIONPOLYS,
	    "FED_SCP",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    0,
	    0,
	    0,
	    MENUACTION_GOBACK,
	    "FEDS_TB",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    0,
	    0,
	    0,
	},

	// MENUPAGE_CONTROLLER_PC_OLD1 = 36
	{
	    "FET_CTL",
	    MENUPAGE_CONTROLLER_PC,
	    nullptr,
	    nullptr,
	    MENUACTION_GETKEY,
	    "FEC_PLB",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CONTROLLER_PC_OLD1 },
	    0,
	    0,
	    0,
	    MENUACTION_GETKEY,
	    "FEC_CWL",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CONTROLLER_PC_OLD1 },
	    0,
	    0,
	    0,
	    MENUACTION_GETKEY,
	    "FEC_CWR",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CONTROLLER_PC_OLD1 },
	    0,
	    0,
	    0,
	    MENUACTION_GETKEY,
	    "FEC_LKT",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CONTROLLER_PC_OLD1 },
	    0,
	    0,
	    0,
	    MENUACTION_GETKEY,
	    "FEC_PJP",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CONTROLLER_PC_OLD1 },
	    0,
	    0,
	    0,
	    MENUACTION_GETKEY,
	    "FEC_PSP",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CONTROLLER_PC_OLD1 },
	    0,
	    0,
	    0,
	    MENUACTION_GETKEY,
	    "FEC_TLF",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CONTROLLER_PC_OLD1 },
	    0,
	    0,
	    0,
	    MENUACTION_GETKEY,
	    "FEC_TRG",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CONTROLLER_PC_OLD1 },
	    0,
	    0,
	    0,
	    MENUACTION_GETKEY,
	    "FEC_CCM",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CONTROLLER_PC_OLD1 },
	    0,
	    0,
	    0,
	    MENUACTION_GOBACK,
	    "FEDS_TB",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    0,
	    0,
	    0,
	},

	// MENUPAGE_CONTROLLER_PC_OLD2 = 37
	{
	    "FET_CTL",
	    MENUPAGE_CONTROLLER_PC,
	    nullptr,
	    nullptr,

	},

	// MENUPAGE_CONTROLLER_PC_OLD3 = 38
	{
	    "FET_CTL",
	    MENUPAGE_CONTROLLER_PC,
	    nullptr,
	    nullptr,
	    MENUACTION_GETKEY,
	    "FEC_LUP",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CONTROLLER_PC_OLD3 },
	    0,
	    0,
	    0,
	    MENUACTION_GETKEY,
	    "FEC_LDN",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CONTROLLER_PC_OLD3 },
	    0,
	    0,
	    0,
	    MENUACTION_GETKEY,
	    "FEC_SMS",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CONTROLLER_PC_OLD3 },
	    0,
	    0,
	    0,
	    MENUACTION_SHOWHEADBOB,
	    "FEC_GSL",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CONTROLLER_PC_OLD3 },
	    0,
	    0,
	    0,
	    MENUACTION_GOBACK,
	    "FEDS_TB",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    0,
	    0,
	    0,
	},

	// MENUPAGE_CONTROLLER_PC_OLD4 = 39
	{
	    "FET_CTL",
	    MENUPAGE_CONTROLLER_PC,
	    nullptr,
	    nullptr,

	},

	// MENUPAGE_CONTROLLER_DEBUG = 40
	{
	    "FEC_DBG",
	    MENUPAGE_CONTROLLER_PC,
	    nullptr,
	    nullptr,
	    MENUACTION_GETKEY,
	    "FEC_TGD",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CONTROLLER_DEBUG },
	    0,
	    0,
	    0,
	    MENUACTION_GETKEY,
	    "FEC_TDO",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CONTROLLER_DEBUG },
	    0,
	    0,
	    0,
	    MENUACTION_GETKEY,
	    "FEC_TSS",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CONTROLLER_DEBUG },
	    0,
	    0,
	    0,
	    MENUACTION_GETKEY,
	    "FEC_SMS",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_CONTROLLER_DEBUG },
	    0,
	    0,
	    0,
	    MENUACTION_GOBACK,
	    "FEDS_TB",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    0,
	    0,
	    0,
	},

	// MENUPAGE_GRAPHICS_SETTINGS
	{
	    "FET_GFX",
	    MENUPAGE_OPTIONS,
	    new CCustomScreenLayout({ 40, 78, 25, true, true }),
	    GraphicsGoBack,

	    MENUACTION_SCREENRES,
	    "FED_RES",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_GRAPHICS_SETTINGS },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_WIDESCREEN,
	    "FED_WIS",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_GRAPHICS_SETTINGS },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    VIDEOMODE_SELECTOR MENUACTION_FRAMESYNC,
	    "FEM_VSC",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_GRAPHICS_SETTINGS },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MENUACTION_FRAMELIMIT,
	    "FEM_FRM",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_GRAPHICS_SETTINGS },
	    0,
	    0,
	    MENUALIGN_LEFT,
	    MULTISAMPLING_SELECTOR ISLAND_LOADING_SELECTOR DUALPASS_SELECTOR POSTFX_SELECTORS
	        // re3.cpp inserts here pipeline selectors if neo/neo.txd exists and EXTENDED_PIPELINES defined
	        MENUACTION_CFO_DYNAMIC,
	    "FET_DEF",
	    { new CCFODynamic(nullptr, nullptr, nullptr, nullptr, RestoreDefGraphics) },
	    320,
	    0,
	    MENUALIGN_CENTER,
	    MENUACTION_GOBACK,
	    "FEDS_TB",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    320,
	    0,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_DETECT_JOYSTICK
	{
	    "FEC_JOD",
	    MENUPAGE_CONTROLLER_PC,
	    new CCustomScreenLayout({ 0, 0, 0, false, false, 30 }),
	    DetectJoystickGoBack,
	    MENUACTION_LABEL,
	    "FEC_JPR",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    0,
	    0,
	    0,
	    MENUACTION_CFO_DYNAMIC,
	    "FEC_JDE",
	    { new CCFODynamic(nullptr, nullptr, nullptr, DetectJoystickDraw, nullptr) },
	    80,
	    200,
	    MENUALIGN_LEFT,
	    MENUACTION_GOBACK,
	    "FEDS_TB",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    320,
	    225,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_MISSION_RETRY = 57 on mobile

	{
	    "M_FAIL",
	    MENUPAGE_DISABLED,
	    nullptr,
	    nullptr,
	    MENUACTION_LABEL,
	    "FESZ_RM",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    0,
	    0,
	    0,
	    MENUACTION_CHANGEMENU,
	    "FEM_YES",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_LOADING_IN_PROGRESS },
	    320,
	    200,
	    MENUALIGN_CENTER,
	    MENUACTION_REJECT_RETRY,
	    "FEM_NO",
	    { nullptr, SAVESLOT_NONE, MENUPAGE_NONE },
	    320,
	    225,
	    MENUALIGN_CENTER,
	},

	// MENUPAGE_OUTRO = 34
	{
	    "",
	    0,
	    nullptr,
	    nullptr,
	},
};
