#pragma once

extern RwTexture* gpCoronaTexture[9];

struct CRegisteredCorona
{
	CVector coors;
	uint32_t id;
	uint32_t lastLOScheck;
	RwTexture* texture;
	float size;
	float someAngle;
	float drawDist;
	float nearDist;
	float heightAboveRoad;
	uint8_t red;
	uint8_t green;
	uint8_t blue;
	uint8_t alpha; // alpha when fully visible
	uint8_t fadeAlpha; // actual value used for rendering, faded
	bool registeredThisFrame;
	int8_t flareType;
	int8_t reflection;

	uint8_t LOScheck : 1;
	uint8_t offScreen : 1;
	uint8_t firstUpdate : 1;
	uint8_t drawStreak : 1;
	uint8_t sightClear : 1;
	uint8_t useNearDist : 1;
	uint8_t renderReflection : 1;

	int16_t prevX[6];
	int16_t prevY[6];
	uint8_t prevRed[6];
	uint8_t prevGreen[6];
	uint8_t prevBlue[6];
	bool hasValue[6];

	void Update();
};

VALIDATE_SIZE(CRegisteredCorona, 0x68);

class CCoronas
{
	static CRegisteredCorona aCoronas[NUMCORONAS];

public:
	enum
	{
		SUN_CORE = 1,
		SUN_CORONA
	};
	enum
	{
		TYPE_STAR,
		TYPE_NORMAL,
		TYPE_MOON,
		TYPE_REFLECT,
		TYPE_HEADLIGHT,
		TYPE_HEX,
		TYPE_CIRCLE,
		TYPE_RING,
		TYPE_STREAK,
	};
	enum
	{
		FLARE_NONE,
		FLARE_SUN,
		FLARE_HEADLIGHTS
	};
	enum
	{
		REFLECTION_OFF,
		REFLECTION_ON,
	};
	enum
	{
		LOSCHECK_OFF,
		LOSCHECK_ON,
	};
	enum
	{
		STREAK_OFF,
		STREAK_ON,
	};

	static float LightsMult;
	static float SunScreenY;
	static float SunScreenX;
	static int MoonSize;
	static bool SunBlockedByClouds;
	static int bChangeBrightnessImmediately;

	static void Init();
	static void Shutdown();
	static void Update();
	static void RegisterCorona(uint32_t id, uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha, const CVector& coors, float size, float drawDist,
	                           RwTexture* tex, int8_t flareType, uint8_t reflection, uint8_t LOScheck, uint8_t drawStreak, float someAngle,
	                           bool useNearDist = false, float nearDist = 1.5f);
	static void RegisterCorona(uint32_t id, uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha, const CVector& coors, float size, float drawDist,
	                           uint8_t type, int8_t flareType, uint8_t reflection, uint8_t LOScheck, uint8_t drawStreak, float someAngle,
	                           bool useNearDist = false, float nearDist = 1.5f);
	static void UpdateCoronaCoors(uint32_t id, const CVector& coors, float drawDist, float someAngle);
	static void Render();
	static void RenderReflections();
	static void RenderSunReflection();
	static void DoSunAndMoon();
};
