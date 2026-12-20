#include "common.h"
#include "rpmatfx.h"
#include "rphanim.h"
#include "rpskin.h"
#include "rpanisot.h"
#include "skeleton.h"

#include "main.h"
#include "Game.h"
#include "NodeName.h"
#include "VisibilityPlugins.h"
#include "RpAnimBlend.h"
#include "custompipes.h"
#include "debugmenu.h"
#include "VarConsole.h"
#include "MemoryHeap.h"

#include "Window.h"
#include "Engine.h"

bool Engine::Start(rw::EngineOpenParams* openParams)
{
	PUSH_MEMID(MEMID_RENDER);

	VarConsole.Add("Display number of atomics rendered", &bDisplayNumOfAtomicsRendered, true);
	VarConsole.Add("Display posn and framerate", &bDisplayPosn, true);

	if (Open(openParams))
	{
		POP_MEMID();

		DebugMenuInit();
		DebugMenuPopulate();
		return CGame::InitialiseRenderWare();
	}
	POP_MEMID();

	return false;
}

void Engine::Stop()
{
	CGame::ShutdownRenderWare();
	DebugMenuShutdown();

	RwEngineStop();
	RwEngineClose();
	RwEngineTerm();
}

bool Engine::Open(rw::EngineOpenParams* openParams)
{
	RwEngineOpenParams params;

	if (!RwEngineInit(nullptr, 0, rsRESOURCESDEFAULTARENASIZE))
		return false;

	if (!AttachPlugins())
		return false;

	AttachInputDevices();

	params.displayID = openParams;

	if (!RwEngineOpen(&params))
	{
		RwEngineTerm();
		return false;
	}

	if (!Window::SelectDevice())
	{
		RwEngineClose();
		RwEngineTerm();
		return false;
	}

	if (!RwEngineStart())
	{
		RwEngineClose();
		RwEngineTerm();
		return false;
	}

	RwTextureSetAutoMipmapping(TRUE);
	RwTextureSetMipmapping(FALSE);

	return true;
}

bool Engine::AttachPlugins()
{
	if (!RpWorldPluginAttach())
	{
		printf("Couldn't attach world plugin\n");

		return false;
	}

	if (!RpSkinPluginAttach())
	{
		printf("Couldn't attach RpSkin plugin\n");

		return false;
	}
	if (!RpHAnimPluginAttach())
	{
		printf("Couldn't attach RpHAnim plugin\n");

		return false;
	}

	if (!NodeNamePluginAttach())
	{
		printf("Couldn't attach node name plugin\n");

		return false;
	}

	if (!CVisibilityPlugins::PluginAttach())
	{
		printf("Couldn't attach visibility plugins\n");

		return false;
	}

	if (!RpAnimBlendPluginAttach())
	{
		printf("Couldn't attach RpAnimBlend plugin\n");

		return false;
	}

	if (!RpMatFXPluginAttach())
	{
		printf("Couldn't attach RpMatFX plugin\n");

		return false;
	}
	RpAnisotPluginAttach();
	CustomPipes::CustomPipeRegister();

	return true;
}
