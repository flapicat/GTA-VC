#pragma warning(push)
#pragma warning(disable : 4005)
#pragma warning(pop)
#define FORCE_PC_SCALING
#include "common.h"
#include "rpanisot.h"
#include "crossplatform.h"
#include "platform.h"

#include "Timer.h"
#include "FileMgr.h"
#include "Pad.h"
#include "main.h"
#include "Directory.h"
#include "Streaming.h"
#include "TxdStore.h"
#include "CdStream.h"
#include "Font.h"
#include "Sprite2d.h"
#include "Text.h"
#include "RwHelper.h"
#include "Frontend.h"

float texLoadTime;
int32_t texNumLoaded;

#define READNATIVE(stream, tex, size) rwNativeTextureHackRead(stream, tex, size)

RwTexture* RwTextureGtaStreamRead(RwStream* stream)
{
	RwUInt32 size, version;
	RwTexture* tex;

	if (!RwStreamFindChunk(stream, rwID_TEXTURENATIVE, &size, &version))
		return nullptr;

	float preloadTime = (float)CTimer::GetCurrentTimeInCycles() / (float)CTimer::GetCyclesPerMillisecond();

	if (!READNATIVE(stream, &tex, size))
		return nullptr;

	if (gGameState == GameState::InitPlaying)
	{
		texLoadTime = (texNumLoaded * texLoadTime + (float)CTimer::GetCurrentTimeInCycles() / (float)CTimer::GetCyclesPerMillisecond() - preloadTime) /
		              (float)(texNumLoaded + 1);
		texNumLoaded++;
	}

	if (tex && RpAnisotGetMaxSupportedMaxAnisotropy() > 1) // BUG? this was RpAnisotTextureGetMaxAnisotropy, but that doesn't make much sense
		RpAnisotTextureSetMaxAnisotropy(tex, RpAnisotGetMaxSupportedMaxAnisotropy());

	return tex;
}

RwTexture* destroyTexture(RwTexture* texture, void* data)
{
	RwTextureDestroy(texture);
	return texture;
}

RwTexDictionary* RwTexDictionaryGtaStreamRead(RwStream* stream)
{
	RwUInt32 size, version;
	RwInt32 numTextures;
	RwTexDictionary* texDict;
	RwTexture* tex;

	if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, &version))
		return nullptr;
	if (RwStreamRead(stream, &numTextures, size) != size)
		return nullptr;

	texDict = RwTexDictionaryCreate();
	if (texDict == nullptr)
		return nullptr;

	while (numTextures--)
	{
		tex = RwTextureGtaStreamRead(stream);
		if (tex == nullptr)
		{
			RwTexDictionaryForAllTextures(texDict, destroyTexture, nullptr);
			RwTexDictionaryDestroy(texDict);
			return nullptr;
		}
		RwTexDictionaryAddTexture(texDict, tex);
	}

	return texDict;
}

static int32_t numberTextures = -1;
static int32_t streamPosition;

RwTexDictionary* RwTexDictionaryGtaStreamRead1(RwStream* stream)
{
	RwUInt32 size, version;
	RwInt32 numTextures;
	RwTexDictionary* texDict;
	RwTexture* tex;

	numberTextures = 0;
	if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, &version))
		return nullptr;
	assert(size == 4);
	if (RwStreamRead(stream, &numTextures, size) != size)
		return nullptr;

	texDict = RwTexDictionaryCreate();
	if (texDict == nullptr)
		return nullptr;

	numberTextures = numTextures / 2;

	while (numTextures > numberTextures)
	{
		numTextures--;

		tex = RwTextureGtaStreamRead(stream);
		if (tex == nullptr)
		{
			RwTexDictionaryForAllTextures(texDict, destroyTexture, nullptr);
			RwTexDictionaryDestroy(texDict);
			return nullptr;
		}
		RwTexDictionaryAddTexture(texDict, tex);
	}

	numberTextures = numTextures;
	streamPosition = STREAMPOS(stream);

	return texDict;
}

RwTexDictionary* RwTexDictionaryGtaStreamRead2(RwStream* stream, RwTexDictionary* texDict)
{
	RwTexture* tex;

	RwStreamSkip(stream, streamPosition - STREAMPOS(stream));

	while (numberTextures--)
	{
		tex = RwTextureGtaStreamRead(stream);
		if (tex == nullptr)
		{
			RwTexDictionaryForAllTextures(texDict, destroyTexture, nullptr);
			RwTexDictionaryDestroy(texDict);
			return nullptr;
		}
		RwTexDictionaryAddTexture(texDict, tex);
	}

	return texDict;
}

