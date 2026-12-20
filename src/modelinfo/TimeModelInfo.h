#pragma once

#include "SimpleModelInfo.h"

class CTimeModelInfo : public CSimpleModelInfo
{
	int32_t m_timeOn;
	int32_t m_timeOff;
	int32_t m_otherTimeModelID;

public:
	CTimeModelInfo() : CSimpleModelInfo(MITYPE_TIME) { m_otherTimeModelID = -1; }

	int32_t GetTimeOn() { return m_timeOn; }
	int32_t GetTimeOff() { return m_timeOff; }
	void SetTimes(int32_t on, int32_t off)
	{
		m_timeOn = on;
		m_timeOff = off;
	}
	int32_t GetOtherTimeModel() { return m_otherTimeModelID; }
	void SetOtherTimeModel(int32_t other) { m_otherTimeModelID = other; }
	CTimeModelInfo* FindOtherTimeModel();
};
//static_assert(sizeof(CTimeModelInfo) == 0x58, "CTimeModelInfo: error");
