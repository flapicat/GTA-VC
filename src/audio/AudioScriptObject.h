#pragma once

class cAudioScriptObject
{
public:
	int16_t AudioId;
	CVector Posn;
	int32_t AudioEntity;

	cAudioScriptObject();
	~cAudioScriptObject();

	void Reset(); /// ok

	static void* operator new(size_t) throw();
	static void* operator new(size_t, int) throw();
	static void operator delete(void*, size_t) throw();
	static void operator delete(void*, int) throw();

	static void LoadAllAudioScriptObjects(uint8_t* buf, uint32_t size);
	static void SaveAllAudioScriptObjects(uint8_t* buf, uint32_t* size);
};

VALIDATE_SIZE(cAudioScriptObject, 20);

extern void PlayOneShotScriptObject(uint8_t id, CVector const& pos);
