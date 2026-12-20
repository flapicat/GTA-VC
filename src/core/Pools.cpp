#include "common.h"

#include "Pools.h"

#include "Bike.h"
#include "Boat.h"
#include "CarCtrl.h"
#include "GenericGameStorage.h"
#include "Population.h"
#include "ProjectileInfo.h"
#include "SaveBuf.h"
#include "Streaming.h"
#include "Wanted.h"
#include "World.h"
#include "MemoryHeap.h"
#include "SaveBuf.h"

CCPtrNodePool* CPools::ms_pPtrNodePool;
CEntryInfoNodePool* CPools::ms_pEntryInfoNodePool;
CPedPool* CPools::ms_pPedPool;
CVehiclePool* CPools::ms_pVehiclePool;
CBuildingPool* CPools::ms_pBuildingPool;
CTreadablePool* CPools::ms_pTreadablePool;
CObjectPool* CPools::ms_pObjectPool;
CDummyPool* CPools::ms_pDummyPool;
CAudioScriptObjectPool* CPools::ms_pAudioScriptObjectPool;
CColModelPool* CPools::ms_pColModelPool;

#define CHECKMEM(msg)

void CPools::Initialise()
{
	PUSH_MEMID(MEMID_POOLS);
	CHECKMEM("before pools");
	ms_pPtrNodePool = new CCPtrNodePool(NUMPTRNODES, "PtrNode");
	CHECKMEM("after CPtrNodePool");
	ms_pEntryInfoNodePool = new CEntryInfoNodePool(NUMENTRYINFOS, "EntryInfoNode");
	CHECKMEM("after CEntryInfoNodePool");
	ms_pPedPool = new CPedPool(NUMPEDS, "Peds");
	CHECKMEM("after CPedPool");
	ms_pVehiclePool = new CVehiclePool(NUMVEHICLES, "Vehicles");
	CHECKMEM("after CVehiclePool");
	ms_pBuildingPool = new CBuildingPool(NUMBUILDINGS, "Buildings");
	CHECKMEM("after CBuildingPool");
	ms_pTreadablePool = new CTreadablePool(NUMTREADABLES, "Treadables");
	CHECKMEM("after CTreadablePool");
	ms_pObjectPool = new CObjectPool(NUMOBJECTS, "Objects");
	CHECKMEM("after CObjectPool");
	ms_pDummyPool = new CDummyPool(NUMDUMMIES, "Dummys");
	CHECKMEM("after CDummyPool");
	ms_pAudioScriptObjectPool = new CAudioScriptObjectPool(NUMAUDIOSCRIPTOBJECTS, "AudioScriptObj");
	CHECKMEM("after cAudioScriptObjectPool");
	ms_pColModelPool = new CColModelPool(NUMCOLMODELS, "ColModel");
	CHECKMEM("after pools");
	POP_MEMID();
}

void CPools::ShutDown()
{
	debug("PtrNodes left %d\n", ms_pPtrNodePool->GetNoOfUsedSpaces());
	debug("EntryInfoNodes left %d\n", ms_pEntryInfoNodePool->GetNoOfUsedSpaces());
	debug("Peds left %d\n", ms_pPedPool->GetNoOfUsedSpaces());
	debug("Vehicles left %d\n", ms_pVehiclePool->GetNoOfUsedSpaces());
	debug("Buildings left %d\n", ms_pBuildingPool->GetNoOfUsedSpaces());
	debug("Treadables left %d\n", ms_pTreadablePool->GetNoOfUsedSpaces());
	debug("Objects left %d\n", ms_pObjectPool->GetNoOfUsedSpaces());
	debug("Dummys left %d\n", ms_pDummyPool->GetNoOfUsedSpaces());
	debug("AudioScriptObjects left %d\n", ms_pAudioScriptObjectPool->GetNoOfUsedSpaces());
	debug("ColModels left %d\n", ms_pColModelPool->GetNoOfUsedSpaces());
	printf("Shutdown pool started\n");

	delete ms_pPtrNodePool;
	delete ms_pEntryInfoNodePool;
	delete ms_pPedPool;
	delete ms_pVehiclePool;
	delete ms_pBuildingPool;
	delete ms_pTreadablePool;
	delete ms_pObjectPool;
	delete ms_pDummyPool;
	delete ms_pAudioScriptObjectPool;
	delete ms_pColModelPool;

	printf("Shutdown pool done\n");
}

