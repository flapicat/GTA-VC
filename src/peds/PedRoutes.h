#pragma once

class CRouteNode
{
public:
	int16_t m_route;
	CVector m_pos;

	static int16_t GetRouteThisPointIsOn(int16_t);
	static CVector GetPointPosition(int16_t);
	static int16_t GetRouteStart(int16_t);
	static void AddRoutePoint(int16_t, CVector);
	static void RemoveRoute(int16_t);
	static void Initialise();
};
