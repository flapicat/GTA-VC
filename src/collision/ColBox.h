#pragma once

#include "SurfaceTable.h"

struct CBox
{
	CVector min;
	CVector max;
	CVector GetSize() { return max - min; }
	void Set(const CVector& min, const CVector& max)
	{
		this->min = min;
		this->max = max;
	}
};

struct CColBox : public CBox
{
	uint8_t surface;
	uint8_t piece;

	void Set(const CVector& min, const CVector& max, uint8_t surf, uint8_t piece);
	using CBox::Set;

	CColBox& operator=(const CColBox& other);
};
