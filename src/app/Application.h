#pragma once
#include <Windows.h>

#define CMDSTR LPSTR

class Application
{
public:
	Application() = default;
	~Application() = default;

	bool Init(HINSTANCE instance, CMDSTR cmdLine);
	void Run();
	void Shutdown();

private:
	void UpdateState();
};
