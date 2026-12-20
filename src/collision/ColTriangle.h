#pragma once

#include "CompressedVector.h"

enum Direction
{
	DIR_X_POS,
	DIR_X_NEG,
	DIR_Y_POS,
	DIR_Y_NEG,
	DIR_Z_POS,
	DIR_Z_NEG,
};

struct CColTriangle
{
	uint16_t a;
	uint16_t b;
	uint16_t c;
	uint8_t surface;

	void Set(int a, int b, int c, uint8_t surf)
	{
		this->a = a;
		this->b = b;
		this->c = c;
		this->surface = surf;
	}
};

struct CColTrianglePlane
{
	CVector normal;
	float dist;
	uint8_t dir;

	void Set(const CVector& va, const CVector& vb, const CVector& vc);
	void Set(const CompressedVector* v, CColTriangle& tri) { Set(v[tri.a].Get(), v[tri.b].Get(), v[tri.c].Get()); }
	void GetNormal(CVector& n) const { n = normal; }
	float GetNormalX() const { return normal.x; }
	float GetNormalY() const { return normal.y; }
	float GetNormalZ() const { return normal.z; }
	float CalcPoint(const CVector& v) const { return DotProduct(normal, v) - dist; };
};
