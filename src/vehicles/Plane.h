#pragma once

#include "Vehicle.h"

enum ePlaneNodes
{
	// for heli
	PLANE_TOPROTOR,
	PLANE_BACKROTOR,
	PLANE_WHEEL_FRONT = 2,
	PLANE_WHEEL_READ,
	NUM_PLANE_NODES
};

struct CPlaneNode
{
	CVector p; // position
	float t; // xy-distance from start on path
	bool bOnGround; // i.e. not flying
};

struct CPlaneInterpolationLine
{
	uint8_t type;
	float time; // when does this keyframe start
	// initial values at start of frame
	float position;
	float speed;
	float acceleration;
};

class CPlane : public CVehicle
{
public:
	RwFrame* m_aPlaneNodes[NUM_PLANE_NODES];
	float m_fRotorRotation;
	int16_t m_nPlaneId;
	int16_t m_isFarAway;
	int16_t m_nCurPathNode;
	float m_fSpeed;
	uint32_t m_nFrameWhenHit;
	bool m_bHasBeenHit;
	bool m_bIsDrugRunCesna;
	bool m_bIsDropOffCesna;
	bool m_bTempPlane;

	CPlane(int32_t id, uint8_t CreatedBy);
	~CPlane();

	// from CEntity
	void SetModelIndex(uint32_t id);
	void DeleteRwObject();
	void ProcessControl();
	void PreRender();
	void Render();
	void FlagToDestroyWhenNextProcessed() { bRemoveFromWorld = true; }

	static void InitPlanes();
	static void Shutdown();
	static CPlaneNode* LoadPath(char const* filename, int32_t& numNodes, float& totalLength, bool loop);
	static void RemoveTemporaryPlanes();
	static void UpdatePlanes();
	static bool TestRocketCollision(CVector* rocketPos);
	static void CreateIncomingCesna();
	static void CreateDropOffCesna();
	static const CVector FindDrugPlaneCoordinates();
	static const CVector FindDropOffCesnaCoordinates();
	static bool HasCesnaLanded();
	static bool HasCesnaBeenDestroyed();
	static bool HasDropOffCesnaBeenShotDown();
	static void Load();
	static void Save();
};

extern float LandingPoint;
extern float TakeOffPoint;
extern float PlanePathPosition[3];
