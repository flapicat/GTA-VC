#pragma once

class CAntenna
{
public:
	bool active;
	bool updatedLastFrame;
	uint32_t id;
	float segmentLength;
	CVector pos[6];
	CVector speed[6];

	void Update(CVector dir, CVector pos);
};

class CAntennas
{
	// no need to use game's array
	static CAntenna aAntennas[NUMANTENNAS];

public:
	static void Init();
	static void Update();
	static void RegisterOne(uint32_t id, CVector dir, CVector position, float length);
	static void Render();
};
