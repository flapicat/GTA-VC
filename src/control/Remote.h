#pragma once

class CRemote
{
public:
	static void GivePlayerRemoteControlledCar(float, float, float, float, uint16_t);
	static void TakeRemoteControlledCarFromPlayer(bool blowUp = true);
};