int32_t CPools::GetPedRef(CPed* ped)
{
	return ms_pPedPool->GetIndex(ped);
}
CPed* CPools::GetPed(int32_t handle)
{
	return ms_pPedPool->GetAt(handle);
}
int32_t CPools::GetVehicleRef(CVehicle* vehicle)
{
	return ms_pVehiclePool->GetIndex(vehicle);
}
CVehicle* CPools::GetVehicle(int32_t handle)
{
	return ms_pVehiclePool->GetAt(handle);
}
int32_t CPools::GetObjectRef(CObject* object)
{
	return ms_pObjectPool->GetIndex(object);
}
CObject* CPools::GetObject(int32_t handle)
{
	return ms_pObjectPool->GetAt(handle);
}

void CPools::CheckPoolsEmpty()
{
	assert(ms_pPedPool->GetNoOfUsedSpaces() == 0);
	assert(ms_pVehiclePool->GetNoOfUsedSpaces() == 0);
	printf("pools have been cleared\n");
}

// Thankfully unused, it would break the game!
void CPools::MakeSureSlotInObjectPoolIsEmpty(int32_t slot)
{
	if (ms_pObjectPool->GetIsFree(slot))
		return;

	CObject* object = ms_pObjectPool->GetSlot(slot);
	if (object->ObjectCreatedBy == TEMP_OBJECT)
	{
		CWorld::Remove(object);
		delete object;
	}
	else if (!CProjectileInfo::RemoveIfThisIsAProjectile(object))
	{
		// relocate to another slot??
		CObject* newObject = new CObject(object->GetModelIndex(), false);
		CWorld::Remove(object);
		memcpy(newObject, object, ms_pObjectPool->GetMaxEntrySize());
		CWorld::Add(newObject);
		object->m_rwObject = nullptr;
		delete object;
		newObject->m_pFirstReference = nullptr;
	}
}

#define CopyFromBuf(buf, data) \
	memcpy(&data, buf, sizeof(data)); \
	SkipSaveBuf(buf, sizeof(data));
#define CopyToBuf(buf, data) \
	memcpy(buf, &data, sizeof(data)); \
	SkipSaveBuf(buf, sizeof(data));

void CPools::LoadVehiclePool(uint8_t* buf, uint32_t size)
{
	INITSAVEBUF
	int nNumCars, nNumBoats, nNumBikes;
	ReadSaveBuf(&nNumCars, buf);
	ReadSaveBuf(&nNumBoats, buf);
	ReadSaveBuf(&nNumBikes, buf);
	for (int i = 0; i < nNumCars + nNumBoats + nNumBikes; i++)
	{
		uint32_t type;
		int16_t model;
		int32_t slot;

		ReadSaveBuf(&type, buf);
		ReadSaveBuf(&model, buf);
		CStreaming::RequestModel(model, STREAMFLAGS_DEPENDENCY);
		CStreaming::LoadAllRequestedModels(false);
		ReadSaveBuf(&slot, buf);
		CVehicle* pVehicle;
		if (type == VEHICLE_TYPE_BOAT)
			pVehicle = new (slot) CBoat(model, RANDOM_VEHICLE);
		else if (type == VEHICLE_TYPE_CAR)
			pVehicle = new (slot) CAutomobile(model, RANDOM_VEHICLE);
		else if (type == VEHICLE_TYPE_BIKE)
			pVehicle = new (slot) CBike(model, RANDOM_VEHICLE);
		else
			assert(0);
		--CCarCtrl::NumRandomCars;
		pVehicle->Load(buf);
		CWorld::Add(pVehicle);
	}
	VALIDATESAVEBUF(size)
}

