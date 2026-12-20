#pragma once

#include "Ped.h"

class CCivilianPed : public CPed
{
	bool m_bLookForVacantCars;
	uint32_t m_nLookForVacantCarsCounter;
	bool m_bStealCarEvenIfThereIsSomeoneInIt; // unused
	bool m_bJustStoleACar;
	uint32_t m_nStealWishList[16];
	bool m_bAttractorUnk;
	int32_t m_nAttractorCycleState;

public:
	CCivilianPed(ePedType, uint32_t);
	~CCivilianPed() {}

	void CivilianAI();
	void ProcessControl();
	void UseNearbyAttractors();
	void FindNearbyAttractorsSectorList(CPtrList&, float&, C2dEffect*&, CEntity*&);
	bool IsAttractedTo(int8_t);
	void EnterVacantNearbyCars();
	bool IsOnStealWishList(int32_t);
};
//VALIDATE_SIZE(CCivilianPed, 0x53C);