#define CAPSVERSION 0

struct GPUcaps
{
	uint32_t version; // so we can force regeneration easily
	uint32_t platform;
	uint32_t subplatform;
	uint32_t dxtSupport;
};

static void GetGPUcaps(GPUcaps* caps)
{
	caps->version = CAPSVERSION;
	caps->platform = rw::platform;
	caps->subplatform = 0;
	caps->dxtSupport = 0;
	// TODO: more later
	caps->subplatform = rw::gl3::gl3Caps.gles;
	caps->dxtSupport = rw::gl3::gl3Caps.dxtSupported;
}

void ReadVideoCardCapsFile(GPUcaps* caps)
{
	memset(caps, 0, sizeof(GPUcaps));

	int32_t file = CFileMgr::OpenFile("DATA\\CAPS.DAT", "rb");
	if (file != 0)
	{
		CFileMgr::Read(file, (char*)&caps->version, 4);
		CFileMgr::Read(file, (char*)&caps->platform, 4);
		CFileMgr::Read(file, (char*)&caps->subplatform, 4);
		CFileMgr::Read(file, (char*)&caps->dxtSupport, 4);
		CFileMgr::CloseFile(file);
	}
}

bool CheckVideoCardCaps()
{
	GPUcaps caps, fcaps;
	GetGPUcaps(&caps);
	ReadVideoCardCapsFile(&fcaps);
	return caps.version != fcaps.version || caps.platform != fcaps.platform || caps.subplatform != fcaps.subplatform || caps.dxtSupport != fcaps.dxtSupport;
}

void WriteVideoCardCapsFile()
{
	GPUcaps caps;
	GetGPUcaps(&caps);
	int32_t file = CFileMgr::OpenFile("DATA\\CAPS.DAT", "wb");
	if (file != 0)
	{
		CFileMgr::Write(file, (char*)&caps.version, 4);
		CFileMgr::Write(file, (char*)&caps.platform, 4);
		CFileMgr::Write(file, (char*)&caps.subplatform, 4);
		CFileMgr::Write(file, (char*)&caps.dxtSupport, 4);
		CFileMgr::CloseFile(file);
	}
}

bool CanVideoCardDoDXT()
{
	// TODO
	return false;
}

void ConvertingTexturesScreen(uint32_t num, uint32_t count, const char* text)
{
	HandleExit();

	CSprite2d* splash = LoadSplash(nullptr);
	if (!DoRWStuffStartOfFrame(0, 0, 0, 0, 0, 0, 255))
		return;

	CSprite2d::SetRecipNearClip();
	CSprite2d::InitPerFrame();
	CFont::InitPerFrame();
	DefinedState();

	RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, (void*)rwTEXTUREADDRESSCLAMP);
	splash->Draw(CRect(0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT), CRGBA(255, 255, 255, 255));

	CSprite2d::DrawRect(CRect(SCREEN_SCALE_X(200.0f), SCREEN_SCALE_Y(240.0f), SCREEN_SCALE_FROM_RIGHT(200.0f), SCREEN_SCALE_Y(248.0f)), CRGBA(64, 64, 64, 255));
	CSprite2d::DrawRect(CRect(SCREEN_SCALE_X(200.0f), SCREEN_SCALE_Y(240.0f),
	                          (SCREEN_SCALE_FROM_RIGHT(200.0f) - SCREEN_SCALE_X(200.0f)) * ((float)num / (float)count) + SCREEN_SCALE_X(200.0f),
	                          SCREEN_SCALE_Y(248.0f)),
	                    CRGBA(255, 150, 225, 255));
	CSprite2d::DrawRect(CRect(SCREEN_SCALE_X(120.0f), SCREEN_SCALE_Y(150.0f), SCREEN_SCALE_FROM_RIGHT(120.0f), SCREEN_HEIGHT - SCREEN_SCALE_Y(220.0f)),
	                    CRGBA(50, 50, 50, 210));

	CFont::SetBackgroundOff();
	CFont::SetPropOn();
	CFont::SetScale(SCREEN_SCALE_X(0.45f), SCREEN_SCALE_Y(0.7f));
	CFont::SetCentreOff();
	CFont::SetWrapx(SCREEN_SCALE_FROM_RIGHT(170.0f));
	CFont::SetJustifyOff();
	CFont::SetColor(CRGBA(255, 150, 225, 255));
	CFont::SetBackGroundOnlyTextOff();
	CFont::SetFontStyle(FONT_STANDARD);
	CFont::PrintString(SCREEN_SCALE_X(170.0f), SCREEN_SCALE_Y(160.0f), TheText.Get(text));
	CFont::DrawFonts();
	DoRWStuffEndOfFrame();
}

