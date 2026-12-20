#pragma once

#include "Treadable.h"

class CVehicle;
class CPtrList;

#define LANE_WIDTH 5.0f
#define WIDTH_TO_PED_NODE_WIDTH (31.f / (500.f * 8.f))

enum
{
	NodeTypeExtern = 1,
	NodeTypeIntern = 2,
};

enum
{
	PATH_CAR = 0,
	PATH_PED = 1,
};

enum
{
	SWITCH_OFF = 0,
	SWITCH_ON = 1,
};

enum
{
	ROUTE_ADD_BLOCKADE = 0,
	ROUTE_NO_BLOCKADE = 1
};

struct CPedPathNode
{
	bool bBlockade;
	uint8_t nodeIdX;
	uint8_t nodeIdY;
	int16_t id;
	CPedPathNode* prev;
	CPedPathNode* next;
};

VALIDATE_SIZE(CPedPathNode, 0x10);

class CPedPath
{
public:
	static bool CalcPedRoute(int8_t pathType, CVector position, CVector destination, CVector* pointPoses, int16_t* pointsFound, int16_t maxPoints);
	static void AddNodeToPathList(CPedPathNode* pNodeToAdd, int16_t id, CPedPathNode* pNodeList);
	static void RemoveNodeFromList(CPedPathNode* pNode);
	static void AddNodeToList(CPedPathNode* pNode, int16_t index, CPedPathNode* pList);
	static void AddBlockade(CEntity* pEntity, CPedPathNode (*pathNodes)[40], CVector* pPosition);
	static void AddBlockadeSectorList(CPtrList& list, CPedPathNode (*pathNodes)[40], CVector* pPosition);
	static void AddBuildingBlockade(CEntity*, CPedPathNode (*)[40], CVector*);
	static void AddBuildingBlockadeSectorList(CPtrList&, CPedPathNode (*)[40], CVector*);
};

struct CPathNode
{
	int16_t prevIndex;
	int16_t nextIndex;
	int16_t x;
	int16_t y;
	int16_t z;
	int16_t distance; // in path search
	int16_t firstLink;
	uint8_t width;
	int8_t group;

	uint8_t numLinks : 4;
	uint8_t bDeadEnd : 1;
	uint8_t bDisabled : 1;
	uint8_t bBetweenLevels : 1;
	uint8_t bUseInRoadBlock : 1;

	uint8_t bWaterPath : 1;
	uint8_t bOnlySmallBoats : 1;
	uint8_t bSelected : 1;
	uint8_t speedLimit : 2;
	//uint8_t flagB20 : 1;
	//uint8_t flagB40 : 1;
	//uint8_t flagB80 : 1;

	uint8_t spawnRate : 4;
	uint8_t flagsC : 4;

	CVector GetPosition() { return CVector(x / 8.0f, y / 8.0f, z / 8.0f); }
	void SetPosition(const CVector& p)
	{
		x = p.x * 8.0f;
		y = p.y * 8.0f;
		z = p.z * 8.0f;
	}
	float GetX() { return x / 8.0f; }
	float GetY() { return y / 8.0f; }
	float GetZ() { return z / 8.0f; }
	bool HasDivider() { return width != 0; }
	float GetDividerWidth() { return width / (2 * 8.0f); }
	float GetPedNodeWidth() { return width * WIDTH_TO_PED_NODE_WIDTH; }
	CPathNode* GetPrev();
	CPathNode* GetNext();
	void SetPrev(CPathNode* node);
	void SetNext(CPathNode* node);
};

union CConnectionFlags
{
	uint8_t flags;
	struct
	{
		uint8_t bCrossesRoad : 1;
		uint8_t bTrafficLight : 1;
	};
};

struct CCarPathLink
{
	int16_t x;
	int16_t y;
	int16_t pathNodeIndex;
	int8_t dirX;
	int8_t dirY;
	int8_t numLeftLanes : 3;
	int8_t numRightLanes : 3;
	uint8_t trafficLightDirection : 1;
	uint8_t trafficLightType : 2;
	uint8_t bBridgeLights : 1; // at least in LCS...
	uint8_t width;

	CVector2D GetPosition() { return CVector2D(x / 8.0f, y / 8.0f); }
	CVector2D GetDirection() { return CVector2D(dirX / 100.0f, dirY / 100.0f); }
	float GetX() { return x / 8.0f; }
	float GetY() { return y / 8.0f; }
	float GetDirX() { return dirX / 100.0f; }
	float GetDirY() { return dirY / 100.0f; }
	float GetLaneOffset() { return width / (2 * 8.0f * LANE_WIDTH); }

	float OneWayLaneOffset()
	{
		if (numLeftLanes == 0)
			return 0.5f - 0.5f * numRightLanes;
		if (numRightLanes == 0)
			return 0.5f - 0.5f * numLeftLanes;
		return 0.5f + GetLaneOffset();
	}
};

