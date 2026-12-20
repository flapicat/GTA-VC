#pragma once

#include "Game.h"
#include "PCSave.h"

#define SLOT_COUNT (8)

void InitRadioStationPositionList();
int32_t GetSavedRadioStationPosition(int32_t station);
void PopulateRadioStationPositionList();
bool GenericSave(int file);
bool GenericLoad();
bool ReadInSizeofSaveFileBuffer(int32_t& file, uint32_t& size);
bool ReadDataFromFile(int32_t file, uint8_t* buf, uint32_t size);
bool CloseFile(int32_t file);
void DoGameSpecificStuffAfterSucessLoad();
bool CheckSlotDataValid(int32_t slot);
void MakeSpaceForSizeInBufferPointer(uint8_t*& presize, uint8_t*& buf, uint8_t*& postsize);
void CopySizeAndPreparePointer(uint8_t*& buf, uint8_t*& postbuf, uint8_t*& postbuf2, uint32_t& unused, uint32_t& size);
void DoGameSpecificStuffBeforeSave();
void MakeValidSaveName(int32_t slot);
wchar* GetSavedGameDateAndTime(int32_t slot);
wchar* GetNameOfSavedGame(int32_t slot);
bool CheckDataNotCorrupt(int32_t slot, char* name);
bool RestoreForStartLoad();
int align4bytes(int32_t size);

uint8_t GetSaveType(char* savename);
bool FixSave(int32_t slot, uint8_t save_type);

extern char DefaultPCSaveFileName[260];
extern char ValidSaveName[260];
extern char LoadFileName[256];
extern wchar SlotFileName[SLOT_COUNT][260];
extern wchar SlotSaveDate[SLOT_COUNT][70];
extern int CheckSum;
extern enum eLevelName m_LevelToLoad;
extern int Slots[SLOT_COUNT];

extern bool b_FoundRecentSavedGameWantToLoad;
extern bool JustLoadedDontFadeInYet;
extern bool StillToFadeOut;
extern uint32_t TimeStartedCountingForFade;
extern uint32_t TimeToStayFadedBeforeFadeOut;

extern char SaveFileNameJustSaved[260]; // 8F2570

const char TopLineEmptyFile[] = "THIS FILE IS NOT VALID YET";

extern int8_t IsQuickSave; // originally int

bool SaveGameForPause(int);

enum
{
	SAVE_TYPE_NORMAL,
	SAVE_TYPE_QUICKSAVE,
	SAVE_TYPE_2,
	SAVE_TYPE_QUICKSAVE_FOR_MISSION_REPLAY,
	SAVE_TYPE_QUICKSAVE_FOR_SCRIPT,
	SAVE_TYPE_QUICKSAVE_FOR_SCRIPT_ON_A_MISSION
};