void CPools::SaveVehiclePool(uint8_t* buf, uint32_t* size)
{
	INITSAVEBUF
	int nNumCars = 0;
	int nNumBoats = 0;
	int nNumBikes = 0;
	int nPoolSize = GetVehiclePool()->GetSize();
	for (int i = 0; i < nPoolSize; i++)
	{
		CVehicle* pVehicle = GetVehiclePool()->GetSlot(i);
		if (!pVehicle)
			continue;
		bool bHasPassenger = false;
		for (int j = 0; j < ARRAY_SIZE(pVehicle->pPassengers); j++)
		{
			if (pVehicle->pPassengers[j])
				bHasPassenger = true;
		}
		bool bForceSaving = CWorld::Players[CWorld::PlayerInFocus].m_pPed->m_pMyVehicle == pVehicle && IsQuickSave;
		if ((!pVehicle->pDriver && !bHasPassenger) || bForceSaving)
		{
			if (pVehicle->IsCar() && (pVehicle->VehicleCreatedBy == MISSION_VEHICLE || bForceSaving))
				++nNumCars;
			if (pVehicle->IsBoat() && (pVehicle->VehicleCreatedBy == MISSION_VEHICLE || bForceSaving))
				++nNumBoats;
			if (pVehicle->IsBike() && (pVehicle->VehicleCreatedBy == MISSION_VEHICLE || bForceSaving))
				++nNumBikes;
		}
	}
	*size = nNumCars * (sizeof(uint32_t) + sizeof(int16_t) + sizeof(int32_t) + CAutomobile::nSaveStructSize) + sizeof(int) +
	        nNumBoats * (sizeof(uint32_t) + sizeof(int16_t) + sizeof(int32_t) + CBoat::nSaveStructSize) + sizeof(int) +
	        nNumBikes * (sizeof(uint32_t) + sizeof(int16_t) + sizeof(int32_t) + CBike::nSaveStructSize) + sizeof(int);
	WriteSaveBuf(buf, nNumCars);
	WriteSaveBuf(buf, nNumBoats);
	WriteSaveBuf(buf, nNumBikes);
	for (int i = 0; i < nPoolSize; i++)
	{
		CVehicle* pVehicle = GetVehiclePool()->GetSlot(i);
		if (!pVehicle)
			continue;
		bool bHasPassenger = false;
		for (int j = 0; j < ARRAY_SIZE(pVehicle->pPassengers); j++)
		{
			if (pVehicle->pPassengers[j])
				bHasPassenger = true;
		}
		bool bForceSaving = CWorld::Players[CWorld::PlayerInFocus].m_pPed->m_pMyVehicle == pVehicle && IsQuickSave;
		if ((!pVehicle->pDriver && !bHasPassenger) || bForceSaving)
		{
			if ((pVehicle->IsCar() || pVehicle->IsBoat() || pVehicle->IsBike()) && (pVehicle->VehicleCreatedBy == MISSION_VEHICLE || bForceSaving))
			{
				WriteSaveBuf(buf, pVehicle->m_vehType);
				WriteSaveBuf(buf, pVehicle->GetModelIndex());
				WriteSaveBuf(buf, GetVehicleRef(pVehicle));
				pVehicle->Save(buf);
			}
		}
	}
	VALIDATESAVEBUF(*size)
}

void CPools::SaveObjectPool(uint8_t* buf, uint32_t* size)
{
	INITSAVEBUF
	CProjectileInfo::RemoveAllProjectiles();
	CObject::DeleteAllTempObjects();
	int nObjects = 0;
	int nPoolSize = GetObjectPool()->GetSize();
	for (int i = 0; i < nPoolSize; i++)
	{
		CObject* pObject = GetObjectPool()->GetSlot(i);
		if (!pObject)
			continue;
		if (pObject->ObjectCreatedBy == MISSION_OBJECT)
			++nObjects;
	}
	*size =
	    nObjects * (sizeof(int16_t) + sizeof(int) + sizeof(CCompressedMatrix) + sizeof(float) + sizeof(CCompressedMatrix) + sizeof(int8_t) + 7 * sizeof(bool) +
	                sizeof(int16_t) + +sizeof(int8_t) * 2 + sizeof(float) + sizeof(int8_t) + sizeof(int8_t) + sizeof(uint32_t) + 2 * sizeof(uint32_t)) +
	    sizeof(int);
	CopyToBuf(buf, nObjects);
	for (int i = 0; i < nPoolSize; i++)
	{
		CObject* pObject = GetObjectPool()->GetSlot(i);
		if (!pObject)
			continue;
		if (pObject->ObjectCreatedBy == MISSION_OBJECT)
		{
			bool bIsPickup = pObject->bIsPickup;
			bool bPickupObjWithMessage = pObject->bPickupObjWithMessage;
			bool bOutOfStock = pObject->bOutOfStock;
			bool bGlassCracked = pObject->bGlassCracked;
			bool bGlassBroken = pObject->bGlassBroken;
			bool bHasBeenDamaged = pObject->bHasBeenDamaged;
			bool bUseVehicleColours = pObject->bUseVehicleColours;
			CCompressedMatrix tmp;
			CopyToBuf(buf, pObject->m_modelIndex);
			int32_t ref = GetObjectRef(pObject);
			CopyToBuf(buf, ref);
			tmp.CompressFromFullMatrix(pObject->GetMatrix());
			CopyToBuf(buf, tmp);
			CopyToBuf(buf, pObject->m_fUprootLimit);
			tmp.CompressFromFullMatrix(pObject->m_objectMatrix);
			CopyToBuf(buf, tmp);
			CopyToBuf(buf, pObject->ObjectCreatedBy);
			CopyToBuf(buf, bIsPickup);
			CopyToBuf(buf, bPickupObjWithMessage);
			CopyToBuf(buf, bOutOfStock);
			CopyToBuf(buf, bGlassCracked);
			CopyToBuf(buf, bGlassBroken);
			CopyToBuf(buf, bHasBeenDamaged);
			CopyToBuf(buf, bUseVehicleColours);
			CopyToBuf(buf, pObject->m_nCostValue);
			CopyToBuf(buf, pObject->m_nBonusValue);
			SkipSaveBuf(buf, 1);
			CopyToBuf(buf, pObject->m_fCollisionDamageMultiplier);
			CopyToBuf(buf, pObject->m_nCollisionDamageEffect);
			CopyToBuf(buf, pObject->m_nSpecialCollisionResponseCases);
			CopyToBuf(buf, pObject->m_nEndOfLifeTime);
			pObject->SaveEntityFlags(buf);
		}
	}
	VALIDATESAVEBUF(*size)
}

