#pragma once

#include "Game.h"
#include "PedType.h"

class CPed;
class CVehicle;
class CDummyObject;
class CObject;

struct PedGroup
{
	int32_t models[NUMMODELSPERPEDGROUP];
};

class CPopulation
{
public:
	static PedGroup ms_pPedGroups[NUMPEDGROUPS];
	static bool ms_bGivePedsWeapons;
	static int32_t m_AllRandomPedsThisType;
	static float PedDensityMultiplier;
	static uint32_t ms_nTotalMissionPeds;
	static int32_t MaxNumberOfPedsInUse;
	static int32_t MaxNumberOfPedsInUseInterior;
	static uint32_t ms_nNumCivMale;
	static uint32_t ms_nNumCivFemale;
	static uint32_t ms_nNumCop;
	static bool bZoneChangeHasHappened;
	static uint32_t ms_nNumEmergency;
	static int8_t m_CountDownToPedsAtStart;
	static uint32_t ms_nNumGang1;
	static uint32_t ms_nNumGang2;
	static uint32_t ms_nTotalPeds;
	static uint32_t ms_nNumGang3;
	static uint32_t ms_nTotalGangPeds;
	static uint32_t ms_nNumGang4;
	static uint32_t ms_nTotalCivPeds;
	static uint32_t ms_nNumGang5;
	static uint32_t ms_nNumDummy;
	static uint32_t ms_nNumGang6;
	static uint32_t ms_nNumGang9;
	static uint32_t ms_nNumGang7;
	static uint32_t ms_nNumGang8;

	static uint32_t ms_nTotalCarPassengerPeds;
	static uint32_t NumMiamiViceCops;

	static void Initialise();
	static void Update(bool);
	static void LoadPedGroups();
	static void UpdatePedCount(ePedType, bool);
	static void DealWithZoneChange(eLevelName oldLevel, eLevelName newLevel, bool);
	static CPed* AddPedInCar(CVehicle* car, bool isDriver);
	static void RemovePed(CPed* ent);
	static int32_t ChooseCivilianOccupation(int32_t);
	static int32_t ChooseNextCivilianOccupation(int32_t);
	static void ChooseCivilianCoupleOccupations(int32_t, int32_t&, int32_t&);
	static int32_t ChoosePolicePedOccupation();
	static int32_t ChooseGangOccupation(int);
	static void GeneratePedsAtStartOfGame();
	static float PedCreationDistMultiplier();
	static CPed* AddPed(ePedType pedType, uint32_t mi, CVector const& coors, int32_t modifier = 0);
	static void AddToPopulation(float, float, float, float);
	static void ManagePopulation();
	static void MoveCarsAndPedsOutOfAbandonedZones();
	static void ConvertToRealObject(CDummyObject*);
	static void ConvertToDummyObject(CObject*);
	static void ConvertAllObjectsToDummyObjects();
	static bool TestRoomForDummyObject(CObject*);
	static bool TestSafeForRealObject(CDummyObject*);
	static bool IsSkateable(CVector const&);
	static bool CanJeerAtStripper(int32_t model);
	static void RemovePedsIfThePoolGetsFull();
	static bool IsMale(int32_t);
	static bool IsFemale(int32_t);
	static bool IsSunbather(int32_t);
	static int32_t ComputeRandomisedGangSize();
	static bool CanSolicitPlayerInCar(int32_t);
	static bool CanSolicitPlayerOnFoot(int32_t);
	static bool IsSecurityGuard(ePedType);
	static void PlaceGangMembers(ePedType, int32_t, CVector const&);
	static void PlaceGangMembersInFormation(ePedType, int32_t, CVector const&);
	static void PlaceGangMembersInCircle(ePedType, int32_t, CVector const&);
	static void PlaceCouple(ePedType, int32_t, ePedType, int32_t, CVector);
	static void PlaceMallPedsAsStationaryGroup(CVector const&, int32_t);
	static CPed* AddDeadPedInFrontOfCar(const CVector& pos, CVehicle* pCulprit);
};
