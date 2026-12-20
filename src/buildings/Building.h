#pragma once

#include "Entity.h"

class CBuilding : public CEntity
{
public:
	CBuilding()
	{
		m_type = ENTITY_TYPE_BUILDING;
		bUsesCollision = true;
	}
	static void* operator new(size_t) throw();
	static void operator delete(void*, size_t) throw();

	void ReplaceWithNewModel(int32_t id);

	virtual bool GetIsATreadable() { return false; }
};

bool IsBuildingPointerValid(CBuilding*);
