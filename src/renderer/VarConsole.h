#pragma once

enum eVarConsoleEntryType
{
	VCE_TYPE_INT8,
	VCE_TYPE_INT16,
	VCE_TYPE_INT32,
	VCE_TYPE_INT64,
	VCE_TYPE_UINT8,
	VCE_TYPE_UINT16,
	VCE_TYPE_UINT32,
	VCE_TYPE_UINT64,
	VCE_TYPE_FLOAT,
	VCE_TYPE_BOOL,
	VCE_TYPE_BOOL8,
	VCE_TYPE_BOOL16,
	VCE_TYPE_BOOL32,
	VCE_TYPE_FUNCTION,
};

struct CVarConsoleEntry
{
	char* text;
	int8_t* pInt8Value;
	int16_t* pInt16Value;
	int32_t* pInt32Value;
	int64_t* pInt64Value;
	uint8_t* pUint8Value;
	uint16_t* pUint16Value;
	uint32_t* pUint32Value;
	uint64_t* pUint64Value;
	float* pFloatValue;
	bool* pBoolValue;
	void (*pCallback)();
	int8_t I8_step, I8_max, I8_min;
	int16_t I16_step, I16_max, I16_min;
	int32_t I32_step, I32_max, I32_min;
	int64_t I64_step, I64_max, I64_min;
	float F_step, F_max, F_min;
	bool8 bAllowExceedBounds;
	uint8_t VarType;
};

class CVarConsole
{
	int32_t m_nCountEntries;
	bool8 m_bIsOpen;
	int32_t m_nCurEntry;
	int32_t m_nFirstEntryOnPage;
	int32_t m_nCurPage;
	int32_t m_nNumPages;
	CVarConsoleEntry m_aEntries[91];

public:
	CVarConsole() { Initialise(); }
	void Initialise();
	void Add(char* text, int8_t* pVal, uint8_t step, int8_t min, int8_t max, bool8 isVar);
	void Add(char* text, int16_t* pVal, uint16_t step, int16_t min, int16_t max, bool8 isVar);
	void Add(char* text, int32_t* pVal, uint32_t step, int32_t min, int32_t max, bool8 isVar);
	void Add(char* text, int64_t* pVal, uint64_t step, int64_t min, int64_t max, bool8 isVar);
	void Add(char* text, uint8_t* pVal, uint8_t step, int8_t min, int8_t max, bool8 isVar);
	void Add(char* text, uint16_t* pVal, uint16_t step, int16_t min, int16_t max, bool8 isVar);
	void Add(char* text, uint32_t* pVal, uint32_t step, int32_t min, int32_t max, bool8 isVar);
	void Add(char* text, uint64_t* pVal, uint64_t step, int64_t min, int64_t max, bool8 isVar);
	void Add(char* text, float* pVal, float step, float min, float max, bool8 isVar);
	void Add(char* text, bool* pVal, bool8 isVar);
	void Add(char* text, bool8* pVal, bool8 isVar);
	void Add(char* text, bool16* pVal, bool8 isVar);
	void Add(char* text, bool32* pVal, bool8 isVar);
	void Add(char* text, void (*pVar)());

	void Remove(char* text);

	void SortPages();
	void Display();

	void ModifyLeft();
	void ModifyRight();

	void Enter();
	void Exit();

	void Input();
	void Process();

	bool8 Open();
	void Check();
};

extern CVarConsole VarConsole;
