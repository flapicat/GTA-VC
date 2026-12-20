#pragma once
enum
{
	WEATHER_RANDOM = -1,
	WEATHER_SUNNY = 0,
	WEATHER_CLOUDY,
	WEATHER_RAINY,
	WEATHER_FOGGY,
	WEATHER_EXTRA_SUNNY,
	WEATHER_HURRICANE,
	WEATHER_TOTAL,

	WEATHER_EXTRACOLOURS = 6
};

class CWeather
{
public:
	static int32_t SoundHandle;

	static int32_t WeatherTypeInList;
	static int16_t OldWeatherType;
	static int16_t NewWeatherType;
	static int16_t ForcedWeatherType;

	static bool LightningFlash;
	static bool LightningBurst;
	static uint32_t LightningStart;
	static uint32_t LightningFlashLastChange;
	static uint32_t WhenToPlayLightningSound;
	static uint32_t LightningDuration;
	static int32_t StreamAfterRainTimer;

	static float ExtraSunnyness;
	static float Foggyness;
	static float CloudCoverage;
	static float Wind;
	static float Rain;
	static float InterpolationValue;
	static float WetRoads;
	static float Rainbow;
	static float SunGlare;
	static float WindClipped;
	static float TrafficLightBrightness;

	static bool bScriptsForceRain;

	static void RenderRainStreaks();
	static void Update();
	static void Init();

	static void ReleaseWeather();
	static void ForceWeather(int16_t);
	static void ForceWeatherNow(int16_t);
	static void AddSplashesDuringHurricane();
	static void AddStreamAfterRain();
	static void AddRain();
	static void AddHeatHaze();
	static void AddBeastie();

	static void ForceHurricaneWeather();
};

enum
{
	NUM_RAIN_STREAKS = 35
};

struct tRainStreak
{
	CVector position;
	CVector direction;
	uint32_t timer;
};

extern RwTexture* gpRainDropTex;
