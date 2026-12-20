#pragma once

class CRegisteredPointLight
{
public:
	CVector coors;
	CVector dir;
	float radius;
	float red;
	float green;
	float blue;
	int8_t type;
	int8_t fogType;
	bool castExtraShadows;
};
VALIDATE_SIZE(CRegisteredPointLight, 0x2C);

class CPointLights
{
public:
	static int16_t NumLights;
	static CRegisteredPointLight aLights[NUMPOINTLIGHTS];
	static CVector aCachedMapReads[32];
	static float aCachedMapReadResults[32];
	static int32_t NextCachedValue;

	enum
	{
		LIGHT_POINT,
		LIGHT_DIRECTIONAL,
		LIGHT_DARKEN, // no effects at all
		// these have only fog, otherwise no difference?
		// only used by CEntity::ProcessLightsForEntity it seems
		// and there used together with fog type
		LIGHT_FOGONLY_ALWAYS,
		LIGHT_FOGONLY,
	};
	enum
	{
		FOG_NONE,
		FOG_NORMAL, // taken from Foggyness
		FOG_ALWAYS
	};

	static void Init();
	static void InitPerFrame();
	static void AddLight(uint8_t type, CVector coors, CVector dir, float radius, float red, float green, float blue, uint8_t fogType, bool castExtraShadows);
	static float GenerateLightsAffectingObject(Const CVector* objCoors);
	static void RemoveLightsAffectingObject();
	static void RenderFogEffect();
	static bool ProcessVerticalLineUsingCache(CVector coors, float* groundZ);
};
