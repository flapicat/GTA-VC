#define WITHWINDOWS
#include "common.h"
#include "crossplatform.h"

#include "FileMgr.h"
#include "Font.h"
#include "Game.h"
#include "GenericGameStorage.h"
#include "Messages.h"
#include "PCSave.h"
#include "Text.h"

const char* _psGetUserFilesFolder();

C_PcSave PcSaveHelper;

void C_PcSave::SetSaveDirectory(const char* path)
{
	sprintf(DefaultPCSaveFileName, "%s\\%s", path, "GTAVCsf");
}

bool C_PcSave::DeleteSlot(int32_t slot)
{
	char FileName[MAX_PATH];

	PcSaveHelper.nErrorCode = SAVESTATUS_SUCCESSFUL;
	sprintf(FileName, "%s%i.b", DefaultPCSaveFileName, slot + 1);
	DeleteFile(FileName);
	SlotSaveDate[slot][0] = '\0';
	return true;
}

int8_t C_PcSave::SaveSlot(int32_t slot)
{
	MakeValidSaveName(slot);
	PcSaveHelper.nErrorCode = SAVESTATUS_SUCCESSFUL;
	_psGetUserFilesFolder();
	int file = CFileMgr::OpenFile(ValidSaveName, "wb");
	if (file != 0)
	{
		if (!IsQuickSave)
			DoGameSpecificStuffBeforeSave();
		if (GenericSave(file))
		{
			if (!!CFileMgr::CloseFile(file))
				nErrorCode = SAVESTATUS_ERR_SAVE_CLOSE;
			return 0;
		}

		return 2;
	}
	PcSaveHelper.nErrorCode = SAVESTATUS_ERR_SAVE_CREATE;
	return false;
}

bool C_PcSave::PcClassSaveRoutine(int32_t file, uint8_t* data, uint32_t size)
{
	CFileMgr::Write(file, (const char*)&size, sizeof(size));
	if (CFileMgr::GetErrorReadWrite(file))
	{
		nErrorCode = SAVESTATUS_ERR_SAVE_WRITE;
		strncpy(SaveFileNameJustSaved, ValidSaveName, sizeof(ValidSaveName) - 1);
		return false;
	}

	CFileMgr::Write(file, (const char*)data, align4bytes(size));
	CheckSum += (uint8_t)size;
	CheckSum += (uint8_t)(size >> 8);
	CheckSum += (uint8_t)(size >> 16);
	CheckSum += (uint8_t)(size >> 24);
	for (int i = 0; i < align4bytes(size); i++)
	{
		CheckSum += *data++;
	}
	if (CFileMgr::GetErrorReadWrite(file))
	{
		nErrorCode = SAVESTATUS_ERR_SAVE_WRITE;
		strncpy(SaveFileNameJustSaved, ValidSaveName, sizeof(ValidSaveName) - 1);
		return false;
	}

	return true;
}

void C_PcSave::PopulateSlotInfo()
{
	for (int i = 0; i < SLOT_COUNT; i++)
	{
		Slots[i] = SLOT_EMPTY;
		SlotFileName[i][0] = '\0';
		SlotSaveDate[i][0] = '\0';
	}
	for (int i = 0; i < SLOT_COUNT; i++)
	{
		char savename[MAX_PATH];
		struct
		{
			int size;
			wchar FileName[24];
			SYSTEMTIME SaveDateTime;
		} header;
		sprintf(savename, "%s%i%s", DefaultPCSaveFileName, i + 1, ".b");
		int file = CFileMgr::OpenFile(savename, "rb");
		if (file != 0)
		{
			CFileMgr::Read(file, (char*)&header, sizeof(header));
			if (strncmp((char*)&header, TopLineEmptyFile, sizeof(TopLineEmptyFile) - 1) != 0)
			{
				Slots[i] = SLOT_OK;
				memcpy(SlotFileName[i], &header.FileName, sizeof(header.FileName));

				SlotFileName[i][24] = '\0';
			}
			CFileMgr::CloseFile(file);
		}
		if (Slots[i] == SLOT_OK)
		{
			if (CheckDataNotCorrupt(i, savename))
			{
				if (!FixSave(i, GetSaveType(savename)))
				{
					CMessages::InsertNumberInString(TheText.Get("FEC_SLC"), i + 1, -1, -1, -1, -1, -1, SlotFileName[i]);
					Slots[i] = SLOT_CORRUPTED;
					continue;
				}
				SYSTEMTIME st;
				memcpy(&st, &header.SaveDateTime, sizeof(SYSTEMTIME));
				const char* month;
				switch (st.wMonth)
				{
					case 1:
						month = "JAN";
						break;
					case 2:
						month = "FEB";
						break;
					case 3:
						month = "MAR";
						break;
					case 4:
						month = "APR";
						break;
					case 5:
						month = "MAY";
						break;
					case 6:
						month = "JUN";
						break;
					case 7:
						month = "JUL";
						break;
					case 8:
						month = "AUG";
						break;
					case 9:
						month = "SEP";
						break;
					case 10:
						month = "OCT";
						break;
					case 11:
						month = "NOV";
						break;
					case 12:
						month = "DEC";
						break;
					default:
						assert(0);
				}
				char date[70];
				if (CGame::japaneseGame)
					sprintf(date, "%02d %02d %04d %02d:%02d:%02d", st.wDay, st.wMonth, st.wYear, st.wHour, st.wMinute, st.wSecond);
				else
					sprintf(date, "%02d %s %04d %02d:%02d:%02d", st.wDay, UnicodeToAsciiForSaveLoad(TheText.Get(month)), st.wYear, st.wHour, st.wMinute,
					        st.wSecond);
				AsciiToUnicode(date, SlotSaveDate[i]);
			}
			else
			{
				CMessages::InsertNumberInString(TheText.Get("FEC_SLC"), i + 1, -1, -1, -1, -1, -1, SlotFileName[i]);
				Slots[i] = SLOT_CORRUPTED;
			}
		}
	}
}
