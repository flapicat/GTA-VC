#include "common.h"

#include <stdio.h>
#include <math.h>
#include <ctype.h>
#include <string.h>

#include "rwcore.h"

#include "skeleton.h"
#include "platform.h"
#include "main.h"
#include "MemoryHeap.h"

RsGlobalType RsGlobal;

/*
 *****************************************************************************
 */
RwBool RsInitialize()
{
	/*
	 * Initialize Platform independent data...
	 */
	RwBool result;

	RsGlobal.appName = RWSTRING("GTA: Vice City");
	RsGlobal.maximumWidth = DEFAULT_SCREEN_WIDTH;
	RsGlobal.maximumHeight = DEFAULT_SCREEN_HEIGHT;
	RsGlobal.width = DEFAULT_SCREEN_WIDTH;
	RsGlobal.height = DEFAULT_SCREEN_HEIGHT;

	RsGlobal.maxFPS = 30;

	RsGlobal.quit = FALSE;

	result = psInitialize();

	return result;
}
