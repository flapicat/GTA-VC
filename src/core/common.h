#pragma once

#define _CRT_SECURE_NO_WARNINGS
#define _USE_MATH_DEFINES
#pragma warning(disable : 4244) // int to float
#pragma warning(disable : 4800) // int to bool
#pragma warning(disable : 4838) // narrowing conversion
#pragma warning(disable : 4996) // POSIX names

#include <cstdint>
#include <string.h>
#include <math.h>

#undef WITHD3D
#undef WITHDINPUT

#if defined(WITHWINDOWS) && !defined(_INC_WINDOWS)
#include <windows.h>
#endif

#ifdef WITHD3D
#define WITH_D3D // librw includes d3d9 itself via this right now
#endif

#ifdef WITHDINPUT
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>
#endif

#include <rwcore.h>
#include <rpworld.h>

// gotta put this somewhere
#define STREAMPOS(str) ((str)->tell())
#define STREAMFILE(str) (((rw::StreamFile*)(str))->file)
#define HIERNODEINFO(hier) ((hier)->nodeInfo)
#define HIERNODEID(hier, i) ((hier)->nodeInfo[i].id)
#define HANIMFRAME(anim, i) ((RwUInt8*)(anim)->keyframes + (i) * (anim)->interpInfo->animKeyFrameSize)

#ifdef RWHALFPIXEL
#define HALFPX (0.5f)
#else
#define HALFPX (0.0f)
#endif

#define rwVENDORID_ROCKSTAR 0x0253F2

#define Max(a, b) ((a) > (b) ? (a) : (b))
#define Min(a, b) ((a) < (b) ? (a) : (b))

// Use this to add const that wasn't there in the original code
#define Const const

// hardcode ucs-2
typedef uint16_t wchar;

typedef uint8_t bool8;
typedef uint16_t bool16;
typedef uint32_t bool32;

typedef ptrdiff_t ssize_t;

#include "config.h"

#include <rphanim.h>
#include <rpskin.h>

#ifdef __GNUC__
#define TYPEALIGN(n) __attribute__((aligned(n)))
#else
#define TYPEALIGN(n) __declspec(align(n))
#endif

#define ALIGNPTR(p) (void*)((((uintptr_t)(void*)p) + sizeof(void*) - 1) & ~(sizeof(void*) - 1))

// PDP-10 like byte functions
#define MASK(p, s) (((1 << (s)) - 1) << (p))
inline uint32_t dpb(uint32_t b, uint32_t p, uint32_t s, uint32_t w)
{
	uint32_t m = MASK(p, s);
	return (w & ~m) | ((b << p) & m);
}
inline uint32_t ldb(uint32_t p, uint32_t s, uint32_t w)
{
	return w >> p & (1 << s) - 1;
}

#include "skeleton.h"
#include "Draw.h"

#ifdef FORCE_PC_SCALING
#define DEFAULT_SCREEN_WIDTH (640)
#define DEFAULT_SCREEN_HEIGHT (448)
#else
#define DEFAULT_SCREEN_WIDTH (640)
#define DEFAULT_SCREEN_HEIGHT (480)
#endif

#define DEFAULT_ASPECT_RATIO (4.0f / 3.0f)
#define DEFAULT_VIEWWINDOW (0.7f)

// game uses maximumWidth/Height, but this probably won't work
// with RW windowed mode
#define SCREEN_WIDTH ((float)RsGlobal.width)
#define SCREEN_HEIGHT ((float)RsGlobal.height)

#define SCREEN_HEIGHT_PAL ((float)512)
#define SCREEN_HEIGHT_NTSC ((float)448)

#define SCREEN_ASPECT_RATIO (CDraw::GetAspectRatio())
#define SCREEN_VIEWWINDOW (Tan(DEGTORAD(CDraw::GetScaledFOV() * 0.5f)))

// This scales from PS2 pixel coordinates to the real resolution
#define SCREEN_STRETCH_X(a) ((a) * (float)SCREEN_WIDTH / DEFAULT_SCREEN_WIDTH)
#define SCREEN_STRETCH_Y(a) ((a) * (float)SCREEN_HEIGHT / DEFAULT_SCREEN_HEIGHT)
#define SCREEN_STRETCH_FROM_RIGHT(a) (SCREEN_WIDTH - SCREEN_STRETCH_X(a))
#define SCREEN_STRETCH_FROM_BOTTOM(a) (SCREEN_HEIGHT - SCREEN_STRETCH_Y(a))

// This scales from PS2 pixel coordinates while optionally maintaining the aspect ratio
#define SCREEN_SCALE_X(a) SCREEN_SCALE_AR(SCREEN_STRETCH_X(a))
#define SCREEN_SCALE_Y(a) SCREEN_STRETCH_Y(a)
#define SCREEN_SCALE_FROM_RIGHT(a) (SCREEN_WIDTH - SCREEN_SCALE_X(a))
#define SCREEN_SCALE_FROM_BOTTOM(a) (SCREEN_HEIGHT - SCREEN_SCALE_Y(a))

