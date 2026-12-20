#pragma once

class CCredits
{
	static bool bCreditsGoing;
	static uint32_t CreditsStartTime;

public:
	static void Init();
	static void Start();
	static void Stop();
	static bool AreCreditsDone();
	static void Render();
	static void PrintCreditSpace(float space, uint32_t& line);
	static void PrintCreditText(float scaleX, float scaleY, wchar* text, uint32_t& lineoffset, float scrolloffset);
};
