#pragma once

#include "Sprite2d.h"

void AsciiToUnicode(const char* src, wchar* dst);
void UnicodeStrcpy(wchar* dst, const wchar* src);
void UnicodeStrcat(wchar* dst, wchar* append);
int UnicodeStrlen(const wchar* str);
void UnicodeMakeUpperCase(wchar* dst, const wchar* src);

struct CFontDetails
{
	CRGBA color;
	float scaleX;
	float scaleY;
	float slant;
	float slantRefX;
	float slantRefY;
	bool8 justify;
	bool8 centre;
	bool8 rightJustify;
	bool8 background;
	bool8 backgroundOnlyText;
	bool8 proportional;
	bool8 bIsShadow;
	bool8 bFlash;
	bool8 bBold;
	float alphaFade;
	CRGBA backgroundColor;
	float wrapX;
	float centreSize;
	float rightJustifyWrap;
	int16_t style;
	bool8 bFontHalfTexture;
	uint32_t bank;
	int16_t dropShadowPosition;
	CRGBA dropColor;
	bool8 bFlashState;
	int nFlashTimer;
	bool8 anonymous_23;
	uint32_t anonymous_25;
};

struct CFontRenderState
{
	uint32_t anonymous_0;
	float fTextPosX;
	float fTextPosY;
	float scaleX;
	float scaleY;
	CRGBA color;
	float fExtraSpace;
	float slant;
	float slantRefX;
	float slantRefY;
	bool8 bIsShadow;
	bool8 bFontHalfTexture;
	bool8 proportional;
	bool8 anonymous_14;
	int16_t style;
};

class CSprite2d;

enum
{
	FONT_BANK,
	FONT_STANDARD,
	FONT_HEADING,
	FONT_JAPANESE,
	MAX_FONTS = FONT_HEADING
};

enum
{
	ALIGN_LEFT,
	ALIGN_CENTER,
	ALIGN_RIGHT,
};

enum
{
	FONT_LANGSET_EFIGS,
	FONT_LANGSET_RUSSIAN,
	FONT_LANGSET_POLISH,
	FONT_LANGSET_JAPANESE,
	LANGSET_MAX
};

#define FONT_LOCALE(style) (CFont::IsJapanese() ? FONT_JAPANESE : style)

enum
{
	BUTTON_NONE = -1,
	BUTTON_UP,
	BUTTON_DOWN,
	BUTTON_LEFT,
	BUTTON_RIGHT,
	BUTTON_CROSS,
	BUTTON_CIRCLE,
	BUTTON_SQUARE,
	BUTTON_TRIANGLE,
	BUTTON_L1,
	BUTTON_L2,
	BUTTON_L3,
	BUTTON_R1,
	BUTTON_R2,
	BUTTON_R3,
	BUTTON_RSTICK_UP,
	BUTTON_RSTICK_DOWN,
	BUTTON_RSTICK_LEFT,
	BUTTON_RSTICK_RIGHT,
	MAX_BUTTON_ICONS
};

class CFont
{
	static int16_t Size[LANGSET_MAX][MAX_FONTS][210];
	static uint8_t LanguageSet;
	static int32_t Slot;
	static bool16 NewLine;

public:
	static CSprite2d Sprite[MAX_FONTS];
	static CFontDetails Details;
	static CFontRenderState RenderState;

	static int32_t ButtonsSlot;
	static CSprite2d ButtonSprite[MAX_BUTTON_ICONS];
	static int PS2Symbol;

	static void LoadButtons(const char* txdPath);
	static void DrawButton(float x, float y);

	static void Initialise();
	static void Shutdown();
	static void InitPerFrame();
	static void PrintChar(float x, float y, wchar c);
	static void PrintString(float x, float y, wchar* s);
	static int GetNumberLines(float xstart, float ystart, wchar* s);
	static void GetTextRect(CRect* rect, float xstart, float ystart, wchar* s);
	//#ifdef MORE_LANGUAGES
	//	static bool PrintString(float x, float y, wchar *start, wchar* &end, float spwidth, float japX);
	//#else
	static void PrintString(float x, float y, uint32_t, wchar* start, wchar* end, float spwidth);
	//#endif
	static void PrintStringFromBottom(float x, float y, wchar* str);
	static float GetCharacterWidth(wchar c);
	static float GetCharacterSize(wchar c);
	static float GetStringWidth(wchar* s, bool spaces = false);
	static float GetStringWidth_Jap(wchar* s);
	static uint16_t* GetNextSpace(wchar* s);
	//#ifdef MORE_LANGUAGES
	//	static uint16_t *ParseToken(wchar *s, bool japShit = false);
	//#else
	static uint16_t* ParseToken(wchar* s);
	static uint16_t* ParseToken(wchar* s, CRGBA& color, bool& flash, bool& bold);
	//#endif
	static void DrawFonts();
	static void RenderFontBuffer();
	static uint16_t character_code(uint8_t c);

	static void SetScale(float x, float y);
	static void SetSlantRefPoint(float x, float y);
	static void SetSlant(float s);
	static void SetJustifyOn();
	static void SetJustifyOff();
	static void SetRightJustifyOn();
	static void SetRightJustifyOff();
	static void SetCentreOn();
	static void SetCentreOff();
	static void SetWrapx(float x);
	static void SetCentreSize(float s);
	static void SetBackgroundOn();
	static void SetBackgroundOff();
	static void SetBackGroundOnlyTextOn();
	static void SetBackGroundOnlyTextOff();
	static void SetPropOn();
	static void SetPropOff();
	static void SetFontStyle(int16_t style);
	static void SetRightJustifyWrap(float wrap);
	static void SetAlphaFade(float fade);
	static void SetDropShadowPosition(int16_t pos);
	static void SetBackgroundColor(CRGBA col);
	static void SetColor(CRGBA col);
	static void SetDropColor(CRGBA col);
	static wchar FindNewCharacter(wchar c);
	static void FilterOutTokensFromString(wchar*);
	static void ReloadFonts(uint8_t set);

	// japanese stuff
	static bool IsAnsiCharacter(wchar* s);
	static bool IsJapanesePunctuation(wchar* str);
	static bool IsJapanese() { return LanguageSet == FONT_LANGSET_JAPANESE; }
	static bool IsJapaneseFont() { return IsJapanese() && (Details.style == FONT_JAPANESE); }
};
