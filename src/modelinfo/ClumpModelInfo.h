#pragma once

#include "BaseModelInfo.h"

struct RwObjectNameIdAssocation
{
	const char* name;
	int32_t hierId;
	uint32_t flags;
};

struct RwObjectNameAssociation
{
	const char* name;
	RwFrame* frame;
};

struct RwObjectIdAssociation
{
	int32_t id;
	RwFrame* frame;
};

enum
{
	CLUMP_FLAG_NO_HIERID = 0x1,
};

class CClumpModelInfo : public CBaseModelInfo
{
public:
	RpClump* m_clump;
	union
	{
		int32_t m_animFileIndex;
		char* m_animFileName;
	};

	CClumpModelInfo() : CBaseModelInfo(MITYPE_CLUMP) { m_animFileIndex = -1; }
	CClumpModelInfo(ModelInfoType id) : CBaseModelInfo(id) { m_animFileIndex = -1; }
	~CClumpModelInfo() {}
	void DeleteRwObject();
	RwObject* CreateInstance();
	RwObject* CreateInstance(RwMatrix*);
	RwObject* GetRwObject() { return (RwObject*)m_clump; }

	virtual void SetClump(RpClump*);
	virtual void SetAnimFile(const char* file);
	virtual void ConvertAnimFileIndex();
	virtual int GetAnimFileIndex() { return m_animFileIndex; }

	static RpAtomic* SetAtomicRendererCB(RpAtomic* atomic, void* data);
	void SetFrameIds(RwObjectNameIdAssocation* assocs);
	static RwFrame* FindFrameFromNameCB(RwFrame* frame, void* data);
	static RwFrame* FindFrameFromNameWithoutIdCB(RwFrame* frame, void* data);
	static RwFrame* FindFrameFromIdCB(RwFrame* frame, void* data);
	static void FillFrameArray(RpClump* clump, RwFrame** frames);
	static RwFrame* FillFrameArrayCB(RwFrame* frame, void* data);
	static RwFrame* GetFrameFromId(RpClump* clump, int32_t id);
};
//static_assert(sizeof(CClumpModelInfo) == 0x34, "CClumpModelInfo: error");
