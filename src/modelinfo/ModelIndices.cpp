#include "common.h"

#include "General.h"
#include "ModelIndices.h"

#define X(name, var) int16_t var = -1;
MODELINDICES
#undef X

void InitModelIndices()
{
#define X(name, var) var = -1;
	MODELINDICES
#undef X
}

void MatchModelString(const char* modelname, int16_t id)
{
#define X(name, var) \
	if (!CGeneral::faststrcmp(name, modelname)) \
	{ \
		var = id; \
		return; \
	}
	MODELINDICES
#undef X
}

void TestModelIndices()
{
	;
}
