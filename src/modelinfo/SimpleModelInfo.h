#pragma once

#include "BaseModelInfo.h"

class CSimpleModelInfo : public CBaseModelInfo
{
public:
	// atomics[2] is often a pointer to the non-LOD modelinfo
	RpAtomic* m_atomics[3];
	// m_lodDistances[2] holds the near distance for LODs
	float m_lodDistances[3];
	uint8_t m_numAtomics;
	uint8_t m_alpha;
	uint16_t m_firstDamaged : 2; // 0: no damage model
	    // 1: 1 and 2 are damage models
	    // 2: 2 is damage model
	uint16_t m_wetRoadReflection : 1;
	uint16_t m_isDamaged : 1;

	uint16_t m_isBigBuilding : 1;
	uint16_t m_noFade : 1;
	uint16_t m_drawLast : 1;
	uint16_t m_additive : 1;

	uint16_t m_isSubway : 1;
	uint16_t m_ignoreLight : 1;
	uint16_t m_noZwrite : 1;
	uint16_t m_noShadows : 1;

	uint16_t m_ignoreDrawDist : 1;
	uint16_t m_isCodeGlass : 1;
	uint16_t m_isArtistGlass : 1;

	CSimpleModelInfo() : CBaseModelInfo(MITYPE_SIMPLE) {}
	CSimpleModelInfo(ModelInfoType id) : CBaseModelInfo(id) {}
	~CSimpleModelInfo() {}
	void DeleteRwObject();
	RwObject* CreateInstance();
	RwObject* CreateInstance(RwMatrix*);
	RwObject* GetRwObject() { return (RwObject*)m_atomics[0]; }

	virtual void SetAtomic(int n, RpAtomic* atomic);

	void Init();
	void IncreaseAlpha();
	void SetLodDistances(float* dist);
	float GetLodDistance(int i);
	float GetNearDistance();
	float GetLargestLodDistance();
	RpAtomic* GetAtomicFromDistance(float dist);
	RpAtomic* GetFirstAtomicFromDistance(float dist);
	void FindRelatedModel(int32_t minID, int32_t maxID);
	void SetupBigBuilding(int32_t minID, int32_t maxID);

	void SetNumAtomics(int n) { m_numAtomics = n; }
	CSimpleModelInfo* GetRelatedModel() { return (CSimpleModelInfo*)m_atomics[2]; }
	void SetRelatedModel(CSimpleModelInfo* m) { m_atomics[2] = (RpAtomic*)m; }
};
//static_assert(sizeof(CSimpleModelInfo) == 0x4C, "CSimpleModelInfo: error");
