#pragma once

class CConsole
{
	enum
	{
		MAX_LINES = 8, // BUG? only shows 7
		MAX_STR_LEN = 40,
	};

	uint8_t m_nLineCount;
	uint8_t m_nCurrentLine;
	wchar Buffers[MAX_LINES][MAX_STR_LEN];
	uint32_t m_aTimer[MAX_LINES];
	uint8_t m_aRed[MAX_LINES];
	uint8_t m_aGreen[MAX_LINES];
	uint8_t m_aBlue[MAX_LINES];

public:
	void AddLine(char* s, uint8_t r, uint8_t g, uint8_t b);
	void AddOneLine(char* s, uint8_t r, uint8_t g, uint8_t b);
	void Display();
	void Init()
	{
		m_nCurrentLine = 0;
		m_nLineCount = 0;
	}
};

extern CConsole TheConsole;

void cprintf(char*, ...);
