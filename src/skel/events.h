#pragma once

#include <rwcore.h>
#include "skeleton.h"

// Key and joystick button presses from Input, applied to CPad's keyboard / joystick state
RsEventStatus HandleKeyDown(RsKeyStatus* keyStatus);
RsEventStatus HandleKeyUp(RsKeyStatus* keyStatus);
RsEventStatus HandlePadButtonDown(RsPadButtonStatus* padButtonStatus);
RsEventStatus HandlePadButtonUp(RsPadButtonStatus* padButtonStatus);
