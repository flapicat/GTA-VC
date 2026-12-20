#pragma once

#include "templates.h"
#include "Lists.h"
#include "Treadable.h"
#include "Object.h"
#include "CutsceneObject.h"
#include "PlayerPed.h"
#include "Automobile.h"
#include "DummyPed.h"
#include "AudioScriptObject.h"

typedef CPool<CPtrNode> CCPtrNodePool;
typedef CPool<CEntryInfoNode> CEntryInfoNodePool;
typedef CPool<CPed, CPlayerPed> CPedPool;
typedef CPool<CVehicle, CAutomobile> CVehiclePool;
typedef CPool<CBuilding> CBuildingPool;
typedef CPool<CTreadable> CTreadablePool;
typedef CPool<CObject, CCutsceneObject> CObjectPool;
typedef CPool<CDummy, CDummyPed> CDummyPool;
typedef CPool<cAudioScriptObject> CAudioScriptObjectPool;
typedef CPool<CColModel> CColModelPool;

class CPools
{
	static CCPtrNodePool* ms_pPtrNodePool;
	static CEntryInfoNodePool* ms_pEntryInfoNodePool;
	static CPedPool* ms_pPedPool;
	static CVehiclePool* ms_pVehiclePool;
	static CBuildingPool* ms_pBuildingPool;
	static CTreadablePool* ms_pTreadablePool;
	static CObjectPool* ms_pObjectPool;
	static CDummyPool* ms_pDummyPool;
	static CAudioScriptObjectPool* ms_pAudioScriptObjectPool;
	static CColModelPool* ms_pColModelPool;

public:
	static CCPtrNodePool* GetPtrNodePool() { return ms_pPtrNodePool; }
	static CEntryInfoNodePool* GetEntryInfoNodePool() { return ms_pEntryInfoNodePool; }
	static CPedPool* GetPedPool() { return ms_pPedPool; }
	static CVehiclePool* GetVehiclePool() { return ms_pVehiclePool; }
	static CBuildingPool* GetBuildingPool() { return ms_pBuildingPool; }
	static CTreadablePool* GetTreadablePool() { return ms_pTreadablePool; }
	static CObjectPool* GetObjectPool() { return ms_pObjectPool; }
	static CDummyPool* GetDummyPool() { return ms_pDummyPool; }
	static CAudioScriptObjectPool* GetAudioScriptObjectPool() { return ms_pAudioScriptObjectPool; }
	static CColModelPool* GetColModelPool() { return ms_pColModelPool; }

	static void Initialise();
	static void ShutDown();
	static int32_t GetPedRef(CPed* ped);
	static CPed* GetPed(int32_t handle);
	static int32_t GetVehicleRef(CVehicle* vehicle);
	static CVehicle* GetVehicle(int32_t handle);
	static int32_t GetObjectRef(CObject* object);
	static CObject* GetObject(int32_t handle);
	static void CheckPoolsEmpty();
	static void MakeSureSlotInObjectPoolIsEmpty(int32_t slot);
	static void LoadObjectPool(uint8_t* buf, uint32_t size);
	static void LoadPedPool(uint8_t* buf, uint32_t size);
	static void LoadVehiclePool(uint8_t* buf, uint32_t size);
	static void SaveObjectPool(uint8_t* buf, uint32_t* size);
	static void SavePedPool(uint8_t* buf, uint32_t* size);
	static void SaveVehiclePool(uint8_t* buf, uint32_t* size);
};
