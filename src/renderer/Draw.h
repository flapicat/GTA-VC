#pragma once

enum eAspectRatio
{
	// Make sure these work the same as FrontEndMenuManager.m_PrefsUseWideScreen
	// without widescreen support
	AR_AUTO,
	AR_4_3,
	AR_5_4,
	AR_16_10,
	AR_16_9,
	AR_21_9,

	AR_MAX,
};

class CDraw
{
private:
	static float ms_fNearClipZ;
	static float ms_fFarClipZ;
	static float ms_fFOV;
	// we use this variable to scale a lot of 2D elements
	// so better cache it
	static float ms_fAspectRatio;
	// similar thing for 3D rendering
	static float ms_fScaledFOV;

public:
	static float ms_fLODDistance; // set but unused?

	static uint8_t FadeValue;
	static uint8_t FadeRed;
	static uint8_t FadeGreen;
	static uint8_t FadeBlue;

	static bool ms_bProperScaling;
	static bool ms_bFixRadar;
	static bool ms_bFixSprites;

	static void SetNearClipZ(float nearclip) { ms_fNearClipZ = nearclip; }
	static float GetNearClipZ() { return ms_fNearClipZ; }
	static void SetFarClipZ(float farclip) { ms_fFarClipZ = farclip; }
	static float GetFarClipZ() { return ms_fFarClipZ; }

	static void SetFOV(float fov);
	static float GetFOV() { return ms_fFOV; }
	static float GetScaledFOV() { return ms_fScaledFOV; }

	static float CalculateAspectRatio();
	static float ConvertFOV(float fov);
	static float GetAspectRatio() { return ms_fAspectRatio; }
	static void SetAspectRatio(float ratio) { ms_fAspectRatio = ratio; }
	static float ScaleY(float y);
};
