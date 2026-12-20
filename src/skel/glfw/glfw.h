#pragma once

// State and helpers owned by glfw.cpp that the Application class uses.

extern RwBool RwInitialised;

RwChar** CommandLineToArgv(RwChar* cmdLine, RwInt32* argCount);
