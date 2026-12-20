#pragma once

#include "Lists.h"
#include "Timer.h"
#include "Entity.h"

enum
{
	PHYSICAL_MAX_COLLISIONRECORDS = 6
};

#define GRAVITY (0.008f)

class CTreadable;

class CPhysical : public CEntity
{
public:
	int32_t m_audioEntityId;
	float m_phys_unused1;
	uint32_t m_nLastTimeCollided;
	CVector m_vecMoveSpeed; // velocity
	CVector m_vecTurnSpeed; // angular velocity
	CVector m_vecMoveFriction;
	CVector m_vecTurnFriction;
	CVector m_vecMoveSpeedAvg;
	CVector m_vecTurnSpeedAvg;
	float m_fMass;
	float m_fTurnMass; // moment of inertia
	float m_fForceMultiplier;
	float m_fAirResistance;
	float m_fElasticity;
	float m_fBuoyancy;
	CVector m_vecCentreOfMass;
	CEntryInfoList m_entryInfoList;
	CPtrNode* m_movingListNode;

	int8_t m_phys_unused2;
	uint8_t m_nStaticFrames;
	uint8_t m_nCollisionRecords;
	CEntity* m_aCollisionRecords[PHYSICAL_MAX_COLLISIONRECORDS];

	float m_fDistanceTravelled;

	// damaged piece
	float m_fDamageImpulse;
	CEntity* m_pDamageEntity;
	CVector m_vecDamageNormal;
	int16_t m_nDamagePieceType;

	uint8_t bIsHeavy : 1;
	uint8_t bAffectedByGravity : 1;
	uint8_t bInfiniteMass : 1;
	uint8_t m_phy_flagA08 : 1;
	uint8_t bIsInWater : 1;
	uint8_t m_phy_flagA20 : 1; // unused
	uint8_t bHitByTrain : 1;
	uint8_t bSkipLineCol : 1;

	uint8_t bIsFrozen : 1;
	uint8_t bDontLoadCollision : 1;
	uint8_t m_bIsVehicleBeingShifted : 1; // wrong name - also used on but never set for peds
	uint8_t bJustCheckCollision : 1; // just see if there is a collision

	uint8_t m_nSurfaceTouched;
	int8_t m_nZoneLevel;

	CPhysical();
	~CPhysical();

	// from CEntity
	void Add();
	void Remove();
	CRect GetBoundRect();
	void ProcessControl();
	void ProcessShift();
	void ProcessCollision();

	virtual int32_t ProcessEntityCollision(CEntity* ent, CColPoint* colpoints);

	void RemoveAndAdd();
	void AddToMovingList();
	void RemoveFromMovingList();
	void SetDamagedPieceRecord(uint16_t piece, float impulse, CEntity* entity, CVector dir);
	void AddCollisionRecord(CEntity* ent);
	void AddCollisionRecord_Treadable(CEntity* ent);
	bool GetHasCollidedWith(CEntity* ent);
	void RemoveRefsToEntity(CEntity* ent);
	static void PlacePhysicalRelativeToOtherPhysical(CPhysical* other, CPhysical* phys, CVector localPos);

	// get speed of point p relative to entity center
	CVector GetSpeed(const CVector& r);
	CVector GetSpeed() { return GetSpeed(CVector(0.0f, 0.0f, 0.0f)); }
	float GetMass(const CVector& pos, const CVector& dir) { return 1.0f / (CrossProduct(pos, dir).MagnitudeSqr() / m_fTurnMass + 1.0f / m_fMass); }
	float GetMassTweak(const CVector& pos, const CVector& dir, float t)
	{
		return 1.0f / (CrossProduct(pos, dir).MagnitudeSqr() / (m_fTurnMass * t) + 1.0f / (m_fMass * t));
	}
	void UnsetIsInSafePosition()
	{
		m_vecMoveSpeed *= -1.0f;
		m_vecTurnSpeed *= -1.0f;
		ApplyTurnSpeed();
		ApplyMoveSpeed();
		m_vecMoveSpeed *= -1.0f;
		m_vecTurnSpeed *= -1.0f;
		bIsInSafePosition = false;
	}

