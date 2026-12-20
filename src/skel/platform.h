#pragma once

// Functions that's different on glfw/win etc. but have same signature (but if a function only used in win.cpp you can keep in win.h)

#include "rwcore.h"
#include "skeleton.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

extern RwUInt32 psTimer();

extern RwBool psInitialize();
extern void psTerminate();

extern RwImage* psGrabScreen(RwCamera* camera);

extern void psMouseSetPos(RwV2d* pos);

extern RwMemoryFunctions* psGetMemoryFunctions();

/* install the platform specific file system */
extern RwBool psInstallFileSystem();

/* Handle native texture support */
extern RwBool psNativeTextureSupport();

extern void _InputTranslateShiftKeyUpDown(RsKeyCodes* rs);
extern long _InputInitialiseMouse(bool exclusive); // returns HRESULT on Windows actually
extern void _InputShutdownMouse();
extern bool _InputMouseNeedsExclusive();
extern void _InputInitialiseJoys();

extern void HandleExit();

extern void InitialiseLanguage();

#ifdef __cplusplus
}
#endif /* __cplusplus */
