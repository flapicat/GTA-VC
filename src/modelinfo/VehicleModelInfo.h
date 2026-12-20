#pragma once

#include "ClumpModelInfo.h"

enum
{
	NUM_FIRST_MATERIALS = 24,
	NUM_SECOND_MATERIALS = 20,
	NUM_VEHICLE_COLOURS = 8,
};

enum
{
	ATOMIC_FLAG_NONE = 0x0,
	ATOMIC_FLAG_OK = 0x1,
	ATOMIC_FLAG_DAM = 0x2,
	ATOMIC_FLAG_LEFT = 0x4,
	ATOMIC_FLAG_RIGHT = 0x8,
	ATOMIC_FLAG_FRONT = 0x10,
	ATOMIC_FLAG_REAR = 0x20,
	ATOMIC_FLAG_DRAWLAST = 0x40,
	ATOMIC_FLAG_WINDSCREEN = 0x80,
	ATOMIC_FLAG_ANGLECULL = 0x100,
	ATOMIC_FLAG_REARDOOR = 0x200,
	ATOMIC_FLAG_FRONTDOOR = 0x400,
	ATOMIC_FLAG_NOCULL = 0x800,
};

enum eVehicleType
{
	VEHICLE_TYPE_CAR,
	VEHICLE_TYPE_BOAT,
	VEHICLE_TYPE_TRAIN,
	VEHICLE_TYPE_HELI,
	VEHICLE_TYPE_PLANE,
	VEHICLE_TYPE_BIKE,
	NUM_VEHICLE_TYPES
};

enum eCarPositions
{
	CAR_POS_HEADLIGHTS,
	CAR_POS_TAILLIGHTS,
	CAR_POS_FRONTSEAT,
	CAR_POS_BACKSEAT,
	CAR_POS_EXHAUST
};

enum eBoatPositions
{
	BOAT_POS_FRONTSEAT
};

enum eTrainPositions
{
	TRAIN_POS_LIGHT_FRONT,
	TRAIN_POS_LIGHT_REAR,
	TRAIN_POS_LEFT_ENTRY,
	TRAIN_POS_MID_ENTRY,
	TRAIN_POS_RIGHT_ENTRY
};

enum ePlanePositions
{
	PLANE_POS_LIGHT_LEFT,
	PLANE_POS_LIGHT_RIGHT,
	PLANE_POS_LIGHT_TAIL,
};

enum
{
	NUM_VEHICLE_POSITIONS = 5
};

class CVehicleModelInfo : public CClumpModelInfo
{
public:
	uint8_t m_lastColour1;
	uint8_t m_lastColour2;
	char m_gameName[10];
	int32_t m_vehicleType;
	float m_wheelScale;
	union
	{
		int16_t m_wheelId;
		int16_t m_planeLodId;
	};
	int16_t m_handlingId;
	int8_t m_numDoors;
	int8_t m_vehicleClass;
	int8_t m_level;
	int8_t m_numComps;
	int16_t m_frequency;
	CVector m_positions[NUM_VEHICLE_POSITIONS];
	uint32_t m_compRules;
	float m_bikeSteerAngle;
	RpMaterial* m_materials1[NUM_FIRST_MATERIALS];
	RpMaterial* m_materials2[NUM_SECOND_MATERIALS];
	uint8_t m_colours1[NUM_VEHICLE_COLOURS];
	uint8_t m_colours2[NUM_VEHICLE_COLOURS];
	uint8_t m_numColours;
	uint8_t m_lastColorVariation;
	uint8_t m_currentColour1;
	uint8_t m_currentColour2;
	RpAtomic* m_comps[6];
	// This is stupid, CClumpModelInfo already has it!
	union
	{
		int32_t m_animFileIndex;
		char* m_animFileName;
	};

	static int8_t ms_compsToUse[2];
	static int8_t ms_compsUsed[2];
	static RwRGBA ms_vehicleColourTable[256];
	static RwTexture* ms_colourTextureTable[256];
	static RwObjectNameIdAssocation* ms_vehicleDescs[NUM_VEHICLE_TYPES];

	CVehicleModelInfo();
	void DeleteRwObject();
	RwObject* CreateInstance();
	void SetClump(RpClump*);
	void SetAnimFile(const char* file);
	void ConvertAnimFileIndex();
	int GetAnimFileIndex() { return m_animFileIndex; }

	static RwFrame* CollapseFramesCB(RwFrame* frame, void* data);
	static RwObject* MoveObjectsCB(RwObject* object, void* data);
	static RpAtomic* HideDamagedAtomicCB(RpAtomic* atomic, void* data);
	static RpAtomic* HideAllComponentsAtomicCB(RpAtomic* atomic, void* data);
	static RpMaterial* HasAlphaMaterialCB(RpMaterial* material, void* data);

	static RpAtomic* SetAtomicRendererCB(RpAtomic* atomic, void* data);
	static RpAtomic* SetAtomicRendererCB_BigVehicle(RpAtomic* atomic, void* data);
	static RpAtomic* SetAtomicRendererCB_Train(RpAtomic* atomic, void* data);
	static RpAtomic* SetAtomicRendererCB_Boat(RpAtomic* atomic, void* data);
	static RpAtomic* SetAtomicRendererCB_Heli(RpAtomic* atomic, void* data);
	static RpAtomic* SetAtomicRendererCB_RealHeli(RpAtomic* atomic, void* data);
	void SetAtomicRenderCallbacks();

	static RwObject* SetAtomicFlagCB(RwObject* object, void* data);
	static RwObject* ClearAtomicFlagCB(RwObject* atomic, void* data);
	void SetVehicleComponentFlags(RwFrame* frame, uint32_t flags);
	void PreprocessHierarchy();
	void GetWheelPosn(int32_t n, CVector& pos);
	const CVector& GetFrontSeatPosn() { return m_vehicleType == VEHICLE_TYPE_BOAT ? m_positions[BOAT_POS_FRONTSEAT] : m_positions[CAR_POS_FRONTSEAT]; }

	int32_t ChooseComponent();
	int32_t ChooseSecondComponent();

	static RpMaterial* GetEditableMaterialListCB(RpMaterial* material, void* data);
	static RpAtomic* GetEditableMaterialListCB(RpAtomic* atomic, void* data);
	void FindEditableMaterialList();
	void SetVehicleColour(uint8_t c1, uint8_t c2);
	void ChooseVehicleColour(uint8_t& col1, uint8_t& col2);
	void AvoidSameVehicleColour(uint8_t* col1, uint8_t* col2);
	static void LoadVehicleColours();
	static void DeleteVehicleColourTextures();

	static RpAtomic* SetEnvironmentMapCB(RpAtomic* atomic, void* data);
	static RpMaterial* SetDefaultEnvironmentMapCB(RpMaterial* material, void* data);
	static RpMaterial* GetMatFXEffectMaterialCB(RpMaterial* material, void* data);
	void SetEnvironmentMap();
	static void LoadEnvironmentMaps();
	static void ShutdownEnvironmentMaps();

	static int GetMaximumNumberOfPassengersFromNumberOfDoors(int id);
	static void SetComponentsToUse(int8_t c1, int8_t c2)
	{
		ms_compsToUse[0] = c1;
		ms_compsToUse[1] = c2;
	}
};

extern bool gbBlackCars;
extern bool gbPinkCars;