#define SCREEN_SCALE_AR(a) ((a) * DEFAULT_ASPECT_RATIO / SCREEN_ASPECT_RATIO)
#define SCALE_AND_CENTER_X(x) ((SCREEN_WIDTH == DEFAULT_SCREEN_WIDTH) ? (x) : (SCREEN_WIDTH - SCREEN_SCALE_X(DEFAULT_SCREEN_WIDTH)) / 2 + SCREEN_SCALE_X((x)))
#ifndef FORCE_PC_SCALING
#undef SCREEN_SCALE_Y
#define SCREEN_SCALE_Y(a) CDraw::ScaleY(SCREEN_STRETCH_Y(a))
#endif

#include "maths.h"
#include "Vector.h"
#define CVUVECTOR CVector
#include "Vector2D.h"
#include "Matrix.h"
#include "Rect.h"

class CRGBA
{
public:
	union
	{
		uint32_t color32;
		struct
		{
			uint8_t r, g, b, a;
		};
		struct
		{
			uint8_t red, green, blue, alpha;
		};
#ifdef RWCORE_H
		struct
		{
			RwRGBA rwRGBA;
		};
#endif
	};

	CRGBA() {}
	CRGBA(uint8_t r, uint8_t g, uint8_t b, uint8_t a) : r(r), g(g), b(b), a(a) {}

	bool operator==(const CRGBA& right) { return this->r == right.r && this->g == right.g && this->b == right.b && this->a == right.a; }

	bool operator!=(const CRGBA& right) { return !(*this == right); }

	CRGBA& operator=(const CRGBA& right)
	{
		this->r = right.r;
		this->g = right.g;
		this->b = right.b;
		this->a = right.a;
		return *this;
	}
#ifdef RWCORE_H
	operator RwRGBA&(void) { return rwRGBA; }

	operator RwRGBA*(void) { return &rwRGBA; }

	operator RwRGBA(void) const { return rwRGBA; }

	CRGBA& operator=(const RwRGBA& right)
	{
		this->r = right.red;
		this->g = right.green;
		this->b = right.blue;
		this->a = right.alpha;
		return *this;
	}
#endif
};

extern int strcasecmp(const char* str1, const char* str2);
extern int strncasecmp(const char* str1, const char* str2, size_t len);

extern wchar* AllocUnicode(const char* src);

#define Clamp(v, low, high) ((v) < (low) ? (low) : (v) > (high) ? (high) : (v))

#define Clamp2(v, center, radius) ((v) > (center) ? Min(v, center + radius) : Max(v, center - radius))

inline float sq(float x)
{
	return x * x;
}
#define SQR(x) ((x) * (x))

#define PI (float)M_PI
#define TWOPI (PI * 2)
#define HALFPI (PI / 2)
#define DEGTORAD(x) ((x) * PI / 180.0f)
#define RADTODEG(x) ((x) * 180.0f / PI)

#define MYRAND_MAX 65535

int myrand();
void mysrand(unsigned int seed);

void re3_debug(const char* format, ...);
void re3_trace(const char* filename, unsigned int lineno, const char* func, const char* format, ...);
void re3_assert(const char* expr, const char* filename, unsigned int lineno, const char* func);
void re3_usererror(const char* format, ...);

#define DEBUGBREAK() __debugbreak();

// Switch to enable development messages.
#define DEV(f, ...) re3_debug("[DEV]: " f, ##__VA_ARGS__)

#define debug(f, ...) re3_debug("[DBG]: " f, ##__VA_ARGS__)
#define Error(f, ...) re3_debug("[ERROR]: " f, ##__VA_ARGS__)
#define TRACE(f, ...) re3_trace(__FILE__, __LINE__, __FUNCTION__, f, ##__VA_ARGS__)
#define USERERROR(f, ...) re3_usererror(f, ##__VA_ARGS__)

#define assert(_Expression) (void)((!!(_Expression)) || (re3_assert(#_Expression, __FILE__, __LINE__, __FUNCTION__), 0))
#define ASSERT assert

#define _TODO(x)
#define _TODOCONST(x) (x)

#define VALIDATE_SIZE(struc, size)
#define VALIDATE_OFFSET(struc, member, offset) static_assert(offsetof(struc, member) == offset, "The offset of " #member " in " #struc " is not " #offset "...")

#define PERCENT(x, p) ((float(x) * (float(p) / 100.0f)))
#define ARRAY_SIZE(array) (sizeof(array) / sizeof(array[0]))
#define BIT(num) (1 << (num))

#define ABS(a) (((a) < 0) ? (-(a)) : (a))
#define norm(value, min, max) (((value) < (min)) ? 0 : (((value) > (max)) ? 1 : (((value) - (min)) / ((max) - (min)))))
#define lerp(norm, min, max) ((norm) * ((max) - (min)) + (min))

#define STRINGIFY(x) #x
#define STR(x) STRINGIFY(x)
#define CONCAT_(x, y) x##y
#define CONCAT(x, y) CONCAT_(x, y)