// This is what we're reading from the files, only temporary
struct CPathInfoForObject
{
	float x;
	float y;
	float z;
	int8_t type;
	int8_t next;
	int8_t numLeftLanes;
	int8_t numRightLanes;
	int8_t speedLimit;
	uint8_t width;

	uint8_t crossing : 1;
	uint8_t onlySmallBoats : 1;
	uint8_t roadBlock : 1;
	uint8_t disabled : 1;
	uint8_t waterPath : 1;
	uint8_t betweenLevels : 1;

	uint8_t spawnRate : 4;

	void CheckIntegrity();
	void SwapConnectionsToBeRightWayRound();
};
extern CPathInfoForObject* InfoForTileCars;
extern CPathInfoForObject* InfoForTilePeds;

struct CTempNode
{
	CVector pos;
	int8_t dirX; // *100
	int8_t dirY;
	int16_t link1;
	int16_t link2;
	int8_t numLeftLanes;
	int8_t numRightLanes;
	uint8_t width;
	bool isCross;
	int8_t linkState;
};

struct CTempNodeExternal // made up name
{
	CVector pos;
	int16_t next;
	int8_t numLeftLanes;
	int8_t numRightLanes;
	uint8_t width;
	bool isCross;
};

// from mobile
template <typename T>
class CRoute
{
	T m_node[8];
};

class CPathFind
{
public:
	CPathNode m_pathNodes[NUM_PATHNODES];
	CCarPathLink m_carPathLinks[NUM_CARPATHLINKS];
	CTreadable* m_mapObjects[NUM_MAPOBJECTS];
	uint16_t m_connections[NUM_PATHCONNECTIONS]; // and flags
	uint8_t m_distances[NUM_PATHCONNECTIONS];
	int16_t m_carPathConnections[NUM_PATHCONNECTIONS];

	int32_t m_numPathNodes;
	int32_t m_numCarPathNodes;
	int32_t m_numPedPathNodes;
	int16_t m_numMapObjects;
	int16_t m_numConnections;
	int32_t m_numCarPathLinks;
	int32_t unk;
	uint8_t m_numGroups[2];
	CPathNode m_searchNodes[512];

	void Init();
	void AllocatePathFindInfoMem(int16_t numPathGroups);
	void RegisterMapObject(CTreadable* mapObject);
	void StoreNodeInfoPed(int16_t id, int16_t node, int8_t type, int8_t next, int16_t x, int16_t y, int16_t z, float width, bool crossing, uint8_t spawnRate);
	void StoreNodeInfoCar(int16_t id, int16_t node, int8_t type, int8_t next, int16_t x, int16_t y, int16_t z, float width, int8_t numLeft, int8_t numRight,
	                      bool disabled, bool betweenLevels, uint8_t speedLimit, bool roadBlock, bool waterPath, uint8_t spawnRate);
	void StoreDetachedNodeInfoPed(int32_t node, int8_t type, int32_t next, float x, float y, float z, float width, bool crossing, bool disabled,
	                              bool betweenLevels, uint8_t spawnRate);
	void StoreDetachedNodeInfoCar(int32_t node, int8_t type, int32_t next, float x, float y, float z, float width, int8_t numLeft, int8_t numRight,
	                              bool disabled, bool betweenLevels, uint8_t speedLimit, bool roadBlock, bool waterPath, uint8_t spawnRate, bool unk);
	void CalcNodeCoors(float x, float y, float z, int32_t id, CVector* out);
	bool LoadPathFindData();
	void PreparePathData();
	void CountFloodFillGroups(uint8_t type);
	void PreparePathDataForType(uint8_t type, CTempNode* tempnodes, CPathInfoForObject* objectpathinfo, float maxdist, CPathInfoForObject* detachednodes,
	                            int32_t numDetached);

	bool IsPathObject(int id) { return id < PATHNODESIZE && (InfoForTileCars[id * 12].type != 0 || InfoForTilePeds[id * 12].type != 0); }

