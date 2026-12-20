#pragma once

class CClock
{
public:
	static uint8_t ms_nGameClockHours;
	static uint8_t ms_nGameClockMinutes;
	static uint16_t ms_nGameClockSeconds;
	static uint8_t ms_Stored_nGameClockHours;
	static uint8_t ms_Stored_nGameClockMinutes;
	static uint16_t ms_Stored_nGameClockSeconds;
	static uint32_t ms_nMillisecondsPerGameMinute;
	static uint32_t ms_nLastClockTick;
	static bool ms_bClockHasBeenStored;

	static void Initialise(uint32_t scale);
	static void Update();
	static void SetGameClock(uint8_t h, uint8_t m);
	static int32_t GetGameClockMinutesUntil(uint8_t h, uint8_t m);
	static bool GetIsTimeInRange(uint8_t h1, uint8_t h2);
	static void StoreClock();
	static void RestoreClock();

	static uint8_t GetHours() { return ms_nGameClockHours; }
	static uint8_t GetMinutes() { return ms_nGameClockMinutes; }
	static int16_t GetSeconds() { return ms_nGameClockSeconds; }

	static uint8_t& GetHoursRef() { return ms_nGameClockHours; }
	static uint8_t& GetMinutesRef() { return ms_nGameClockMinutes; }
};
