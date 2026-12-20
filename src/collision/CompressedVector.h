#pragma once

struct CompressedVector
{
	float x, y, z;
	CVector Get() const { return CVector(x, y, z); };
	void Set(float x, float y, float z)
	{
		this->x = x;
		this->y = y;
		this->z = z;
	};
};
