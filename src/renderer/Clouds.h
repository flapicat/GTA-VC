#pragma once

class CClouds
{
public:
	static float CloudRotation;
	static uint32_t IndividualRotation;

	static float ms_cameraRoll;
	static float ms_horizonZ;
	static float ms_HorizonTilt;
	static CRGBA ms_colourTop;
	static CRGBA ms_colourBottom;
	static CRGBA ms_colourBkGrd;

	static void Init();
	static void Shutdown();
	static void Update();
	static void Render();
	static void RenderBackground(int16_t topred, int16_t topgreen, int16_t topblue, int16_t botred, int16_t botgreen, int16_t botblue, int16_t alpha);
	static void RenderHorizon();
};
