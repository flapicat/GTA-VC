#pragma once
#include "Sprite2d.h"

#define HELP_MSG_LENGTH 256

#define HUD_TEXT_SCALE_X 0.7f
#define HUD_TEXT_SCALE_Y 1.25f

enum eItems
{
	ITEM_NONE = -1,
	ITEM_ARMOUR = 3,
	ITEM_HEALTH = 4,
	ITEM_RADAR = 8
};

// Thanks for vague name, R*
enum DRAW_FADE_STATE
{
	HUD_WANTED_FADING = 0,
	HUD_ENERGY_FADING,
	HUD_SCORE_FADING,
	HUD_WEAPON_FADING,
};

// My name
enum eFadeOperation
{
	FADED_OUT = 0,
	START_FADE_OUT,
	FADING_IN,
	FADING_OUT,
	FADE_DISABLED = 5,
};

enum eSprites
{
	HUD_FIST,
	HUD_SITEROCKET = 41,
	HUD_RADARDISC = 50,
	HUD_SITESNIPER = 63,
	HUD_SITEM16,
	HUD_SITELASER,
	HUD_LASERDOT,
	HUD_VIEWFINDER,
	HUD_BLEEDER,
	NUM_HUD_SPRITES = 69,
};

class CHud
{
public:
	static CSprite2d Sprites[NUM_HUD_SPRITES];
	static wchar m_HelpMessage[HELP_MSG_LENGTH];
	static wchar m_LastHelpMessage[HELP_MSG_LENGTH];
	static uint32_t m_HelpMessageState;
	static uint32_t m_HelpMessageTimer;
	static int32_t m_HelpMessageFadeTimer;
	static wchar m_HelpMessageToPrint[HELP_MSG_LENGTH];
	static float m_HelpMessageDisplayTime;
	static bool m_HelpMessageDisplayForever;
	static bool m_HelpMessageQuick;
	static uint32_t m_ZoneState;
	static int32_t m_ZoneFadeTimer;
	static uint32_t m_ZoneNameTimer;
	static wchar* m_pZoneName;
	static wchar* m_pLastZoneName;
	static wchar* m_ZoneToPrint;
	static wchar* m_VehicleName;
	static wchar* m_pLastVehicleName;
	static wchar* m_pVehicleNameToPrint;
	static uint32_t m_VehicleState;
	static int32_t m_VehicleFadeTimer;
	static uint32_t m_VehicleNameTimer;
	static wchar m_Message[256];
	static wchar m_PagerMessage[256];
	static bool m_Wants_To_Draw_Hud;
	static bool m_Wants_To_Draw_3dMarkers;
	static wchar m_BigMessage[6][128];
	static int16_t m_ItemToFlash;
	static bool m_HideRadar;
	static int32_t m_ClockState;

	// These aren't really in CHud
	static float BigMessageInUse[6];
	static float BigMessageAlpha[6];
	static float BigMessageX[6];
	static float OddJob2OffTimer;
	static bool CounterOnLastFrame[NUMONSCREENCOUNTERS];
	static float OddJob2XOffset;
	static uint16_t CounterFlashTimer[NUMONSCREENCOUNTERS];
	static uint16_t OddJob2Timer;
	static bool TimerOnLastFrame;
	static int16_t OddJob2On;
	static uint16_t TimerFlashTimer;
	static int16_t PagerSoundPlayed;
	static int32_t SpriteBrightness;
	static float PagerXOffset;
	static int16_t PagerTimer;
	static int16_t PagerOn;

	static uint32_t m_WantedFadeTimer;
	static uint32_t m_WantedState;
	static uint32_t m_WantedTimer;
	static uint32_t m_EnergyLostFadeTimer;
	static uint32_t m_EnergyLostState;
	static uint32_t m_EnergyLostTimer;
	static uint32_t m_DisplayScoreFadeTimer;
	static uint32_t m_DisplayScoreState;
	static uint32_t m_DisplayScoreTimer;
	static uint32_t m_WeaponFadeTimer;
	static uint32_t m_WeaponState;
	static uint32_t m_WeaponTimer;

	static uint32_t m_LastDisplayScore;
	static uint32_t m_LastWanted;
	static uint32_t m_LastWeapon;
	static uint32_t m_LastTimeEnergyLost;

public:
	static void Draw();
	static void DrawAfterFade();
	static void GetRidOfAllHudMessages();
	static void ReloadTXD();
	static void Initialise();
	static void ReInitialise();
	static void SetBigMessage(wchar* message, uint16_t style);
	static void SetHelpMessage(wchar* message, bool quick, bool displayForever = false);
	static bool IsHelpMessageBeingDisplayed();
	static void SetMessage(wchar* message);
	static void SetPagerMessage(wchar* message);
	static void SetVehicleName(wchar* name);
	static void SetZoneName(wchar* name);
	static void Shutdown();
	static float DrawFadeState(DRAW_FADE_STATE, int);
	static void ResetWastedText();
};