	const CVector& GetMoveSpeed() { return m_vecMoveSpeed; }
	void SetMoveSpeed(float x, float y, float z)
	{
		m_vecMoveSpeed.x = x;
		m_vecMoveSpeed.y = y;
		m_vecMoveSpeed.z = z;
	}
	void SetMoveSpeed(const CVector& speed) { m_vecMoveSpeed = speed; }
	void AddToMoveSpeed(float x, float y, float z)
	{
		m_vecMoveSpeed.x += x;
		m_vecMoveSpeed.y += y;
		m_vecMoveSpeed.z += z;
	}
	void AddToMoveSpeed(const CVector& addition) { m_vecMoveSpeed += addition; }
	void AddToMoveSpeed(const CVector2D& addition) { m_vecMoveSpeed += CVector(addition.x, addition.y, 0.0f); }
	const CVector& GetTurnSpeed() { return m_vecTurnSpeed; }
	void SetTurnSpeed(float x, float y, float z)
	{
		m_vecTurnSpeed.x = x;
		m_vecTurnSpeed.y = y;
		m_vecTurnSpeed.z = z;
	}
	const CVector& GetCenterOfMass() { return m_vecCentreOfMass; }
	void SetCenterOfMass(float x, float y, float z)
	{
		m_vecCentreOfMass.x = x;
		m_vecCentreOfMass.y = y;
		m_vecCentreOfMass.z = z;
	}

	void ApplyMoveSpeed();
	void ApplyTurnSpeed();
	// Force actually means Impulse here
	void ApplyMoveForce(float jx, float jy, float jz);
	void ApplyMoveForce(const CVector& j) { ApplyMoveForce(j.x, j.y, j.z); }
	// j(x,y,z) is direction of force, p(x,y,z) is point relative to model center where force is applied
	void ApplyTurnForce(float jx, float jy, float jz, float px, float py, float pz);
	// j is direction of force, p is point relative to model center where force is applied
	void ApplyTurnForce(const CVector& j, const CVector& p) { ApplyTurnForce(j.x, j.y, j.z, p.x, p.y, p.z); }
	void ApplyFrictionMoveForce(float jx, float jy, float jz);
	void ApplyFrictionMoveForce(const CVector& j) { ApplyFrictionMoveForce(j.x, j.y, j.z); }
	void ApplyFrictionTurnForce(float jx, float jy, float jz, float rx, float ry, float rz);
	void ApplyFrictionTurnForce(const CVector& j, const CVector& p) { ApplyFrictionTurnForce(j.x, j.y, j.z, p.x, p.y, p.z); }
	// springRatio: 1.0 fully extended, 0.0 fully compressed
	bool ApplySpringCollision(float springConst, CVector& springDir, CVector& point, float springRatio, float bias);
	bool ApplySpringCollisionAlt(float springConst, CVector& springDir, CVector& point, float springRatio, float bias, CVector& forceDir);
	bool ApplySpringDampening(float damping, CVector& springDir, CVector& point, CVector& speed);
	void ApplyGravity();
	void ApplyFriction();
	void ApplyAirResistance();
	bool ApplyCollision(CPhysical* B, CColPoint& colpoint, float& impulseA, float& impulseB);
	bool ApplyCollision(CColPoint& colpoint, float& impulse);
	bool ApplyCollisionAlt(CEntity* B, CColPoint& colpoint, float& impulse, CVector& moveSpeed, CVector& turnSpeed);
	bool ApplyFriction(CPhysical* B, float adhesiveLimit, CColPoint& colpoint);
	bool ApplyFriction(float adhesiveLimit, CColPoint& colpoint);

	bool ProcessShiftSectorList(CPtrList* ptrlists);
	bool ProcessCollisionSectorList_SimpleCar(CPtrList* lists);
	bool ProcessCollisionSectorList(CPtrList* lists);
	bool CheckCollision();
	bool CheckCollision_SimpleCar();
};