void CPools::LoadObjectPool(uint8_t* buf, uint32_t size)
{
	INITSAVEBUF
	int nObjects;
	CopyFromBuf(buf, nObjects);
	for (int i = 0; i < nObjects; i++)
	{
		int16_t mi;
		CopyFromBuf(buf, mi);
		int ref;
		CopyFromBuf(buf, ref);
		char* obuf = new char[sizeof(CObject)];
		CObject* pBufferObject = (CObject*)obuf;
		CCompressedMatrix tmp;
		CopyFromBuf(buf, tmp);
		tmp.DecompressIntoFullMatrix(pBufferObject->GetMatrix());
		CopyFromBuf(buf, pBufferObject->m_fUprootLimit);
		CopyFromBuf(buf, tmp);
		tmp.DecompressIntoFullMatrix(pBufferObject->m_objectMatrix);
		CopyFromBuf(buf, pBufferObject->ObjectCreatedBy);
		int8_t bitFlag;
		CopyFromBuf(buf, bitFlag);
		pBufferObject->bIsPickup = bitFlag;
		CopyFromBuf(buf, bitFlag);
		pBufferObject->bPickupObjWithMessage = bitFlag;
		CopyFromBuf(buf, bitFlag);
		pBufferObject->bOutOfStock = bitFlag;
		CopyFromBuf(buf, bitFlag);
		pBufferObject->bGlassCracked = bitFlag;
		CopyFromBuf(buf, bitFlag);
		pBufferObject->bGlassBroken = bitFlag;
		CopyFromBuf(buf, bitFlag);
		pBufferObject->bHasBeenDamaged = bitFlag;
		CopyFromBuf(buf, bitFlag);
		pBufferObject->bUseVehicleColours = bitFlag;
		CopyFromBuf(buf, pBufferObject->m_nCostValue);
		CopyFromBuf(buf, pBufferObject->m_nBonusValue);
		SkipSaveBuf(buf, 1);
		CopyFromBuf(buf, pBufferObject->m_fCollisionDamageMultiplier);
		CopyFromBuf(buf, pBufferObject->m_nCollisionDamageEffect);
		CopyFromBuf(buf, pBufferObject->m_nSpecialCollisionResponseCases);
		CopyFromBuf(buf, pBufferObject->m_nEndOfLifeTime);
		if (GetObjectPool()->GetSlot(ref >> 8))
			CPopulation::ConvertToDummyObject(GetObjectPool()->GetSlot(ref >> 8));
		CObject* pObject = new (ref) CObject(mi, false);
		pObject->GetMatrix() = pBufferObject->GetMatrix();
		pObject->LoadEntityFlags(buf);
		pObject->m_fUprootLimit = pBufferObject->m_fUprootLimit;
		pObject->m_objectMatrix = pBufferObject->m_objectMatrix;
		pObject->ObjectCreatedBy = pBufferObject->ObjectCreatedBy;
		pObject->bIsPickup = pBufferObject->bIsPickup;
		pObject->bPickupObjWithMessage = pBufferObject->bPickupObjWithMessage;
		pObject->bOutOfStock = pBufferObject->bOutOfStock;
		pObject->bGlassCracked = pBufferObject->bGlassCracked;
		pObject->bGlassBroken = pBufferObject->bGlassBroken;
		pObject->bHasBeenDamaged = pBufferObject->bHasBeenDamaged;
		pObject->bUseVehicleColours = pBufferObject->bUseVehicleColours;
		pObject->m_fCollisionDamageMultiplier = pBufferObject->m_fCollisionDamageMultiplier;
		pObject->m_nCollisionDamageEffect = pBufferObject->m_nCollisionDamageEffect;
		pObject->m_nSpecialCollisionResponseCases = pBufferObject->m_nSpecialCollisionResponseCases;
		pObject->m_nEndOfLifeTime = pBufferObject->m_nEndOfLifeTime;
		pObject->bHasCollided = false;
		pObject->m_nCostValue = pBufferObject->m_nCostValue;
		pObject->m_nBonusValue = pBufferObject->m_nBonusValue;
		CWorld::Add(pObject);
		delete[] obuf;
	}
	VALIDATESAVEBUF(size)
}

