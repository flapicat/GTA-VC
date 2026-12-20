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
#include "postfx.h"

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
		if (!CGame::InitialiseRenderWare())
			return false;

		if (s_PostFXWasOpen)
			CPostFX::Open(Scene.camera);
		return true;
	}
	POP_MEMID();

	return false;
}

void Engine::Stop()
{
	// CPostFX's screen buffers and shaders belong to the GL context that is about to be destroyed,
	// so free them now. Left open, CPostFX::Open would free them later, inside the new context,
	// and delete whatever got the same GL ids there (the font textures: black menu text after
	// switching to windowed mode). Start() opens CPostFX again.
	s_PostFXWasOpen = CPostFX::pFrontBuffer != nullptr;
	CPostFX::Close();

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
