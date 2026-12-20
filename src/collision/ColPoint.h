#pragma once

struct CColPoint
{
	CVector point;
	int pad1;
	// the surface normal on the surface of point
	CVector normal;
	int pad2;
	uint8_t surfaceA;
	uint8_t pieceA;
	uint8_t surfaceB;
	uint8_t pieceB;
	float depth;

	const CVector& GetNormal() { return normal; }
	float GetDepth() { return depth; }
	void Set(float depth, uint8_t surfA, uint8_t pieceA, uint8_t surfB, uint8_t pieceB)
	{
		this->depth = depth;
		this->surfaceA = surfA;
		this->pieceA = pieceA;
		this->surfaceB = surfB;
		this->pieceB = pieceB;
	}
	void Set(uint8_t surfA, uint8_t pieceA, uint8_t surfB, uint8_t pieceB)
	{
		this->surfaceA = surfA;
		this->pieceA = pieceA;
		this->surfaceB = surfB;
		this->pieceB = pieceB;
	}

	CColPoint& operator=(const CColPoint& other);
};
