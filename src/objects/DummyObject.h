#pragma once

#include "Dummy.h"

class CObject;

class CDummyObject : public CDummy
{
public:
	CDummyObject() {}
	CDummyObject(CObject* obj);
};