	float CalcRoadDensity(float x, float y);
	bool TestForPedTrafficLight(CPathNode* n1, CPathNode* n2);
	bool TestCrossesRoad(CPathNode* n1, CPathNode* n2);
	void AddNodeToList(CPathNode* node, int32_t listId);
	void RemoveNodeFromList(CPathNode* node);
	void RemoveBadStartNode(CVector pos, CPathNode** nodes, int16_t* n);
	void SetLinksBridgeLights(float, float, float, float, bool);
	void SwitchOffNodeAndNeighbours(int32_t nodeId, bool disable);
	void SwitchRoadsOffInArea(float x1, float x2, float y1, float y2, float z1, float z2, bool disable);
	void SwitchPedRoadsOffInArea(float x1, float x2, float y1, float y2, float z1, float z2, bool disable);
	void SwitchRoadsInAngledArea(float x1, float y1, float z1, float x2, float y2, float z2, float length, uint8_t type, uint8_t enable);
	void MarkRoadsBetweenLevelsNodeAndNeighbours(int32_t nodeId);
	void MarkRoadsBetweenLevelsInArea(float x1, float x2, float y1, float y2, float z1, float z2);
	void PedMarkRoadsBetweenLevelsInArea(float x1, float x2, float y1, float y2, float z1, float z2);
	int32_t FindNodeClosestToCoors(CVector coors, uint8_t type, float distLimit, bool ignoreDisabled = false, bool ignoreBetweenLevels = false,
	                               bool ignoreSelected = false, bool bWaterPath = false);
	int32_t FindNodeClosestToCoorsFavourDirection(CVector coors, uint8_t type, float dirX, float dirY);
	void FindNodePairClosestToCoors(CVector coors, uint8_t type, int* node1, int* node2, float* angle, float minDist, float maxDist,
	                                bool ignoreDisabled = false, bool ignoreBetweenLevels = false, bool bWaterPath = false);
	int32_t FindNthNodeClosestToCoors(CVector coors, uint8_t type, float distLimit, bool ignoreDisabled, bool ignoreBetweenLevels, int N,
	                                  bool bWaterPath = false);
	CVector FindNodeCoorsForScript(int32_t id);
	float FindNodeOrientationForCarPlacement(int32_t nodeId);
	float FindNodeOrientationForCarPlacementFacingDestination(int32_t nodeId, float x, float y, bool towards);
	bool GenerateCarCreationCoors(float x, float y, float dirX, float dirY, float spawnDist, float angleLimit, bool forward, CVector* pPosition,
	                              int32_t* pNode1, int32_t* pNode2, float* pPositionBetweenNodes, bool ignoreDisabled = false);
	bool GeneratePedCreationCoors(float x, float y, float minDist, float maxDist, float minDistOffScreen, float maxDistOffScreen, CVector* pPosition,
	                              int32_t* pNode1, int32_t* pNode2, float* pPositionBetweenNodes, CMatrix* camMatrix);
	void FindNextNodeWandering(uint8_t, CVector, CPathNode**, CPathNode**, uint8_t, uint8_t*);
	void DoPathSearch(uint8_t type, CVector start, int32_t startNodeId, CVector target, CPathNode** nodes, int16_t* numNodes, int16_t maxNumNodes,
	                  CVehicle* vehicle, float* dist, float distLimit, int32_t forcedTargetNode);
	bool TestCoorsCloseness(CVector target, uint8_t type, CVector start);
	void Save(uint8_t* buf, uint32_t* size);
	void Load(uint8_t* buf, uint32_t size);

	static CVector TakeWidthIntoAccountForWandering(CPathNode*, uint16_t);
	static void TakeWidthIntoAccountForCoors(CPathNode*, CPathNode*, uint16_t, float*, float*);

	CPathNode* GetNode(int16_t index);
	int16_t GetIndex(CPathNode* node);

	uint16_t ConnectedNode(int id) { return m_connections[id] & 0x3FFF; }
	bool ConnectionCrossesRoad(int id) { return !!(m_connections[id] & 0x8000); }
	bool ConnectionHasTrafficLight(int id) { return !!(m_connections[id] & 0x4000); }
	void ConnectionSetTrafficLight(int id) { m_connections[id] |= 0x4000; }

	void DisplayPathData();

	// Following methods are present on mobile but are unused. TODO: implement them
	void SavePathFindData();
	void ComputeRoute(uint8_t, const CVector&, const CVector&, CRoute<CPathNode*>&);
	void RecordNodesClosestToCoors(CVector, uint8_t, int, CPathNode**, float, bool, bool, bool);
	void RecordNodesInCircle(const CVector&, float, uint8_t, int, CPathNode**, bool, bool, bool, bool);
	void ArrangeOneNodeList(CPathInfoForObject*, int16_t);
	void ArrangeNodes(int16_t);
	void RegisterMarker(CVector*);
	void Shutdown();
};

extern CPathFind ThePaths;

inline CPathNode* CPathNode::GetPrev()
{
	return ThePaths.GetNode(prevIndex);
}
inline CPathNode* CPathNode::GetNext()
{
	return ThePaths.GetNode(nextIndex);
}
inline void CPathNode::SetPrev(CPathNode* node)
{
	prevIndex = ThePaths.GetIndex(node);
}
inline void CPathNode::SetNext(CPathNode* node)
{
	nextIndex = ThePaths.GetIndex(node);
}

extern bool gbShowPedPaths;
extern bool gbShowCarPaths;
extern bool gbShowCarPathsLinks;
