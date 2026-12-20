#pragma once

class CPostFX
{
public:
	enum
	{
		POSTFX_OFF,
		POSTFX_SIMPLE,
		POSTFX_NORMAL,
		POSTFX_MOBILE
	};
	static RwRaster* pFrontBuffer;
	static RwRaster* pBackBuffer;
	static bool bJustInitialised;
	static int EffectSwitch;
	static bool BlurOn; // or use CMblur for that?
	static bool MotionBlurOn; // or use CMblur for that?
	static float Intensity;

	// smooth blur color
	enum
	{
		NUMAVERAGE = 20
	};
	static int PrevRed[NUMAVERAGE], AvgRed;
	static int PrevGreen[NUMAVERAGE], AvgGreen;
	static int PrevBlue[NUMAVERAGE], AvgBlue;
	static int PrevAlpha[NUMAVERAGE], AvgAlpha;
	static int Next;
	static int NumValues;

	static void InitOnce();
	static void Open(RwCamera* cam);
	static void Close();
	static void RenderOverlayBlur(RwCamera* cam, int32_t r, int32_t g, int32_t b, int32_t a);
	static void RenderOverlaySniper(RwCamera* cam, int32_t r, int32_t g, int32_t b, int32_t a);
	static void RenderOverlayShader(RwCamera* cam, int32_t r, int32_t g, int32_t b, int32_t a);
	static void RenderMotionBlur(RwCamera* cam, uint32_t blur);
	static void Render(RwCamera* cam, uint32_t red, uint32_t green, uint32_t blue, uint32_t blur, int32_t type, uint32_t bluralpha);
	static void SmoothColor(uint32_t red, uint32_t green, uint32_t blue, uint32_t alpha);
	static bool NeedBackBuffer();
	static bool NeedFrontBuffer(int32_t type);
	static void GetBackBuffer(RwCamera* cam);
	static bool UseBlurColours() { return EffectSwitch != POSTFX_SIMPLE; }
};
