#pragma once

#include "templates.h"

struct ColDef
{ // made up name
	int32_t unused;
	bool isLoaded;
	CRect bounds;
	char name[20];
	int16_t minIndex;
	int16_t maxIndex;
};

class CColStore
{
	static CPool<ColDef, ColDef>* ms_pColPool;

public:
	static void Initialise();
	static void Shutdown();
	static int AddColSlot(const char* name);
	static void RemoveColSlot(int32_t slot);
	static int FindColSlot(const char* name);
	static char* GetColName(int32_t slot);
	static CRect& GetBoundingBox(int32_t slot);
	static void IncludeModelIndex(int32_t slot, int32_t modelIndex);
	static bool LoadCol(int32_t storeID, uint8_t* buffer, int32_t bufsize);
	static void RemoveCol(int32_t slot);
	static void AddCollisionNeededAtPosn(const CVector2D& pos);
	static void LoadAllCollision();
	static void RemoveAllCollision();
	static void LoadCollision(const CVector2D& pos);
	static void RequestCollision(const CVector2D& pos);
	static void EnsureCollisionIsInMemory(const CVector2D& pos);
	static bool HasCollisionLoaded(const CVector2D& pos);

	static ColDef* GetSlot(int slot)
	{
		assert(slot >= 0);
		assert(ms_pColPool);
		assert(slot < ms_pColPool->GetSize());
		return ms_pColPool->GetSlot(slot);
	}
};
