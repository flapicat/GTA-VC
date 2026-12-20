#include "common.h"
#include "crossplatform.h"
#include "FileMgr.h"

// Codes compatible with Windows and Linux

// Compatible with Linux/POSIX and MinGW on Windows

// Because wchar length differs between platforms.
wchar* AllocUnicode(const char* src)
{
	wchar* dst = (wchar*)malloc(strlen(src) * 2 + 2);
	wchar* i = dst;
	while ((*i++ = (unsigned char)*src++) != '\0')
		;
	return dst;
}

// Funcs/features from Windows that we need on other platforms