void DealWithTxdWriteError(uint32_t num, uint32_t count, const char* text)
{
	while (!RsGlobal.quit)
	{
		ConvertingTexturesScreen(num, count, text);
		CPad::UpdatePads();
		if (CPad::GetPad(0)->GetEscapeJustDown())
			break;
	}
	RsGlobal.quit = false;
	LoadingScreen(nullptr, nullptr, nullptr);
	RsGlobal.quit = true;
}

#define STREAMTELL(str) str->tell()

bool CreateTxdImageForVideoCard()
{
	uint8_t* buf = new uint8_t[CDSTREAM_SECTOR_SIZE];
	CDirectory* pDir = new CDirectory(TXDSTORESIZE);
	CDirectory::DirectoryInfo dirInfo;

	CStreaming::FlushRequestList();

	RwStream* img = RwStreamOpen(rwSTREAMFILENAME, rwSTREAMWRITE, "models\\txd.img");
	if (img == nullptr)
	{
		// original code does otherwise and it leaks
		delete[] buf;
		delete pDir;

		if (_dwOperatingSystemVersion == OS_WINNT || _dwOperatingSystemVersion == OS_WIN2000 || _dwOperatingSystemVersion == OS_WINXP)
			DealWithTxdWriteError(0, TXDSTORESIZE, "CVT_CRT");

		return false;
	}

	// so we can read back DXT with GLES
	// only works for textures that are not yet loaded
	// so let's hope that is the case for all
	rw::gl3::needToReadBackTextures = true;

	// let's disable vsync and frame limiter to speed up texture conversion
	// (actually we probably don't need to disable frame limiter in here, but let's do it just in case =P)
	int8_t vsyncState = FrontEndMenuManager.m_PrefsVsync;
	int8_t frameLimiterState = FrontEndMenuManager.m_PrefsFrameLimiter;
	FrontEndMenuManager.m_PrefsVsync = 0;
	FrontEndMenuManager.m_PrefsFrameLimiter = 0;

	int32_t i;
	for (i = 0; i < TXDSTORESIZE; i++)
	{
		ConvertingTexturesScreen(i, TXDSTORESIZE, "CVT_MSG");

		if (CTxdStore::GetSlot(i) != nullptr && CStreaming::IsObjectInCdImage(i + STREAM_OFFSET_TXD))
		{
			if (strcmp(CTxdStore::GetTxdName(i), "generic") == 0)
				continue;

			CStreaming::RequestTxd(i, STREAMFLAGS_KEEP_IN_MEMORY);
			CStreaming::RequestModelStream(0);
			CStreaming::FlushChannels();

			char filename[64];
			sprintf(filename, "%s.txd", CTxdStore::GetTxdName(i));

			if (CTxdStore::GetSlot(i)->texDict)
			{
				int32_t pos = STREAMTELL(img);

				if (RwTexDictionaryStreamWrite(CTxdStore::GetSlot(i)->texDict, img) == nullptr)
				{
					DealWithTxdWriteError(i, TXDSTORESIZE, "CVT_ERR");
					RwStreamClose(img, nullptr);
					delete[] buf;
					delete pDir;
					CStreaming::RemoveTxd(i);
					rw::gl3::needToReadBackTextures = false;
					return false;
				}

				int32_t size = STREAMTELL(img) - pos;
				int32_t num = size % CDSTREAM_SECTOR_SIZE;

				size /= CDSTREAM_SECTOR_SIZE;
				if (num != 0)
				{
					size++;
					num = CDSTREAM_SECTOR_SIZE - num;
					RwStreamWrite(img, buf, num);
				}

				dirInfo.offset = pos / CDSTREAM_SECTOR_SIZE;
				dirInfo.size = size;
				strncpy(dirInfo.name, filename, sizeof(dirInfo.name));
				pDir->AddItem(dirInfo);
				CStreaming::RemoveTxd(i);
			}
			CStreaming::FlushRequestList();
		}
	}

	// restore vsync and frame limiter states
	FrontEndMenuManager.m_PrefsVsync = vsyncState;
	FrontEndMenuManager.m_PrefsFrameLimiter = frameLimiterState;

	RwStreamClose(img, nullptr);
	delete[] buf;

	rw::gl3::needToReadBackTextures = false;

	if (!pDir->WriteDirFile("models\\txd.dir"))
	{
		DealWithTxdWriteError(i, TXDSTORESIZE, "CVT_ERR");
		delete pDir;
		return false;
	}

	delete pDir;

	WriteVideoCardCapsFile();
	return true;
}
