#pragma once
#include "Ped.h"

enum eCopType
{
	COP_STREET = 0,
	COP_FBI = 1,
	COP_SWAT = 2,
	COP_HELI_SWAT = 3,
	COP_ARMY = 4,
	COP_MIAMIVICE = 5
};

class CCopPed : public CPed
{
public:
	CVehicle* m_nRoadblockVeh;
	float m_fDistanceToTarget;
	bool m_bIsInPursuit;
	bool m_bIsDisabledCop;
	int8_t field_5FE;
	bool m_bBeatingSuspect;
	bool m_bStopAndShootDisabledZone;
	bool m_bDragsPlayerFromCar;
	bool m_bZoneDisabled;
	float m_fAbseilPos;
	eCopType m_nCopType;
	bool m_bThrowsSpikeTrap;
	CEntity* m_pRopeEntity; // CHeli or 1
	uintptr_t m_nRopeID;
	uint32_t m_nHassleTimer;
	uint32_t field_61C;
	class CStinger* m_pStinger;
	int32_t field_624;
	int8_t field_628;

	CCopPed(eCopType, int32_t modifier = 0);
	~CCopPed();

	void ClearPursuit();
	void ProcessControl();
	void SetArrestPlayer(CPed*);
	void SetPursuit(bool);
	void ArrestPlayer();
	void ScanForCrimes();
	void CopAI();
	void ProcessHeliSwat();
	void ProcessStingerCop();
};

VALIDATE_SIZE(CCopPed, 0x62C);
