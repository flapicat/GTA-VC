#pragma once

#include "templates.h"

#ifdef MoveMemory
#undef MoveMemory // windows shit
#endif

class CAnimBlendSequence;

// A collection of sequences
class CAnimBlendHierarchy
{
public:
	char name[24];
	CAnimBlendSequence* sequences;
	int16_t numSequences;
	bool compressed;
	bool keepCompressed;
	float totalLength;
	CLink<CAnimBlendHierarchy*>* linkPtr;

	CAnimBlendHierarchy();
	void Shutdown();
	void SetName(char* name);
	void CalcTotalTime();
	void CalcTotalTimeCompressed();
	void RemoveQuaternionFlips();
	void RemoveAnimSequences();
	void Uncompress();
	void RemoveUncompressedData();
	void MoveMemory(bool onlyone = false);
	bool IsCompressed() { return !!compressed; };
};

VALIDATE_SIZE(CAnimBlendHierarchy, 0x28);
