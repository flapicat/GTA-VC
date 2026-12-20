#pragma once

class CWindModifiers
{
	CVector m_pos;
	int32_t m_type;

public:
	static int32_t Number;
	static void RegisterOne(CVector pos, int32_t windSourceType);
	static bool FindWindModifier(CVector pos, float* x, float* y);
};
