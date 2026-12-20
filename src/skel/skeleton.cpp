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
#include "Window.h"
#include "Input.h"

RsGlobalType RsGlobal;

RwUInt32 RsTimer()
{
	return psTimer();
}

/*
 *****************************************************************************
 */
void RsCameraShowRaster(RwCamera* camera)
{
	Window::Present(camera);
}

/*
 *****************************************************************************
 */
RwBool RsCameraBeginUpdate(RwCamera* camera)
{
	return Window::BeginFrame(camera);
}

/*
 *****************************************************************************
 */
RwImage* RsGrabScreen(RwCamera* camera)
{
	return psGrabScreen(camera);
}

/*
 *****************************************************************************
 */
void RsMouseSetPos(RwV2d* pos)
{
	Input::SetMousePos(pos);
}

/*
 *****************************************************************************
 */
RwBool RsInputDeviceAttach(RsInputDeviceType inputDevice, RsInputEventHandler inputEventHandler)
{
	switch (inputDevice)
	{
		case rsKEYBOARD:
		{
			RsGlobal.keyboard.inputEventHandler = inputEventHandler;
			RsGlobal.keyboard.used = TRUE;
			break;
		}
		case rsMOUSE:
		{
			RsGlobal.mouse.inputEventHandler = inputEventHandler;
			RsGlobal.mouse.used = TRUE;
			break;
		}
		case rsPAD:
		{
			RsGlobal.pad.inputEventHandler = inputEventHandler;
			RsGlobal.pad.used = TRUE;
			break;
		}
		default:
		{
			return FALSE;
		}
	}

	return TRUE;
}

/*
 *****************************************************************************
 */
RsEventStatus RsKeyboardEventHandler(RsEvent event, void* param)
{
	if (RsGlobal.keyboard.used)
	{
		return RsGlobal.keyboard.inputEventHandler(event, param);
	}

	return rsEVENTNOTPROCESSED;
}

/*
 *****************************************************************************
 */
RsEventStatus RsPadEventHandler(RsEvent event, void* param)
{
	if (RsGlobal.pad.used)
	{
		return RsGlobal.pad.inputEventHandler(event, param);
	}

	return rsEVENTNOTPROCESSED;
}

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

	/* setup the keyboard */
	RsGlobal.keyboard.inputDeviceType = rsKEYBOARD;
	RsGlobal.keyboard.inputEventHandler = nullptr;
	RsGlobal.keyboard.used = FALSE;

	/* setup the mouse */
	RsGlobal.mouse.inputDeviceType = rsMOUSE;
	RsGlobal.mouse.inputEventHandler = nullptr;
	RsGlobal.mouse.used = FALSE;

	/* setup the pad */
	RsGlobal.pad.inputDeviceType = rsPAD;
	RsGlobal.pad.inputEventHandler = nullptr;
	RsGlobal.pad.used = FALSE;

	result = psInitialize();

	return result;
}
