#include "common.h"

#include "Timer.h"
#include "Pad.h"
#include "Clock.h"
#include "Stats.h"
#include "VarConsole.h"

_TODO("gbFastTime");
bool gbFastTime;

uint8_t CClock::ms_nGameClockHours;
uint8_t CClock::ms_nGameClockMinutes;
uint16_t CClock::ms_nGameClockSeconds;
uint8_t CClock::ms_Stored_nGameClockHours;
uint8_t CClock::ms_Stored_nGameClockMinutes;
uint16_t CClock::ms_Stored_nGameClockSeconds;
uint32_t CClock::ms_nMillisecondsPerGameMinute;
uint32_t CClock::ms_nLastClockTick;
bool CClock::ms_bClockHasBeenStored;

bool gbFreezeTime;

void CClock::Initialise(uint32_t scale)
{
	debug("Initialising CClock...\n");
	ms_nGameClockHours = 12;
	ms_nGameClockMinutes = 0;
	ms_nGameClockSeconds = 0;
	ms_nMillisecondsPerGameMinute = scale;
	ms_nLastClockTick = CTimer::GetTimeInMilliseconds();
	ms_bClockHasBeenStored = false;
	debug("CClock ready\n");
	VarConsole.Add("Time (hour of day)", &ms_nGameClockHours, 1, 0, 23, true);
	VarConsole.Add("Freeze time", &gbFreezeTime, true);
}

void CClock::Update()
{
	if (CPad::GetPad(1)->GetRightShoulder1())
	{
		ms_nGameClockMinutes += 8;
		ms_nLastClockTick = CTimer::GetTimeInMilliseconds();

		if (ms_nGameClockMinutes >= 60)
		{
			ms_nGameClockHours++;
			ms_nGameClockMinutes = 0;
			if (ms_nGameClockHours >= 24)
				ms_nGameClockHours = 0;
		}
	}
	else if (gbFreezeTime)
		ms_nLastClockTick = CTimer::GetTimeInMilliseconds();
	else if (CTimer::GetTimeInMilliseconds() - ms_nLastClockTick > ms_nMillisecondsPerGameMinute || gbFastTime)
	{
		ms_nGameClockMinutes++;
		ms_nLastClockTick += ms_nMillisecondsPerGameMinute;

		if (gbFastTime)
			ms_nLastClockTick = CTimer::GetTimeInMilliseconds();

		if (ms_nGameClockMinutes >= 60)
		{
			ms_nGameClockHours++;
			ms_nGameClockMinutes = 0;
			if (ms_nGameClockHours >= 24)
			{
				CStats::DaysPassed++;
				ms_nGameClockHours = 0;
			}
		}
	}
	ms_nGameClockSeconds = 60 * (CTimer::GetTimeInMilliseconds() - ms_nLastClockTick) / ms_nMillisecondsPerGameMinute;
}

void CClock::SetGameClock(uint8_t h, uint8_t m)
{
	while (m >= 60)
	{
		m -= 60;
		h++;
	}
	ms_nGameClockMinutes = m;
	while (h >= 24)
		h -= 24;
	ms_nGameClockHours = h;
	ms_nGameClockSeconds = 0;
	ms_nLastClockTick = CTimer::GetTimeInMilliseconds();
}

int32_t CClock::GetGameClockMinutesUntil(uint8_t h, uint8_t m)
{
	int32_t now, then;
	now = ms_nGameClockHours * 60 + ms_nGameClockMinutes;
	then = h * 60 + m;
	if (then < now)
		then += 24 * 60;
	return then - now;
}

bool CClock::GetIsTimeInRange(uint8_t h1, uint8_t h2)
{
	if (h1 > h2)
		return ms_nGameClockHours >= h1 || ms_nGameClockHours < h2;
	else
		return ms_nGameClockHours >= h1 && ms_nGameClockHours < h2;
}

void CClock::StoreClock()
{
	ms_Stored_nGameClockHours = ms_nGameClockHours;
	ms_Stored_nGameClockMinutes = ms_nGameClockMinutes;
	ms_Stored_nGameClockSeconds = ms_nGameClockSeconds;
	ms_bClockHasBeenStored = true;
}

void CClock::RestoreClock()
{
	ms_nGameClockHours = ms_Stored_nGameClockHours;
	ms_nGameClockMinutes = ms_Stored_nGameClockMinutes;
	ms_nGameClockSeconds = ms_Stored_nGameClockSeconds;
}
