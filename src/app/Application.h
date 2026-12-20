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

	static Application& Get() { return *s_Instance; }

private:
	// One session = from (re)start until quit or a restart request (new game / load game)
	void RunSession();
	void BeginSession();
	void TryReactivate();
	void Restart();
	void ReloadSavedGame();
	void RestartGame();

	// Game state machine, one function per state
	void UpdateState();
	void InitOnce();
	void InitFrontend();
	void UpdateFrontend();
	void InitPlaying();
	void UpdatePlaying();

private:
	inline static Application* s_Instance = nullptr;
};
