#pragma once

extern int32_t _saveBufCount;
#define INITSAVEBUF _saveBufCount = 0;
#define VALIDATESAVEBUF(b) assert(_saveBufCount == b);

inline void SkipSaveBuf(uint8_t*& buf, int32_t skip)
{
	buf += skip;
	_saveBufCount += skip;
}

inline void SkipSaveBuf(uint8_t*& buf, uint32_t& length, int32_t skip)
{
	buf += skip;
	length += skip;
	_saveBufCount += skip;
}

template <typename T>
inline void ReadSaveBuf(T* out, uint8_t*& buf)
{
	*out = *(T*)buf;
	SkipSaveBuf(buf, sizeof(T));
}

template <typename T>
inline void ReadSaveBuf(T* out, uint8_t*& buf, uint32_t& length)
{
	*out = *(T*)buf;
	SkipSaveBuf(buf, length, sizeof(T));
}

template <typename T>
inline T* WriteSaveBuf(uint8_t*& buf, const T& value)
{
	T* p = (T*)buf;
	*p = value;
	SkipSaveBuf(buf, sizeof(T));
	return p;
}

template <typename T>
inline T* WriteSaveBuf(uint8_t*& buf, uint32_t& length, const T& value)
{
	T* p = (T*)buf;
	*p = value;
	SkipSaveBuf(buf, length, sizeof(T));
	return p;
}

inline void ZeroSaveBuf(uint8_t*& buf, uint32_t length)
{
	memset(buf, 0, length);
	SkipSaveBuf(buf, length);
}

#define SAVE_HEADER_SIZE (4 * sizeof(char) + sizeof(uint32_t))

#define WriteSaveHeader(buf, a, b, c, d, size) \
	WriteSaveBuf(buf, a); \
	WriteSaveBuf(buf, b); \
	WriteSaveBuf(buf, c); \
	WriteSaveBuf(buf, d); \
	WriteSaveBuf<uint32_t>(buf, size);

#define WriteSaveHeaderWithLength(buf, len, a, b, c, d, size) \
	WriteSaveBuf(buf, len, a); \
	WriteSaveBuf(buf, len, b); \
	WriteSaveBuf(buf, len, c); \
	WriteSaveBuf(buf, len, d); \
	WriteSaveBuf(buf, len, (uint32_t)(size));

#define CheckSaveHeader(buf, a, b, c, d, size) \
	do \
	{ \
		char _c; \
		uint32_t _size; \
		ReadSaveBuf(&_c, buf); \
		assert(_c == a); \
		ReadSaveBuf(&_c, buf); \
		assert(_c == b); \
		ReadSaveBuf(&_c, buf); \
		assert(_c == c); \
		ReadSaveBuf(&_c, buf); \
		assert(_c == d); \
		ReadSaveBuf(&_size, buf); \
		assert(_size == size); \
	} while (0)

#define CheckSaveHeaderWithLength(buf, len, a, b, c, d, size) \
	do \
	{ \
		char _c; \
		uint32_t _size; \
		ReadSaveBuf(&_c, buf, len); \
		assert(_c == a); \
		ReadSaveBuf(&_c, buf, len); \
		assert(_c == b); \
		ReadSaveBuf(&_c, buf, len); \
		assert(_c == c); \
		ReadSaveBuf(&_c, buf, len); \
		assert(_c == d); \
		ReadSaveBuf(&_size, buf, len); \
		assert(_size == size); \
	} while (0)
