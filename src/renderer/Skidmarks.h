#pragma once

enum
{
	SKIDMARK_LENGTH = 16
};

enum eSkidmarkType
{
	SKIDMARK_NORMAL,
	SKIDMARK_MUDDY,
	SKIDMARK_SANDY,
	SKIDMARK_BLOODY
};

class CSkidmark
{
public:
	CVector m_pos[SKIDMARK_LENGTH];
	float m_sideX[SKIDMARK_LENGTH];
	float m_sideY[SKIDMARK_LENGTH];
	uintptr_t m_id;
	uint32_t m_lastUpdate;
	uint32_t m_fadeStart;
	uint32_t m_fadeEnd;
	uint32_t m_type;
	int16_t m_last;
	uint8_t m_state;
	bool m_wasUpdated;
};

class CSkidmarks
{
	static CSkidmark aSkidmarks[NUMSKIDMARKS];

public:
	static void Init();
	static void Shutdown();
	static void Clear();
	static void Update();
	static void Render();
	static void RegisterOne(uintptr_t id, const CVector& pos, float fwdX, float fwdY, eSkidmarkType type, bool* isBloody);
	static void RegisterOne(uintptr_t id, const CVector& pos, float fwdX, float fwdY, bool* isMuddy, bool* isBloody);
};
