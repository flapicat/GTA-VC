#pragma once

#include "templates.h"

class CEntity;
class CSimpleModelInfo;
class CClumpModelInfo;

typedef bool (*ClumpVisibilityCB)(RpClump*);

class CVisibilityPlugins
{
public:
	struct AlphaObjectInfo
	{
		union
		{
			CEntity* entity;
			RpAtomic* atomic;
		};
		float sort;
	};

	static CLinkList<AlphaObjectInfo> m_alphaList;
	static CLinkList<AlphaObjectInfo> m_alphaBoatAtomicList;
	static CLinkList<AlphaObjectInfo> m_alphaEntityList;
	static CLinkList<AlphaObjectInfo> m_alphaUnderwaterEntityList;
	static CLinkList<AlphaObjectInfo> m_alphaBuildingList;
	static RwCamera* ms_pCamera;
	static RwV3d* ms_pCameraPosn;
	static float ms_cullCompsDist;
	static float ms_vehicleLod0Dist;
	static float ms_vehicleLod1Dist;
	static float ms_vehicleFadeDist;
	static float ms_bigVehicleLod0Dist;
	static float ms_bigVehicleLod1Dist;
	static float ms_pedLod1Dist;
	static float ms_pedFadeDist;

	static void Initialise();
	static void Shutdown();
	static void InitAlphaEntityList();
	static bool InsertEntityIntoSortedList(CEntity* e, float dist);
	static void InitAlphaAtomicList();
	static bool InsertAtomicIntoSortedList(RpAtomic* a, float dist);
	static bool InsertAtomicIntoBoatSortedList(RpAtomic* a, float dist);

	static void SetRenderWareCamera(RwCamera* camera);
	static void SetupVehicleVariables(RpClump* vehicle);

	static RpAtomic* RenderWheelAtomicCB(RpAtomic* atomic);
	static RpAtomic* RenderObjNormalAtomic(RpAtomic* atomic);
	static RpAtomic* RenderAlphaAtomic(RpAtomic* atomic, int alpha);
	static RpAtomic* RenderWeaponCB(RpAtomic* atomic);
	static RpAtomic* RenderFadingAtomic(RpAtomic* atm, float dist);

	static RpAtomic* RenderVehicleHiDetailCB(RpAtomic* atomic);
	static RpAtomic* RenderVehicleHiDetailAlphaCB(RpAtomic* atomic);
	static RpAtomic* RenderVehicleHiDetailCB_BigVehicle(RpAtomic* atomic);
	static RpAtomic* RenderVehicleHiDetailAlphaCB_BigVehicle(RpAtomic* atomic);
	static RpAtomic* RenderVehicleHiDetailCB_Boat(RpAtomic* atomic);
	static RpAtomic* RenderVehicleHiDetailAlphaCB_Boat(RpAtomic* atomic);
	static RpAtomic* RenderVehicleLoDetailCB_Boat(RpAtomic* atomic);
	static RpAtomic* RenderVehicleLowDetailCB_BigVehicle(RpAtomic* atomic);
	static RpAtomic* RenderVehicleLowDetailAlphaCB_BigVehicle(RpAtomic* atomic);
	static RpAtomic* RenderVehicleReallyLowDetailCB(RpAtomic* atomic);
	static RpAtomic* RenderVehicleReallyLowDetailCB_BigVehicle(RpAtomic* atomic);
	static RpAtomic* RenderTrainHiDetailCB(RpAtomic* atomic);
	static RpAtomic* RenderTrainHiDetailAlphaCB(RpAtomic* atomic);
	static RpAtomic* RenderVehicleRotorAlphaCB(RpAtomic* atomic);
	static RpAtomic* RenderVehicleTailRotorAlphaCB(RpAtomic* atomic);

	static RpAtomic* RenderPlayerCB(RpAtomic* atomic);
	static RpAtomic* RenderPedCB(RpAtomic* atomic); // for skinned models with only one clump

	static void RenderAtomicList(CLinkList<AlphaObjectInfo>& list);
	static void RenderAlphaAtomics();
	static void RenderBoatAlphaAtomics();
	static void RenderFadingEntities(CLinkList<AlphaObjectInfo>& list);
	static void RenderFadingEntities();
	static void RenderFadingUnderwaterEntities();

	// All actually unused
	static bool DefaultVisibilityCB(RpClump* clump);
	static bool FrustumSphereCB(RpClump* clump);
	static bool MloVisibilityCB(RpClump* clump);
	static bool VehicleVisibilityCB(RpClump* clump);
	static bool VehicleVisibilityCB_BigVehicle(RpClump* clump);

	static float GetDistanceSquaredFromCamera(RwV3d* pos);
	static float GetDistanceSquaredFromCamera(RwFrame* frame);
	static float GetDotProductWithCameraVector(RwMatrix* atomicMat, RwMatrix* clumpMat, uint32_t flags);

	//
	// RW Plugins
	//

	union AtomicExt
	{
		CSimpleModelInfo* modelInfo; // used by SimpleModelInfo
		int flags; // used by ClumpModelInfo
	};
	static void SetAtomicModelInfo(RpAtomic*, CSimpleModelInfo*);
	static CSimpleModelInfo* GetAtomicModelInfo(RpAtomic* atomic);
	static void SetAtomicFlag(RpAtomic*, int);
	static void ClearAtomicFlag(RpAtomic*, int);
	static void SetAtomicId(RpAtomic* atomic, int);
	static int GetAtomicId(RpAtomic* atomic);
	static void SetAtomicRenderCallback(RpAtomic*, RpAtomicCallBackRender);

	static void* AtomicConstructor(void* object, int32_t offset, int32_t len);
	static void* AtomicDestructor(void* object, int32_t offset, int32_t len);
	static void* AtomicCopyConstructor(void* dst, const void* src, int32_t offset, int32_t len);
	static int32_t ms_atomicPluginOffset;

	struct FrameExt
	{
		// BUG: this is abused to hold a pointer by SetClumpModelInfo
		intptr_t id;
	};
	static void SetFrameHierarchyId(RwFrame* frame, intptr_t id);
	static intptr_t GetFrameHierarchyId(RwFrame* frame);

	static void* FrameConstructor(void* object, int32_t offset, int32_t len);
	static void* FrameDestructor(void* object, int32_t offset, int32_t len);
	static void* FrameCopyConstructor(void* dst, const void* src, int32_t offset, int32_t len);
	static int32_t ms_framePluginOffset;

	struct ClumpExt
	{
		ClumpVisibilityCB visibilityCB;
		int alpha;
	};
	static void SetClumpModelInfo(RpClump*, CClumpModelInfo*);
	static CClumpModelInfo* GetClumpModelInfo(RpClump*);
	static void SetClumpAlpha(RpClump*, int);
	static int GetClumpAlpha(RpClump*);
	static bool IsClumpVisible(RpClump*);

	static void* ClumpConstructor(void* object, int32_t offset, int32_t len);
	static void* ClumpDestructor(void* object, int32_t offset, int32_t len);
	static void* ClumpCopyConstructor(void* dst, const void* src, int32_t offset, int32_t len);
	static int32_t ms_clumpPluginOffset;

	static bool PluginAttach();
};

RpMaterial* SetAlphaCB(RpMaterial* material, void* data);
