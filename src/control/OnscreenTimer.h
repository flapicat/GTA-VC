#pragma once

enum
{
	COUNTER_DISPLAY_NUMBER,
	COUNTER_DISPLAY_BAR,
};

class COnscreenTimerEntry
{
public:
	uint32_t m_nClockOffset;
	char m_aClockText[10];
	char m_aClockBuffer[40];
	bool m_bClockProcessed;
	bool m_bClockGoingDown;

	void Process();
	void ProcessForDisplayClock();
};

VALIDATE_SIZE(COnscreenTimerEntry, 0x3C);

class COnscreenCounterEntry
{
public:
	uint32_t m_nCounterOffset;
	char m_aCounterText[10];
	uint16_t m_nType;
	char m_aCounterBuffer[40];
	bool m_bCounterProcessed;

	void ProcessForDisplayCounter();
};

VALIDATE_SIZE(COnscreenCounterEntry, 0x3C);

class COnscreenTimer
{
public:
	COnscreenTimerEntry m_sClocks[NUMONSCREENCLOCKS];
	COnscreenCounterEntry m_sCounters[NUMONSCREENCOUNTERS];
	bool m_bProcessed;
	bool m_bDisabled;

	void Init();
	void Process();
	void ProcessForDisplay();

	void ClearCounter(uint32_t offset);
	void ClearClock(uint32_t offset);

	void AddCounter(uint32_t offset, uint16_t type, char* text, uint16_t pos);
	void AddClock(uint32_t offset, char* text, bool bGoingDown);
};

VALIDATE_SIZE(COnscreenTimer, 0xF4);
