#pragma once

#include "ModelInfo.h"
#include "Placeable.h"

struct CReference;
class CPtrList;

enum eEntityType
{
	ENTITY_TYPE_NOTHING = 0,
	ENTITY_TYPE_BUILDING,
	ENTITY_TYPE_VEHICLE,
	ENTITY_TYPE_PED,
	ENTITY_TYPE_OBJECT,
	ENTITY_TYPE_DUMMY,
};

enum eEntityStatus
{
	STATUS_PLAYER,
	STATUS_PLAYER_PLAYBACKFROMBUFFER,
	STATUS_SIMPLE,
	STATUS_PHYSICS,
	STATUS_ABANDONED,
	STATUS_WRECKED,
	STATUS_TRAIN_MOVING,
	STATUS_TRAIN_NOT_MOVING,
	STATUS_HELI,
	STATUS_PLANE,
	STATUS_PLAYER_REMOTE,
	STATUS_PLAYER_DISABLED,
	STATUS_GHOST
};

class CEntity : public CPlaceable
{
public:
	RwObject* m_rwObject;

protected:
	uint32_t m_type : 3;

private:
	uint32_t m_status : 5;

public:
	// flagsA
	uint32_t bUsesCollision : 1; // does entity use collision
	uint32_t bCollisionProcessed : 1; // has object been processed by a ProcessEntityCollision function
	uint32_t bIsStatic : 1; // is entity static
	uint32_t bHasContacted : 1; // has entity processed some contact forces
	uint32_t bPedPhysics : 1;
	uint32_t bIsStuck : 1; // is entity stuck
	uint32_t bIsInSafePosition : 1; // is entity in a collision free safe position
	uint32_t bUseCollisionRecords : 1;

	// flagsB
	uint32_t bWasPostponed : 1; // was entity control processing postponed
	uint32_t bExplosionProof : 1;
	uint32_t bIsVisible : 1; //is the entity visible
	uint32_t bHasCollided : 1;
	uint32_t bRenderScorched : 1;
	uint32_t bHasBlip : 1;
	uint32_t bIsBIGBuilding : 1; // Set if this entity is a big building
	uint32_t bStreamBIGBuilding : 1; // set when draw dist <= 2000

	// flagsC
	uint32_t bRenderDamaged : 1; // use damaged LOD models for objects with applicable damage
	uint32_t bBulletProof : 1;
	uint32_t bFireProof : 1;
	uint32_t bCollisionProof : 1;
	uint32_t bMeleeProof : 1;
	uint32_t bOnlyDamagedByPlayer : 1;
	uint32_t bStreamingDontDelete : 1; // Dont let the streaming remove this
	uint32_t bRemoveFromWorld : 1; // remove this entity next time it should be processed

	// flagsD
	uint32_t bHasHitWall : 1; // has collided with a building (changes subsequent collisions)
	uint32_t bImBeingRendered : 1; // don't delete me because I'm being rendered
	uint32_t bTouchingWater : 1; // used by cBuoyancy::ProcessBuoyancy
	uint32_t bIsSubway : 1; // set when subway, but maybe different meaning?
	uint32_t bDrawLast : 1; // draw object last
	uint32_t bNoBrightHeadLights : 1;
	uint32_t bDoNotRender : 1; //-- only applies to CObjects apparently
	uint32_t bDistanceFade : 1; // Fade entity because it is far away

	// flagsE
	uint32_t m_flagE1 : 1;
	uint32_t bDontCastShadowsOn : 1; // Dont cast shadows on this object
	uint32_t bOffscreen : 1; // offscreen flag. This can only be trusted when it is set to true
	uint32_t bIsStaticWaitingForCollision : 1; // this is used by script created entities - they are static until the collision is loaded below them
	uint32_t bDontStream : 1; // tell the streaming not to stream me
	uint32_t bUnderwater : 1; // this object is underwater change drawing order
	uint32_t bHasPreRenderEffects : 1; // Object has a prerender effects attached to it

	uint16_t m_scanCode;
	uint16_t m_randomSeed;
	int16_t m_modelIndex;
	int8_t m_level;
	int8_t m_area;
	CReference* m_pFirstReference;

public:
	uint8_t GetType() const { return m_type; }
	void SetType(uint8_t type) { m_type = type; }
	uint8_t GetStatus() const { return m_status; }
	void SetStatus(uint8_t status) { m_status = status; }
	CColModel* GetColModel() { return CModelInfo::GetModelInfo(m_modelIndex)->GetColModel(); }
	bool GetIsStatic() const { return bIsStatic || bIsStaticWaitingForCollision; }
	void SetIsStatic(bool state) { bIsStatic = state; }
	void SaveEntityFlags(uint8_t*& buf);
	void LoadEntityFlags(uint8_t*& buf);

	CEntity();
	virtual ~CEntity();

	virtual void Add();
	virtual void Remove();
	virtual void SetModelIndex(uint32_t id);
	virtual void SetModelIndexNoCreate(uint32_t id);
	virtual void CreateRwObject();
	virtual void DeleteRwObject();
	virtual CRect GetBoundRect();
	virtual void ProcessControl() {}
	virtual void ProcessCollision() {}
	virtual void ProcessShift() {}
	virtual void Teleport(CVector v) {}
	virtual void PreRender();
	virtual void Render();
	virtual bool SetupLighting();
	virtual void RemoveLighting(bool);
	virtual void FlagToDestroyWhenNextProcessed() {}

	bool IsBuilding() { return m_type == ENTITY_TYPE_BUILDING; }
	bool IsVehicle() { return m_type == ENTITY_TYPE_VEHICLE; }
	bool IsPed() { return m_type == ENTITY_TYPE_PED; }
	bool IsObject() { return m_type == ENTITY_TYPE_OBJECT; }
	bool IsDummy() { return m_type == ENTITY_TYPE_DUMMY; }

	RpAtomic* GetAtomic()
	{
		assert(RwObjectGetType(m_rwObject) == rpATOMIC);
		return (RpAtomic*)m_rwObject;
	}
	RpClump* GetClump()
	{
		assert(RwObjectGetType(m_rwObject) == rpCLUMP);
		return (RpClump*)m_rwObject;
	}

	void GetBoundCentre(CVUVECTOR& out);
	CVector GetBoundCentre();
	float GetBoundRadius();
	float GetDistanceFromCentreOfMassToBaseOfModel();
	bool GetIsTouching(CVUVECTOR const& center, float r);
	bool GetIsOnScreen();
	bool GetIsOnScreenComplex();
	bool IsVisible();
	bool IsVisibleComplex();
	bool IsEntityOccluded();
	int16_t GetModelIndex() const { return m_modelIndex; }
	void UpdateRwFrame();
	void SetupBigBuilding();
	bool HasPreRenderEffects();

	void AttachToRwObject(RwObject* obj);
	void DetachFromRwObject();

	void RegisterReference(CEntity** pent);
	void ResolveReferences();
	void PruneReferences();
	void CleanUpOldReference(CEntity** pent);

	void UpdateRpHAnim();

	void PreRenderForGlassWindow();
	void AddSteamsFromGround(CVector* unused);
	void ModifyMatrixForTreeInWind();
	void ModifyMatrixForBannerInWind();
	void ProcessLightsForEntity();
	void SetRwObjectAlpha(int32_t alpha);
};

bool IsEntityPointerValid(CEntity*);
