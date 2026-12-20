#pragma once

// State and helpers owned by glfw.cpp that the Application class uses.
// Temporary: these move into an Input class in the next refactoring step.

extern RwBool RwInitialised;

void initkeymap();
RwChar** CommandLineToArgv(RwChar* cmdLine, RwInt32* argCount);
void psPostRWinit();
void _InputShutdownMouse();
