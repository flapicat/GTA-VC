#pragma once

class CRope
{
public:
	bool m_bActive;
	bool m_bWasRegistered;
	bool m_unk;
	uintptr_t m_id;
	uint32_t m_updateTimer;
	CVector m_pos[32];
	CVector m_speed[32];

	void Update();
	void Render();
};

class CRopes
{
	static CRope aRopes[8];

public:
	static void Init();
	static void Update();
	static void Render();
	static bool RegisterRope(uintptr_t id, CVector pos, bool setUpdateTimer);
	static void SetSpeedOfTopNode(uintptr_t id, CVector speed);
	static bool FindCoorsAlongRope(uintptr_t id, float t, CVector* coors);
	static bool CreateRopeWithSwatComingDown(CVector pos);
};
