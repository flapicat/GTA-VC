#include "common.h"

#include "GameLogic.h"
#include "Hud.h"
#include "PlayerPed.h"
#include "Replay.h"
#include "Text.h"
#include "User.h"
#include "Vehicle.h"
#include "World.h"
#include "Zones.h"

CPlaceName CUserDisplay::PlaceName;
COnscreenTimer CUserDisplay::OnscnTimer;
CPager CUserDisplay::Pager;
CCurrentVehicle CUserDisplay::CurrentVehicle;

CPlaceName::CPlaceName()
{
	Init();
}

void CPlaceName::Init()
{
	m_pZone = nullptr;
	m_pZone2 = nullptr;
	m_nAdditionalTimer = 0;
}

void CPlaceName::Process()
{
	CVector pos = CWorld::Players[CWorld::PlayerInFocus].GetPos();
	CZone* navigZone = CTheZones::FindSmallestNavigationZoneForPosition(&pos, false, true);
	CZone* defaultZone = CTheZones::FindSmallestNavigationZoneForPosition(&pos, true, false);

	if (navigZone == nullptr)
		m_pZone = nullptr;
	if (defaultZone == nullptr)
		m_pZone2 = nullptr;

	if (navigZone == m_pZone)
	{
		if (defaultZone == m_pZone2 || m_pZone != nullptr)
		{
			if (navigZone != nullptr || defaultZone != nullptr)
			{
				if (m_nAdditionalTimer != 0)
					m_nAdditionalTimer--;
			}
			else
			{
				m_nAdditionalTimer = 0;
				m_pZone = nullptr;
				m_pZone2 = nullptr;
			}
		}
		else
		{
			m_pZone2 = defaultZone;
			m_nAdditionalTimer = 250;
		}
	}
	else
	{
		m_pZone = navigZone;
		m_nAdditionalTimer = 250;
	}
	Display();
}

void CPlaceName::Display()
{
	wchar* text;
	if (m_pZone != nullptr)
		text = m_pZone->GetTranslatedName();
	else if (m_pZone2 != nullptr)
		text = m_pZone2->GetTranslatedName();
	else
		text = nullptr;
	CHud::SetZoneName(text);
}

void CPlaceName::ProcessAfterFrontEndShutDown()
{
	CHud::m_pLastZoneName = nullptr;
	CHud::m_ZoneState = 0;
	m_nAdditionalTimer = 250;
}

CCurrentVehicle::CCurrentVehicle()
{
	Init();
}

void CCurrentVehicle::Init()
{
	m_pCurrentVehicle = nullptr;
}

void CCurrentVehicle::Process()
{
	if (CWorld::Players[CWorld::PlayerInFocus].m_pPed->InVehicle())
		m_pCurrentVehicle = CWorld::Players[CWorld::PlayerInFocus].m_pPed->m_pMyVehicle;
	else
		m_pCurrentVehicle = nullptr;
	Display();
}

void CCurrentVehicle::Display()
{
	wchar* text = nullptr;
	if (m_pCurrentVehicle != nullptr && m_pCurrentVehicle != CGameLogic::pShortCutTaxi)
		text = TheText.Get(((CVehicleModelInfo*)CModelInfo::GetModelInfo(m_pCurrentVehicle->GetModelIndex()))->m_gameName);
	CHud::SetVehicleName(text);
}

void CUserDisplay::Init()
{
	PlaceName.Init();
	OnscnTimer.Init();
	Pager.Init();
	CurrentVehicle.Init();
}

void CUserDisplay::Process()
{
	if (CReplay::IsPlayingBack())
		return;
	PlaceName.Process();
	OnscnTimer.Process();
	Pager.Process();
	CurrentVehicle.Process();
}
