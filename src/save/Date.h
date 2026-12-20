#pragma once

class CDate
{
public:
	int m_nSecond;
	int m_nMinute;
	int m_nHour;
	int m_nDay;
	int m_nMonth;
	int m_nYear;

	CDate();
	bool operator>(const CDate& right);
	bool operator<(const CDate& right);
	bool operator==(const CDate& right);
	void PopulateDateFields(int8_t& second, int8_t& minute, int8_t& hour, int8_t& day, int8_t& month, int16_t year);
};
