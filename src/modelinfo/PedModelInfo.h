#pragma once

#include "ClumpModelInfo.h"
#include "ColModel.h"
#include "PedType.h"

enum PedNode
{
	PED_TORSO = 0, // has no bone!
	PED_MID,
	PED_HEAD,
	PED_UPPERARML,
	PED_UPPERARMR,
	PED_HANDL,
	PED_HANDR,
	PED_UPPERLEGL,
	PED_UPPERLEGR,
	PED_FOOTL,
	PED_FOOTR,
	PED_LOWERLEGR,
	PED_LOWERLEGL,

	PED_FOREARML,
	PED_FOREARMR,
	PED_CLAVICLEL,
	PED_CLAVICLER,
	PED_NECK,

	PED_NODE_MAX
};

class CPedModelInfo : public CClumpModelInfo
{
public:
	uint32_t m_animGroup;
	ePedType m_pedType;
	ePedStats m_pedStatType;
	uint32_t m_carsCanDrive;
	CColModel* m_hitColModel;
	int8_t radio1, radio2;

	static RwObjectNameIdAssocation m_pPedIds[PED_NODE_MAX];

	CPedModelInfo() : CClumpModelInfo(MITYPE_PED) { m_hitColModel = nullptr; }
	~CPedModelInfo() { delete m_hitColModel; }
	void DeleteRwObject();
	void SetClump(RpClump*);

	void CreateHitColModelSkinned(RpClump* clump);
	CColModel* GetHitColModel() { return m_hitColModel; }
	CColModel* AnimatePedColModelSkinned(RpClump* clump);
	CColModel* AnimatePedColModelSkinnedWorld(RpClump* clump);
};
