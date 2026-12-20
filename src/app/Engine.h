#pragma once

// Starting and stopping RenderWare (librw) together with the game's RenderWare-dependent parts.
// Starting also picks the video mode (Window::SelectDevice) and creates the window, so Window calls this
// at startup and again for every video mode change.
class Engine
{
public:
	static bool Start(rw::EngineOpenParams* openParams);
	static void Stop();

private:
	static bool Open(rw::EngineOpenParams* openParams);
	static bool AttachPlugins();

private:
	inline static bool s_PostFXWasOpen = false;
};
