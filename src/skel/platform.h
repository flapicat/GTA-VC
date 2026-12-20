#pragma once

// Functions that's different on glfw/win etc. but have same signature (but if a function only used in win.cpp you can keep in win.h)

#include "rwcore.h"
#include "skeleton.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

extern RwUInt32 psTimer();

extern RwBool psInitialize();

extern RwImage* psGrabScreen(RwCamera* camera);

extern void HandleExit();

extern void InitialiseLanguage();

#ifdef __cplusplus
}
#endif /* __cplusplus */
