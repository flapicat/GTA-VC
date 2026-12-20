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
RwBool RsSelectDevice()
{
	return Window::SelectDevice();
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
static RwBool rsPreInitCommandLine(RwChar* arg)
{
	if (!strcmp(arg, RWSTRING("-animviewer")))
	{
		gbModelViewer = TRUE;

		return TRUE;
	}
	return FALSE;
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
RsEventStatus RsEventHandler(RsEvent event, void* param)
{
	RsEventStatus result;
	RsEventStatus es;

	/*
	 * Give the application an opportunity to override any events...
	 */
	es = AppEventHandler(event, param);

	/*
	 * We never allow the app to replace the quit behaviour,
	 * only to intercept...
	 */
	if (event == rsQUITAPP)
	{
		/*
		 * Set the flag which causes the event loop to exit...
		 */
		RsGlobal.quit = TRUE;
	}

	if (es == rsEVENTNOTPROCESSED)
	{
		switch (event)
		{
			case rsSELECTDEVICE:
				result = (RsSelectDevice() ? rsEVENTPROCESSED : rsEVENTERROR);
				break;

			case rsPREINITCOMMANDLINE:
				result = (rsPreInitCommandLine((RwChar*)param) ? rsEVENTPROCESSED : rsEVENTERROR);
				break;
			case rsRWTERMINATE:
				RsRwTerminate();
				result = (rsEVENTPROCESSED);
				break;

			case rsRWINITIALIZE:
				result = (RsRwInitialize(param) ? rsEVENTPROCESSED : rsEVENTERROR);
				break;

			case rsINITIALIZE:
				result = (RsInitialize() ? rsEVENTPROCESSED : rsEVENTERROR);
				break;

			default:
				result = (es);
				break;
		}
	}
	else
	{
		result = (es);
	}

	return result;
}

/*
 *****************************************************************************
 */
void RsRwTerminate()
{
	/* Close RenderWare */

	RwEngineStop();
	RwEngineClose();
	RwEngineTerm();

	return;
}

/*
 *****************************************************************************
 */
RwBool RsRwInitialize(void* displayID)
{
	RwEngineOpenParams openParams;

	/*
	 * Start RenderWare...
	 */

	if (!RwEngineInit(nullptr, 0, rsRESOURCESDEFAULTARENASIZE))
	{
		return (FALSE);
	}

	/*
	 * Attach all plugins...
	 */
	if (RsEventHandler(rsPLUGINATTACH, nullptr) == rsEVENTERROR)
	{
		return (FALSE);
	}

	/*
	 * Attach input devices...
	 */
	if (RsEventHandler(rsINPUTDEVICEATTACH, nullptr) == rsEVENTERROR)
	{
		return (FALSE);
	}

	openParams.displayID = displayID;

	if (!RwEngineOpen(&openParams))
	{
		RwEngineTerm();
		return (FALSE);
	}

	if (RsEventHandler(rsSELECTDEVICE, displayID) == rsEVENTERROR)
	{
		RwEngineClose();
		RwEngineTerm();
		return (FALSE);
	}

	if (!RwEngineStart())
	{
		RwEngineClose();
		RwEngineTerm();
		return (FALSE);
	}

	RwTextureSetAutoMipmapping(TRUE);
	RwTextureSetMipmapping(FALSE);

	return TRUE;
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
