#pragma once

#define WATERCANNON_GRAVITY (0.009f)
#define WATERCANNON_LIFETIME (150)

class CWaterCannon
{
public:
	enum
	{
		NUM_SEGMENTPOINTS = 16,
	};

	int32_t m_nId;
	int16_t m_nCur;
	uint32_t m_nTimeCreated;
	CVector m_avecPos[NUM_SEGMENTPOINTS];
	CVector m_avecVelocity[NUM_SEGMENTPOINTS];
	bool m_abUsed[NUM_SEGMENTPOINTS];

	void Init();
	void Update_OncePerFrame(int16_t index);
	void Update_NewInput(CVector* pos, CVector* dir);
	void Render();
	void PushPeds();
};

VALIDATE_SIZE(CWaterCannon, 412);

class CWaterCannons
{
public:
	static CWaterCannon aCannons[NUM_WATERCANNONS];

	static void Init();
	static void UpdateOne(uint32_t id, CVector* pos, CVector* dir);
	static void Update();
	static void Render();
};
