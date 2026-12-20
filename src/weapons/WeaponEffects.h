#pragma once

class CWeaponEffects
{
public:
	bool m_bActive;
	CVector m_vecPos;
	uint8_t m_nRed;
	uint8_t m_nGreen;
	uint8_t m_nBlue;
	uint8_t m_nAlpha;
	float m_fSize;
	float m_fRotation;

public:
	CWeaponEffects();
	~CWeaponEffects();

	static void Init();
	static void Shutdown();
	static void MarkTarget(CVector pos, uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha, float size);
	static void ClearCrossHair();
	static void Render();
};

VALIDATE_SIZE(CWeaponEffects, 0x1C);
