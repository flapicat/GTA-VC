#pragma once

// State and helpers owned by glfw.cpp that the Application class uses.
// Temporary: these move into Window / Input classes in the next refactoring steps.

extern rw::EngineOpenParams openParams;

extern RwBool ForegroundApp;
extern RwBool WindowIconified;
extern RwBool RwInitialised;
extern RwBool defaultFullscreenRes;
extern RwInt32 GcurSelVM;

void initkeymap();
RwChar** CommandLineToArgv(RwChar* cmdLine, RwInt32* argCount);
void psPostRWinit();
RwBool _psFreeVideoModeList();
void centreMouseForDesktop();
void _InputShutdownMouse();
