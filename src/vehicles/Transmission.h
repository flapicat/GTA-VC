#pragma once

struct tGear
{
	float fMaxVelocity;
	float fShiftUpVelocity;
	float fShiftDownVelocity;
};

class cTransmission
{
public:
	// Gear 0 is reverse, 1-5 are forward
	tGear Gears[6];
	char nDriveType;
	char nEngineType;
	int8_t nNumberOfGears;
	uint8_t Flags;
	float fEngineAcceleration;
	float fMaxVelocity;
	float fMaxCruiseVelocity;
	float fMaxReverseVelocity;
	float fCurVelocity;

	void InitGearRatios();
	void CalculateGearForSimpleCar(float speed, uint8_t& gear);
	float CalculateDriveAcceleration(const float& gasPedal, uint8_t& gear, float& time, const float& velocity, bool cheat);
};
