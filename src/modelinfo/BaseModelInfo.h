#pragma once

struct CColModel;

#define MAX_MODEL_NAME (21)

enum ModelInfoType
{
	MITYPE_NA,
	MITYPE_SIMPLE,
	MITYPE_MLO, // unused but still in enum
	MITYPE_TIME,
	MITYPE_WEAPON,
	MITYPE_CLUMP,
	MITYPE_VEHICLE,
	MITYPE_PED,
	MITYPE_XTRACOMPS, // unused but still in enum
	MITYPE_HAND // xbox and mobile
};

class C2dEffect;

class CBaseModelInfo
{
protected:
	char m_name[MAX_MODEL_NAME];
	uint8_t m_type;
	uint8_t m_num2dEffects;
	bool m_bOwnsColModel;
	CColModel* m_colModel;
	int16_t m_2dEffectsID;
	int16_t m_objectId;
	uint16_t m_refCount;
	int16_t m_txdSlot;

public:
	CBaseModelInfo(ModelInfoType type);
	virtual ~CBaseModelInfo() {}
	virtual void Shutdown();
	virtual void DeleteRwObject() = 0;
	virtual RwObject* CreateInstance() = 0;
	virtual RwObject* CreateInstance(RwMatrix*) = 0;
	virtual RwObject* GetRwObject() = 0;
	virtual void SetAnimFile(const char* file) {}
	virtual void ConvertAnimFileIndex() {}
	virtual int GetAnimFileIndex() { return -1; }

	// one day it becomes virtual
	uint8_t GetModelType() const { return m_type; }
	bool IsBuilding() { return m_type == MITYPE_SIMPLE || m_type == MITYPE_TIME; }
	bool IsSimple() { return m_type == MITYPE_SIMPLE || m_type == MITYPE_TIME || m_type == MITYPE_WEAPON; }
	bool IsClump() { return m_type == MITYPE_CLUMP || m_type == MITYPE_PED || m_type == MITYPE_VEHICLE; }
	char* GetModelName() { return m_name; }
	void SetModelName(const char* name) { strncpy(m_name, name, MAX_MODEL_NAME); }
	void SetColModel(CColModel* col, bool owns = false)
	{
		m_colModel = col;
		m_bOwnsColModel = owns;
	}
	CColModel* GetColModel() { return m_colModel; }
	bool DoesOwnColModel() { return m_bOwnsColModel; }
	void DeleteCollisionModel();
	void ClearTexDictionary() { m_txdSlot = -1; }
	int16_t GetObjectID() { return m_objectId; }
	void SetObjectID(int16_t id) { m_objectId = id; }
	int16_t GetTxdSlot() { return m_txdSlot; }
	void AddRef();
	void RemoveRef();
	void SetTexDictionary(const char* name);
	void AddTexDictionaryRef();
	void RemoveTexDictionaryRef();
	void Init2dEffects();
	void Add2dEffect(C2dEffect* fx);
	C2dEffect* Get2dEffect(int n);
	uint8_t GetNum2dEffects() const { return m_num2dEffects; }
	uint16_t GetNumRefs() const { return m_refCount; }
};
