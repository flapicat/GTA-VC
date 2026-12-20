#pragma once

class CEntity;
class CVehicle;

enum
{
	PED_LIGHTS_WALK,
	PED_LIGHTS_WALK_BLINK,
	PED_LIGHTS_DONT_WALK,

	CAR_LIGHTS_GREEN = 0,
	CAR_LIGHTS_YELLOW,
	CAR_LIGHTS_RED,
	CAR_LIGHTS_NONE
};

class CTrafficLights
{
public:
	static bool bGreenLightsCheat;

	static void DisplayActualLight(CEntity* ent);
	static void ScanForLightsOnMap();
	static int FindTrafficLightType(CEntity* light);
	static uint8_t LightForPeds();
	static uint8_t LightForCars1();
	static uint8_t LightForCars2();
	static uint8_t LightForCars1_Visual();
	static uint8_t LightForCars2_Visual();
	static bool ShouldCarStopForLight(CVehicle*, bool);
	static bool ShouldCarStopForBridge(CVehicle*);
};
