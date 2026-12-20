#pragma once

#include "2dEffect.h"
#include "SimpleModelInfo.h"
#include "MloModelInfo.h"
#include "TimeModelInfo.h"
#include "WeaponModelInfo.h"
#include "ClumpModelInfo.h"
#include "PedModelInfo.h"
#include "VehicleModelInfo.h"
#include "templates.h"

class CModelInfo
{
	static CBaseModelInfo* ms_modelInfoPtrs[MODELINFOSIZE];
	static CStore<CSimpleModelInfo, SIMPLEMODELSIZE> ms_simpleModelStore;
	static CStore<CTimeModelInfo, TIMEMODELSIZE> ms_timeModelStore;
	static CStore<CWeaponModelInfo, WEAPONMODELSIZE> ms_weaponModelStore;
	static CStore<CClumpModelInfo, CLUMPMODELSIZE> ms_clumpModelStore;
	static CStore<CPedModelInfo, PEDMODELSIZE> ms_pedModelStore;
	static CStore<CVehicleModelInfo, VEHICLEMODELSIZE> ms_vehicleModelStore;
	static CStore<C2dEffect, TWODFXSIZE> ms_2dEffectStore;

public:
	static void Initialise();
	static void ShutDown();

	static CSimpleModelInfo* AddSimpleModel(int id);
	static CTimeModelInfo* AddTimeModel(int id);
	static CWeaponModelInfo* AddWeaponModel(int id);
	static CClumpModelInfo* AddClumpModel(int id);
	static CPedModelInfo* AddPedModel(int id);
	static CVehicleModelInfo* AddVehicleModel(int id);

	static CStore<C2dEffect, TWODFXSIZE>& Get2dEffectStore() { return ms_2dEffectStore; }

	static CBaseModelInfo* GetModelInfo(const char* name, int* id);
	static CBaseModelInfo* GetModelInfo(int id) { return ms_modelInfoPtrs[id]; }
	static CBaseModelInfo* GetModelInfo(const char* name, int minIndex, int maxIndex);
	static CColModel* GetColModel(int id) { return ms_modelInfoPtrs[id]->GetColModel(); }

	static bool IsBoatModel(int32_t id);
	static bool IsBikeModel(int32_t id);
	static bool IsCarModel(int32_t id);
	static bool IsHeliModel(int32_t id);
	static bool IsPlaneModel(int32_t id);
	static void ReInit2dEffects();
};
