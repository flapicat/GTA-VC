#pragma once

#include "SurfaceTable.h"

struct CSphere
{
	// NB: this has to be compatible with a CVuVector
	CVector center;
	float radius;
	void Set(float radius, const CVector& center)
	{
		this->center = center;
		this->radius = radius;
	}
};

struct CColSphere : public CSphere
{
	uint8_t surface;
	uint8_t piece;

	void Set(float radius, const CVector& center, uint8_t surf, uint8_t piece);
	bool IntersectRay(CVector const& from, CVector const& dir, CVector& entry, CVector& exit);
	using CSphere::Set;
};
