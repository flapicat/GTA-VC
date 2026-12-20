#pragma once

class CEntity;
class CVehicle;
class CPtrList;

class CFallingGlassPane : public CMatrix
{
public:
	CVector m_vecMoveSpeed;
	CVector m_vecTurn;
	uint32_t m_nTimer;
	float m_fGroundZ;
	float m_fStep;
	uint8_t m_nTriIndex;
	bool m_bActive;
	bool m_bShattered;
	bool m_bCarGlass;

	CFallingGlassPane() {}
	~CFallingGlassPane() {}

	void Update();
	void Render();
};

VALIDATE_SIZE(CFallingGlassPane, 0x70);

enum
{
	NUM_GLASSTRIANGLES = 5,
};

class CGlass
{
	static uint32_t NumGlassEntities;
	static CEntity* apEntitiesToBeRendered[NUM_GLASSENTITIES];
	static CFallingGlassPane aGlassPanes[NUM_GLASSPANES];

public:
	static void Init();
	static void Update();
	static void Render();
	static CFallingGlassPane* FindFreePane();
	static void GeneratePanesForWindow(uint32_t type, CVector pos, CVector up, CVector right, CVector speed, CVector center, float moveSpeed, bool cracked,
	                                   bool explosion, int32_t stepmul, bool carGlass);
	static void AskForObjectToBeRenderedInGlass(CEntity* entity);
	static void RenderEntityInGlass(CEntity* entity);
	static int32_t CalcAlphaWithNormal(CVector* normal);
	static void RenderHiLightPolys();
	static void RenderShatteredPolys();
	static void RenderReflectionPolys();
	static void WindowRespondsToCollision(CEntity* entity, float amount, CVector speed, CVector point, bool explosion);
	static void WindowRespondsToSoftCollision(CEntity* entity, float amount);
	static void WasGlassHitByBullet(CEntity* entity, CVector point);
	static void WindowRespondsToExplosion(CEntity* entity, CVector point);
	static void CarWindscreenShatters(CVehicle* vehicle, bool unk);
	static bool HasGlassBeenShatteredAtCoors(float x, float y, float z);
	static void FindWindowSectorList(CPtrList& list, float* dist, CEntity** entity, float x, float y, float z);
	static void BreakGlassPhysically(CVector pos, float radius);
};
