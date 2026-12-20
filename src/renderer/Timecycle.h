#pragma once

class CTimeCycle
{
	static uint8_t m_nAmbientRed[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nAmbientGreen[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nAmbientBlue[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nAmbientRed_Obj[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nAmbientGreen_Obj[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nAmbientBlue_Obj[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nAmbientRed_Bl[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nAmbientGreen_Bl[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nAmbientBlue_Bl[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nAmbientRed_Obj_Bl[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nAmbientGreen_Obj_Bl[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nAmbientBlue_Obj_Bl[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nDirectionalRed[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nDirectionalGreen[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nDirectionalBlue[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nSkyTopRed[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nSkyTopGreen[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nSkyTopBlue[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nSkyBottomRed[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nSkyBottomGreen[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nSkyBottomBlue[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nSunCoreRed[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nSunCoreGreen[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nSunCoreBlue[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nSunCoronaRed[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nSunCoronaGreen[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nSunCoronaBlue[NUMHOURS][NUMWEATHERS];
	static int8_t m_fSunSize[NUMHOURS][NUMWEATHERS];
	static int8_t m_fSpriteSize[NUMHOURS][NUMWEATHERS];
	static int8_t m_fSpriteBrightness[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nShadowStrength[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nLightShadowStrength[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nPoleShadowStrength[NUMHOURS][NUMWEATHERS];
	static int16_t m_fFogStart[NUMHOURS][NUMWEATHERS];
	static int16_t m_fFarClip[NUMHOURS][NUMWEATHERS];
	static uint8_t m_fLightsOnGroundBrightness[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nLowCloudsRed[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nLowCloudsGreen[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nLowCloudsBlue[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nFluffyCloudsTopRed[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nFluffyCloudsTopGreen[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nFluffyCloudsTopBlue[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nFluffyCloudsBottomRed[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nFluffyCloudsBottomGreen[NUMHOURS][NUMWEATHERS];
	static uint8_t m_nFluffyCloudsBottomBlue[NUMHOURS][NUMWEATHERS];
	static uint8_t m_fBlurRed[NUMHOURS][NUMWEATHERS];
	static uint8_t m_fBlurGreen[NUMHOURS][NUMWEATHERS];
	static uint8_t m_fBlurBlue[NUMHOURS][NUMWEATHERS];
	static uint8_t m_fWaterRed[NUMHOURS][NUMWEATHERS];
	static uint8_t m_fWaterGreen[NUMHOURS][NUMWEATHERS];
	static uint8_t m_fWaterBlue[NUMHOURS][NUMWEATHERS];
	static uint8_t m_fWaterAlpha[NUMHOURS][NUMWEATHERS];

	static float m_fCurrentAmbientRed;
	static float m_fCurrentAmbientGreen;
	static float m_fCurrentAmbientBlue;
	static float m_fCurrentAmbientRed_Obj;
	static float m_fCurrentAmbientGreen_Obj;
	static float m_fCurrentAmbientBlue_Obj;
	static float m_fCurrentAmbientRed_Bl;
	static float m_fCurrentAmbientGreen_Bl;
	static float m_fCurrentAmbientBlue_Bl;
	static float m_fCurrentAmbientRed_Obj_Bl;
	static float m_fCurrentAmbientGreen_Obj_Bl;
	static float m_fCurrentAmbientBlue_Obj_Bl;
	static float m_fCurrentDirectionalRed;
	static float m_fCurrentDirectionalGreen;
	static float m_fCurrentDirectionalBlue;
	static int32_t m_nCurrentSkyTopRed;
	static int32_t m_nCurrentSkyTopGreen;
	static int32_t m_nCurrentSkyTopBlue;
	static int32_t m_nCurrentSkyBottomRed;
	static int32_t m_nCurrentSkyBottomGreen;
	static int32_t m_nCurrentSkyBottomBlue;
	static int32_t m_nCurrentSunCoreRed;
	static int32_t m_nCurrentSunCoreGreen;
	static int32_t m_nCurrentSunCoreBlue;
	static int32_t m_nCurrentSunCoronaRed;
	static int32_t m_nCurrentSunCoronaGreen;
	static int32_t m_nCurrentSunCoronaBlue;
	static float m_fCurrentSunSize;
	static float m_fCurrentSpriteSize;
	static float m_fCurrentSpriteBrightness;
	static int32_t m_nCurrentShadowStrength;
	static int32_t m_nCurrentLightShadowStrength;
	static int32_t m_nCurrentPoleShadowStrength;
	static float m_fCurrentFogStart;
	static float m_fCurrentFarClip;
	static float m_fCurrentLightsOnGroundBrightness;
	static int32_t m_nCurrentLowCloudsRed;
	static int32_t m_nCurrentLowCloudsGreen;
	static int32_t m_nCurrentLowCloudsBlue;
	static int32_t m_nCurrentFluffyCloudsTopRed;
	static int32_t m_nCurrentFluffyCloudsTopGreen;
	static int32_t m_nCurrentFluffyCloudsTopBlue;
	static int32_t m_nCurrentFluffyCloudsBottomRed;
	static int32_t m_nCurrentFluffyCloudsBottomGreen;
	static int32_t m_nCurrentFluffyCloudsBottomBlue;
	static float m_fCurrentBlurRed;
	static float m_fCurrentBlurGreen;
	static float m_fCurrentBlurBlue;
	static float m_fCurrentWaterRed;
	static float m_fCurrentWaterGreen;
	static float m_fCurrentWaterBlue;
	static float m_fCurrentWaterAlpha;
	static int32_t m_nCurrentFogColourRed;
	static int32_t m_nCurrentFogColourGreen;
	static int32_t m_nCurrentFogColourBlue;

	static int32_t m_FogReduction;

public:
	static int32_t m_bExtraColourOn;
	static int32_t m_ExtraColour;
	static float m_ExtraColourInter;
	static int32_t m_CurrentStoredValue;
	static CVector m_VectorToSun[16];
	static float m_fShadowFrontX[16];
	static float m_fShadowFrontY[16];
	static float m_fShadowSideX[16];
	static float m_fShadowSideY[16];
	static float m_fShadowDisplacementX[16];
	static float m_fShadowDisplacementY[16];

	static float GetAmbientRed() { return m_fCurrentAmbientRed; }
	static float GetAmbientGreen() { return m_fCurrentAmbientGreen; }
	static float GetAmbientBlue() { return m_fCurrentAmbientBlue; }
	static float GetAmbientRed_Obj() { return m_fCurrentAmbientRed_Obj; }
	static float GetAmbientGreen_Obj() { return m_fCurrentAmbientGreen_Obj; }
	static float GetAmbientBlue_Obj() { return m_fCurrentAmbientBlue_Obj; }
	static float GetAmbientRed_Bl() { return m_fCurrentAmbientRed_Bl; }
	static float GetAmbientGreen_Bl() { return m_fCurrentAmbientGreen_Bl; }
	static float GetAmbientBlue_Bl() { return m_fCurrentAmbientBlue_Bl; }
	static float GetAmbientRed_Obj_Bl() { return m_fCurrentAmbientRed_Obj_Bl; }
	static float GetAmbientGreen_Obj_Bl() { return m_fCurrentAmbientGreen_Obj_Bl; }
	static float GetAmbientBlue_Obj_Bl() { return m_fCurrentAmbientBlue_Obj_Bl; }
	static float GetDirectionalRed() { return m_fCurrentDirectionalRed; }
	static float GetDirectionalGreen() { return m_fCurrentDirectionalGreen; }
	static float GetDirectionalBlue() { return m_fCurrentDirectionalBlue; }
	static int32_t GetSkyTopRed() { return m_nCurrentSkyTopRed; }
	static int32_t GetSkyTopGreen() { return m_nCurrentSkyTopGreen; }
	static int32_t GetSkyTopBlue() { return m_nCurrentSkyTopBlue; }
	static int32_t GetSkyBottomRed() { return m_nCurrentSkyBottomRed; }
	static int32_t GetSkyBottomGreen() { return m_nCurrentSkyBottomGreen; }
	static int32_t GetSkyBottomBlue() { return m_nCurrentSkyBottomBlue; }
	static int32_t GetSunCoreRed() { return m_nCurrentSunCoreRed; }
	static int32_t GetSunCoreGreen() { return m_nCurrentSunCoreGreen; }
	static int32_t GetSunCoreBlue() { return m_nCurrentSunCoreBlue; }
	static int32_t GetSunCoronaRed() { return m_nCurrentSunCoronaRed; }
	static int32_t GetSunCoronaGreen() { return m_nCurrentSunCoronaGreen; }
	static int32_t GetSunCoronaBlue() { return m_nCurrentSunCoronaBlue; }
	static float GetSunSize() { return m_fCurrentSunSize; }
	static float GetSpriteBrightness() { return m_fCurrentSpriteBrightness; }
	static float GetSpriteSize() { return m_fCurrentSpriteSize; }
	static int32_t GetShadowStrength() { return m_nCurrentShadowStrength; }
	static int32_t GetLightShadowStrength() { return m_nCurrentLightShadowStrength; }
	static float GetLightOnGroundBrightness() { return m_fCurrentLightsOnGroundBrightness; }
	static float GetFarClip() { return m_fCurrentFarClip; }
	static float GetFogStart() { return m_fCurrentFogStart; }

	static int32_t GetLowCloudsRed() { return m_nCurrentLowCloudsRed; }
	static int32_t GetLowCloudsGreen() { return m_nCurrentLowCloudsGreen; }
	static int32_t GetLowCloudsBlue() { return m_nCurrentLowCloudsBlue; }
	static int32_t GetFluffyCloudsTopRed() { return m_nCurrentFluffyCloudsTopRed; }
	static int32_t GetFluffyCloudsTopGreen() { return m_nCurrentFluffyCloudsTopGreen; }
	static int32_t GetFluffyCloudsTopBlue() { return m_nCurrentFluffyCloudsTopBlue; }
	static int32_t GetFluffyCloudsBottomRed() { return m_nCurrentFluffyCloudsBottomRed; }
	static int32_t GetFluffyCloudsBottomGreen() { return m_nCurrentFluffyCloudsBottomGreen; }
	static int32_t GetFluffyCloudsBottomBlue() { return m_nCurrentFluffyCloudsBottomBlue; }
	static int32_t GetFogRed() { return m_nCurrentFogColourRed; }
	static int32_t GetFogGreen() { return m_nCurrentFogColourGreen; }
	static int32_t GetFogBlue() { return m_nCurrentFogColourBlue; }
	static int32_t GetFogReduction() { return m_FogReduction; }

	static int32_t GetBlurRed() { return m_fCurrentBlurRed; }
	static int32_t GetBlurGreen() { return m_fCurrentBlurGreen; }
	static int32_t GetBlurBlue() { return m_fCurrentBlurBlue; }
	static int32_t GetWaterRed() { return m_fCurrentWaterRed; }
	static int32_t GetWaterGreen() { return m_fCurrentWaterGreen; }
	static int32_t GetWaterBlue() { return m_fCurrentWaterBlue; }
	static int32_t GetWaterAlpha() { return m_fCurrentWaterAlpha; }

	static void Initialise();
	static void Update();
	static float Interpolate(int8_t* a, int8_t* b);
	static float Interpolate(uint8_t* a, uint8_t* b);
	static float Interpolate(int16_t* a, int16_t* b);
	static void StartExtraColour(int32_t c, bool fade);
	static void StopExtraColour(bool fade);
	static CVector& GetSunDirection() { return m_VectorToSun[m_CurrentStoredValue]; }
	static float GetShadowFrontX() { return m_fShadowFrontX[m_CurrentStoredValue]; }
	static float GetShadowFrontY() { return m_fShadowFrontY[m_CurrentStoredValue]; }
	static float GetShadowSideX() { return m_fShadowSideX[m_CurrentStoredValue]; }
	static float GetShadowSideY() { return m_fShadowSideY[m_CurrentStoredValue]; }
	static float GetShadowDisplacementX() { return m_fShadowDisplacementX[m_CurrentStoredValue]; }
	static float GetShadowDisplacementY() { return m_fShadowDisplacementY[m_CurrentStoredValue]; }
};
