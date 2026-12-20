#pragma once

#include "Lists.h"
#include "Entity.h"

class CDummy : public CEntity
{
public:
	CEntryInfoList m_entryInfoList;

	CDummy() { m_type = ENTITY_TYPE_DUMMY; }
	void Add();
	void Remove();

	static void* operator new(size_t) throw();
	static void operator delete(void*, size_t) throw();
};

bool IsDummyPointerValid(CDummy* pDummy);
