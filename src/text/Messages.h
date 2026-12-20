#pragma once

struct tMessage
{
	wchar* m_pText;
	uint16_t m_nFlag;
	uint32_t m_nTime;
	uint32_t m_nStartTime;
	int32_t m_nNumber[6];
	wchar* m_pString;
};

struct tBigMessage
{
	tMessage m_Stack[4];
};

struct tPreviousBrief
{
	wchar* m_pText;
	int32_t m_nNumber[6];
	wchar* m_pString;
};

#define NUMBRIEFMESSAGES 8
#define NUMBIGMESSAGES 6
#define NUMPREVIOUSBRIEFS 5

class CMessages
{
public:
	static tMessage BriefMessages[NUMBRIEFMESSAGES];
	static tBigMessage BIGMessages[NUMBIGMESSAGES];
	static tPreviousBrief PreviousBriefs[NUMPREVIOUSBRIEFS];
	static char PreviousMissionTitle[16]; // unused
public:
	static void Init();
	static uint16_t GetWideStringLength(wchar* src);
	static void WideStringCopy(wchar* dst, wchar* src, uint16_t size);
	static bool WideStringCompare(wchar* str1, wchar* str2, uint16_t size);
	static void Process();
	static void Display();
	static void AddMessage(wchar* key, uint32_t time, uint16_t pos);
	static void AddMessageJumpQ(wchar* key, uint32_t time, uint16_t pos);
	static void AddMessageSoon(wchar* key, uint32_t time, uint16_t pos);
	static void ClearMessages();
	static void ClearSmallMessagesOnly();
	static void AddBigMessage(wchar* key, uint32_t time, uint16_t pos);
	static void AddBigMessageQ(wchar* key, uint32_t time, uint16_t pos);
	static void AddToPreviousBriefArray(wchar* text, int32_t n1, int32_t n2, int32_t n3, int32_t n4, int32_t n5, int32_t n6, wchar* string);
	static void InsertNumberInString(wchar* src, int32_t n1, int32_t n2, int32_t n3, int32_t n4, int32_t n5, int32_t n6, wchar* dst);
	static void InsertStringInString(wchar* str1, wchar* str2);
	static void InsertPlayerControlKeysInString(wchar* src);
	static void AddMessageWithNumber(wchar* key, uint32_t time, uint16_t pos, int32_t n1, int32_t n2, int32_t n3, int32_t n4, int32_t n5, int32_t n6);
	static void AddMessageJumpQWithNumber(wchar* key, uint32_t time, uint16_t pos, int32_t n1, int32_t n2, int32_t n3, int32_t n4, int32_t n5, int32_t n6);
	static void AddMessageSoonWithNumber(wchar* key, uint32_t time, uint16_t pos, int32_t n1, int32_t n2, int32_t n3, int32_t n4, int32_t n5, int32_t n6);
	static void AddBigMessageWithNumber(wchar* key, uint32_t time, uint16_t pos, int32_t n1, int32_t n2, int32_t n3, int32_t n4, int32_t n5, int32_t n6);
	static void AddBigMessageWithNumberQ(wchar* key, uint32_t time, uint16_t pos, int32_t n1, int32_t n2, int32_t n3, int32_t n4, int32_t n5, int32_t n6);
	static void AddMessageWithString(wchar* text, uint32_t time, uint16_t flag, wchar* str);
	static void AddMessageJumpQWithString(wchar* text, uint32_t time, uint16_t flag, wchar* str);
	static void ClearThisPrint(wchar* str);
	static void ClearThisBigPrint(wchar* str);
	static void ClearAllMessagesDisplayedByGame();

	// unused or cut
	//static void AddMessageSoonWithString(wchar*, uint32_t, uint16_t, wchar*);
	//static void CutString(int16_t, char*, char**);
	//static void PrintString(char*, int16_t, int16_t, int16_t);
};
