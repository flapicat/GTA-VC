#pragma once

class CEntity;

#define LOD_DISTANCE (300.0f * TheCamera.LODDistMultiplier)
#define FADE_DISTANCE 20.0f
#define STREAM_DISTANCE 30.0f

extern bool gbShowPedRoadGroups;
extern bool gbShowCarRoadGroups;
extern bool gbShowCollisionPolys;
extern bool gbShowCollisionLines;
extern bool gbBigWhiteDebugLightSwitchedOn;

extern bool gbDontRenderBuildings;
extern bool gbDontRenderBigBuildings;
extern bool gbDontRenderPeds;
extern bool gbDontRenderObjects;
extern bool gbDontRenderVehicles;

class CVehicle;
class CPtrList;

// unused
struct BlockedRange
{
	float a, b; // unknown
	BlockedRange *prev, *next;
};

class CRenderer
{
	static int32_t ms_nNoOfVisibleEntities;
	static CEntity* ms_aVisibleEntityPtrs[NUMVISIBLEENTITIES];
	static int32_t ms_nNoOfInVisibleEntities;
	static CEntity* ms_aInVisibleEntityPtrs[NUMINVISIBLEENTITIES];
	static int32_t ms_nNoOfVisibleVehicles;
	static CEntity* ms_aVisibleVehiclePtrs[NUMVISIBLEENTITIES];
	// for cWorldStream emulation
	static int32_t ms_nNoOfVisibleBuildings;
	static CEntity* ms_aVisibleBuildingPtrs[NUMVISIBLEENTITIES];

	static CVUVECTOR ms_vecCameraPosition;
	static CVehicle* m_pFirstPersonVehicle;

	// unused
	static BlockedRange aBlockedRanges[16];
	static BlockedRange* pFullBlockedRanges;
	static BlockedRange* pEmptyBlockedRanges;

public:
	static float ms_lodDistScale;
	static bool m_loadingPriority;

	static void Init();
	static void Shutdown();
	static void PreRender();

	static void RenderRoads();
	static void RenderFadingInEntities();
	static void RenderFadingInUnderwaterEntities();
	static void RenderEverythingBarRoads();
	static void RenderBoats();
	static void RenderOneRoad(CEntity*);
	static void RenderOneNonRoad(CEntity*);
	static void RenderFirstPersonVehicle();

	static void RenderCollisionLines();

	static int32_t SetupEntityVisibility(CEntity* ent);
	static int32_t SetupBigBuildingVisibility(CEntity* ent);

	static void ConstructRenderList();
	static void ScanWorld();
	static void RequestObjectsInFrustum();
	static void ScanSectorPoly(RwV2d* poly, int32_t numVertices, void (*scanfunc)(CPtrList*));
	static void ScanBigBuildingList(CPtrList& list);
	static void ScanSectorList(CPtrList* lists);
	static void ScanSectorList_Priority(CPtrList* lists);
	static void ScanSectorList_Subway(CPtrList* lists);
	static void ScanSectorList_RequestModels(CPtrList* lists);

	static void SortBIGBuildings();
	static void SortBIGBuildingsForSectorList(CPtrList* list);

	static bool ShouldModelBeStreamed(CEntity* ent, const CVector& campos);

	static void RemoveVehiclePedLights(CEntity* ent, bool reset);

	static void ClearForFrame();
	static void RenderPeds();
	static void RenderVehicles(); // also renders peds in LCS
	static void RenderOneBuilding(CEntity* ent, float camdist = 0.0f);
	static void RenderWorld(int pass); // like cWorldStream::Render(int)
	static void RenderTransparentWater(); // keep-out polys and transparent water
	static void InsertEntityIntoList(CEntity* ent);
};
