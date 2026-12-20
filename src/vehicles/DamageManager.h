#pragma once

#include "common.h"

// TODO: move some of this into Vehicle.h

enum eEngineStatus
{
	ENGINE_STATUS_STEAM1 = 100,
	ENGINE_STATUS_STEAM2 = 150,
	ENGINE_STATUS_SMOKE = 200,
	ENGINE_STATUS_ON_FIRE = 225
};

enum eDoorStatus
{
	DOOR_STATUS_OK,
	DOOR_STATUS_SMASHED,
	DOOR_STATUS_SWINGING,
	DOOR_STATUS_MISSING
};

enum ePanelStatus
{
	PANEL_STATUS_OK,
	PANEL_STATUS_SMASHED1,
	PANEL_STATUS_SMASHED2,
	PANEL_STATUS_MISSING,
};

enum eWheelStatus
{
	WHEEL_STATUS_OK,
	WHEEL_STATUS_BURST,
	WHEEL_STATUS_MISSING
};

enum eLightStatus
{
	LIGHT_STATUS_OK,
	LIGHT_STATUS_BROKEN
};

enum tComponent
{
	COMPONENT_DEFAULT,
	COMPONENT_WHEEL_FRONT_LEFT,
	COMPONENT_WHEEL_FRONT_RIGHT,
	COMPONENT_WHEEL_REAR_LEFT,
	COMPONENT_WHEEL_REAR_RIGHT,
	COMPONENT_DOOR_BONNET,
	COMPONENT_DOOR_BOOT,
	COMPONENT_DOOR_FRONT_LEFT,
	COMPONENT_DOOR_FRONT_RIGHT,
	COMPONENT_DOOR_REAR_LEFT,
	COMPONENT_DOOR_REAR_RIGHT,
	COMPONENT_PANEL_FRONT_LEFT,
	COMPONENT_PANEL_FRONT_RIGHT,
	COMPONENT_PANEL_REAR_LEFT,
	COMPONENT_PANEL_REAR_RIGHT,
	COMPONENT_PANEL_WINDSCREEN,
	COMPONENT_BUMPER_FRONT,
	COMPONENT_BUMPER_REAR,
};

enum tComponentGroup
{
	COMPGROUP_BUMPER,
	COMPGROUP_WHEEL,
	COMPGROUP_DOOR,
	COMPGROUP_BONNET,
	COMPGROUP_BOOT,
	COMPGROUP_PANEL,
	COMPGROUP_DEFAULT,
};

enum eLights;

class CDamageManager
{
public:
	float m_fWheelDamageEffect;
	uint8_t m_engineStatus;
	uint8_t m_wheelStatus[4];
	uint8_t m_doorStatus[6];
	uint32_t m_lightStatus;
	uint32_t m_panelStatus;
	uint8_t field_18;

	CDamageManager();

	void ResetDamageStatus();
	void FuckCarCompletely();
	bool ApplyDamage(tComponent component, float damage, float unused);
	bool GetComponentGroup(tComponent component, tComponentGroup* componentGroup, uint8_t* foo);

	void SetDoorStatus(int32_t door, uint32_t status);
	int32_t GetDoorStatus(int32_t door);
	bool ProgressDoorDamage(uint8_t door);
	void SetPanelStatus(int32_t panel, uint32_t status);
	int32_t GetPanelStatus(int32_t panel);
	bool ProgressPanelDamage(uint8_t panel);
	// needed for CReplay
	static int32_t GetPanelStatus(uint32_t panelstatus, int32_t panel) { return ldb(panel * 4, 4, panelstatus); }
	void SetLightStatus(eLights light, uint32_t status);
	int32_t GetLightStatus(eLights light);
	void SetWheelStatus(int32_t wheel, uint32_t status);
	int32_t GetWheelStatus(int32_t wheel);
	bool ProgressWheelDamage(uint8_t wheel);
	void SetEngineStatus(uint32_t status);
	int32_t GetEngineStatus();
	bool ProgressEngineDamage();
};
VALIDATE_SIZE(CDamageManager, 0x1C);
