#include "common.h"

#include "General.h"
#include "Vehicle.h"
#include "DamageManager.h"

float G_aComponentDamage[] = { 2.5f, 1.25f, 3.2f, 1.4f, 2.5f, 2.8f, 0.5f };

CDamageManager::CDamageManager()
{
	ResetDamageStatus();
	m_fWheelDamageEffect = 0.5f;
	field_18 = 1;
}

void CDamageManager::ResetDamageStatus()
{
	int i;
	m_fWheelDamageEffect = 0.0f;
	m_engineStatus = 0;
	for (i = 0; i < ARRAY_SIZE(m_wheelStatus); i++)
		m_wheelStatus[i] = 0;
	for (i = 0; i < ARRAY_SIZE(m_doorStatus); i++)
		m_doorStatus[i] = 0;
	m_lightStatus = 0;
	m_panelStatus = 0;
}

void CDamageManager::FuckCarCompletely()
{
	int i;

	m_wheelStatus[0] = WHEEL_STATUS_MISSING;
	// wheels 1-3 not reset?

	for (i = 0; i < ARRAY_SIZE(m_doorStatus); i++)
		m_doorStatus[i] = DOOR_STATUS_MISSING;

	for (i = 0; i < 3; i++)
	{
		ProgressPanelDamage(VEHBUMPER_FRONT);
		ProgressPanelDamage(VEHBUMPER_REAR);
	}
	// Why set to no damage?
	SetEngineStatus(250);
}

bool CDamageManager::ApplyDamage(tComponent component, float damage, float unused)
{
	tComponentGroup group;
	uint8_t subComp;

	GetComponentGroup(component, &group, &subComp);
	damage *= G_aComponentDamage[group];
	if (component == COMPONENT_PANEL_WINDSCREEN)
		damage *= 0.6f;
	if (damage > 150.0f)
	{
		switch (group)
		{
			case COMPGROUP_WHEEL:
				ProgressWheelDamage(subComp);
				break;
			case COMPGROUP_DOOR:
			case COMPGROUP_BOOT:
				ProgressDoorDamage(subComp);
				break;
			case COMPGROUP_BONNET:
				if (damage > 220.0f)
					ProgressEngineDamage();
				ProgressDoorDamage(subComp);
				break;
			case COMPGROUP_PANEL:
				// so windscreen is a light?
				SetLightStatus((eLights)subComp, 1);
				// fall through
			case COMPGROUP_BUMPER:
				if (damage > 220.0f &&
				    (component == COMPONENT_PANEL_FRONT_LEFT || component == COMPONENT_PANEL_FRONT_RIGHT || component == COMPONENT_PANEL_WINDSCREEN))
					ProgressEngineDamage();
				ProgressPanelDamage(subComp);
				break;
			default:
				break;
		}
		return true;
	}
	return false;
}

bool CDamageManager::GetComponentGroup(tComponent component, tComponentGroup* componentGroup, uint8_t* subComp)
{
	*subComp = -2; // ??

	// This is done very strangely in the game, maybe an optimized switch?
	if (component >= COMPONENT_PANEL_FRONT_LEFT)
	{
		if (component >= COMPONENT_BUMPER_FRONT)
			*componentGroup = COMPGROUP_BUMPER;
		else
			*componentGroup = COMPGROUP_PANEL;
		*subComp = component - COMPONENT_PANEL_FRONT_LEFT;
		return true;
	}
	else if (component >= COMPONENT_DOOR_BONNET)
	{
		if (component == COMPONENT_DOOR_BONNET)
			*componentGroup = COMPGROUP_BONNET;
		else if (component == COMPONENT_DOOR_BOOT)
			*componentGroup = COMPGROUP_BOOT;
		else
			*componentGroup = COMPGROUP_DOOR;
		*subComp = component - COMPONENT_DOOR_BONNET;
		return true;
	}
	else if (component >= COMPONENT_WHEEL_FRONT_LEFT)
	{
		*componentGroup = COMPGROUP_WHEEL;
		*subComp = component - COMPONENT_WHEEL_FRONT_LEFT;
		return true;
	}
	else if (component >= COMPONENT_DEFAULT)
	{
		*componentGroup = COMPGROUP_DEFAULT;
		*subComp = COMPONENT_DEFAULT;
		return true;
	}
	else
		return false;
}

void CDamageManager::SetDoorStatus(int32_t door, uint32_t status)
{
	m_doorStatus[door] = status;
}

int32_t CDamageManager::GetDoorStatus(int32_t door)
{
	return m_doorStatus[door];
}

bool CDamageManager::ProgressDoorDamage(uint8_t door)
{
	int status = GetDoorStatus(door);
	if (status == PANEL_STATUS_MISSING)
		return false;
	SetDoorStatus(door, status + 1);
	return true;
}

void CDamageManager::SetPanelStatus(int32_t panel, uint32_t status)
{
	m_panelStatus = dpb(status, panel * 4, 4, m_panelStatus);
}

int32_t CDamageManager::GetPanelStatus(int32_t panel)
{
	return ldb(panel * 4, 4, m_panelStatus);
}

bool CDamageManager::ProgressPanelDamage(uint8_t panel)
{
	int status = GetPanelStatus(panel);
	if (status == DOOR_STATUS_MISSING)
		return false;
	SetPanelStatus(panel, status + 1);
	return true;
}

void CDamageManager::SetLightStatus(eLights light, uint32_t status)
{
	m_lightStatus = dpb(status, light * 2, 2, m_lightStatus);
}

int32_t CDamageManager::GetLightStatus(eLights light)
{
	return ldb(light * 2, 2, m_lightStatus);
}

void CDamageManager::SetWheelStatus(int32_t wheel, uint32_t status)
{
	m_wheelStatus[wheel] = status;
}

int32_t CDamageManager::GetWheelStatus(int32_t wheel)
{
	return m_wheelStatus[wheel];
}

bool CDamageManager::ProgressWheelDamage(uint8_t wheel)
{
	int status = GetWheelStatus(wheel);
	if (status == WHEEL_STATUS_MISSING)
		return false;
	SetWheelStatus(wheel, status + 1);
	return true;
}

void CDamageManager::SetEngineStatus(uint32_t status)
{
	if (status > 250)
		m_engineStatus = 250;
	else
		m_engineStatus = status;
}

int32_t CDamageManager::GetEngineStatus()
{
	return m_engineStatus;
}

bool CDamageManager::ProgressEngineDamage()
{
	// gone in VC
	return false;
}