void CPools::SavePedPool(uint8_t* buf, uint32_t* size)
{
	INITSAVEBUF
	int nNumPeds = 0;
	int nPoolSize = GetPedPool()->GetSize();
	for (int i = 0; i < nPoolSize; i++)
	{
		CPed* pPed = GetPedPool()->GetSlot(i);
		if (!pPed)
			continue;
		if ((!pPed->bInVehicle || (pPed == CWorld::Players[CWorld::PlayerInFocus].m_pPed && IsQuickSave)) && pPed->m_nPedType == PEDTYPE_PLAYER1)
			nNumPeds++;
	}
	*size = sizeof(int) + nNumPeds * (sizeof(uint32_t) + sizeof(int16_t) + sizeof(int) + CPlayerPed::nSaveStructSize + sizeof(CWanted::MaximumWantedLevel) +
	                                  sizeof(CWanted::nMaximumWantedLevel) + MAX_MODEL_NAME);
	CopyToBuf(buf, nNumPeds);
	for (int i = 0; i < nPoolSize; i++)
	{
		CPed* pPed = GetPedPool()->GetSlot(i);
		if (!pPed)
			continue;
		if ((!pPed->bInVehicle || (pPed == CWorld::Players[CWorld::PlayerInFocus].m_pPed && IsQuickSave)) && pPed->m_nPedType == PEDTYPE_PLAYER1)
		{
			CopyToBuf(buf, pPed->m_nPedType);
			CopyToBuf(buf, pPed->m_modelIndex);
			int32_t ref = GetPedRef(pPed);
			CopyToBuf(buf, ref);
			pPed->Save(buf);
			CopyToBuf(buf, CWanted::MaximumWantedLevel);
			CopyToBuf(buf, CWanted::nMaximumWantedLevel);
			memcpy(buf, CModelInfo::GetModelInfo(pPed->GetModelIndex())->GetModelName(), MAX_MODEL_NAME);
			SkipSaveBuf(buf, MAX_MODEL_NAME);
		}
	}
	VALIDATESAVEBUF(*size);
#undef CopyToBuf
}

void CPools::LoadPedPool(uint8_t* buf, uint32_t size)
{
	INITSAVEBUF
	int nPeds;
	CopyFromBuf(buf, nPeds);
	for (int i = 0; i < nPeds; i++)
	{
		uint32_t pedtype;
		int16_t model;
		int ref;

		CopyFromBuf(buf, pedtype);
		CopyFromBuf(buf, model);
		CopyFromBuf(buf, ref);
		CPed* pPed;

		char name[MAX_MODEL_NAME];
		// Unfortunate hack: player model is stored after ped structure.
		// It could be avoided by just using "player" because in practice it is always true.
		memcpy(name, buf + CPlayerPed::nSaveStructSize + 2 * sizeof(int32_t), MAX_MODEL_NAME);
		CStreaming::RequestSpecialModel(model, name, STREAMFLAGS_DONT_REMOVE);
		CStreaming::LoadAllRequestedModels(false);

		if (pedtype == PEDTYPE_PLAYER1)
			pPed = new (ref) CPlayerPed();
		else
			assert(0);

		pPed->Load(buf);
		if (pedtype == PEDTYPE_PLAYER1)
		{
			CopyFromBuf(buf, CWanted::MaximumWantedLevel);
			CopyFromBuf(buf, CWanted::nMaximumWantedLevel);
			SkipSaveBuf(buf, MAX_MODEL_NAME);
		}

		if (pedtype == PEDTYPE_PLAYER1)
		{
			pPed->m_wepAccuracy = 100;
			CWorld::Players[0].m_pPed = (CPlayerPed*)pPed;
		}
		CWorld::Add(pPed);
	}
	VALIDATESAVEBUF(size)
}

#undef CopyFromBuf
#undef CopyToBuf
