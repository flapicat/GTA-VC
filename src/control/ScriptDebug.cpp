#include "common.h"

#include "Script.h"
#include "ScriptCommands.h"

#include "Debug.h"
#include "FileMgr.h"
#include "GameLogic.h"
#include "GenericGameStorage.h"
#include "Messages.h"
#include "Timer.h"
#include "Stats.h"

void FlushLog()
{}

void CTheScripts::SwitchToMission(int32_t mission)
{
	for (CRunningScript* pScript = CTheScripts::pActiveScripts; pScript != nullptr; pScript = pScript->GetNext())
	{
		if (!pScript->m_bIsMissionScript || !pScript->m_bDeatharrestEnabled)
		{
			continue;
		}
		while (pScript->m_nStackPointer > 0)
			--pScript->m_nStackPointer;

		pScript->m_nIp = pScript->m_anStack[pScript->m_nStackPointer];
		*(int32_t*)&CTheScripts::ScriptSpace[CTheScripts::OnAMissionFlag] = 0;
		pScript->m_nWakeTime = 0;
		pScript->m_bDeatharrestExecuted = true;

		while (!pScript->ProcessOneCommand())
			;

		CMessages::ClearMessages();
	}

	if (CTheScripts::NumberOfExclusiveMissionScripts > 0 && mission <= UINT16_MAX - 2)
		return;

	missionRetryScriptIndex = mission;
	if (CTheScripts::MissionSupportsMissionReplay(missionRetryScriptIndex))
	{
		SaveGameForPause(SAVE_TYPE_QUICKSAVE_FOR_SCRIPT);
	}
	CTimer::Suspend();
	int offset = CTheScripts::MultiScriptArray[mission];
	int handle = OpenScript();
	CFileMgr::Seek(handle, offset, 0);
	CFileMgr::Read(handle, (char*)&CTheScripts::ScriptSpace[SIZE_MAIN_SCRIPT], SIZE_MISSION_SCRIPT);
	CFileMgr::CloseFile(handle);
	CRunningScript* pMissionScript = CTheScripts::StartNewScript(SIZE_MAIN_SCRIPT);
	CTimer::Resume();
	pMissionScript->m_bIsMissionScript = true;
	pMissionScript->m_bMissionFlag = true;
	CTheScripts::bAlreadyRunningAMissionScript = true;
	CGameLogic::ClearShortCut();
}
