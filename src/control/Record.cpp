#include "common.h"

#include "Record.h"

#include "FileMgr.h"
#include "Pad.h"
#include "Pools.h"
#include "Streaming.h"
#include "Timer.h"
#include "VehicleModelInfo.h"
#include "World.h"

uint16_t CRecordDataForGame::RecordingState;

void CRecordDataForGame::Init()
{
	RecordingState = STATE_NONE;
}

void CRecordDataForGame::SaveOrRetrieveDataForThisFrame()
{}

uint8_t* CRecordDataForGame::PackCurrentPadValues(uint8_t* buf, CControllerState* os, CControllerState* ns)
{
	return nullptr;
}

uint8_t* CRecordDataForGame::UnPackCurrentPadValues(uint8_t* buf, uint8_t total, CControllerState* state)
{
	return nullptr;
}

uint16_t CRecordDataForGame::CalcGameChecksum()
{
	return 0;
}

uint8_t CRecordDataForChase::Status;

void CRecordDataForChase::Init()
{
	Status = STATE_NONE;
}

void CRecordDataForChase::SaveOrRetrieveDataForThisFrame()
{}

void CRecordDataForChase::SaveOrRetrieveCarPositions()
{}

void CRecordDataForChase::StoreInfoForCar(CAutomobile* pCar, CCarStateEachFrame* pState)
{}

void CRecordDataForChase::RestoreInfoForMatrix(CMatrix& matrix, CCarStateEachFrame* pState)
{}

void CRecordDataForChase::RestoreInfoForCar(CAutomobile* pCar, CCarStateEachFrame* pState, bool stop)
{}

void CRecordDataForChase::ProcessControlCars()
{}

bool CRecordDataForChase::ShouldThisPadBeLeftAlone(uint8_t pad)
{
	return false;
}

void CRecordDataForChase::GiveUsACar(int32_t mi, CVector pos, float angle, CAutomobile** ppCar, uint8_t colour1, uint8_t colour2)
{}

void RemoveUnusedCollision()
{}

void CRecordDataForChase::StartChaseScene(float startTime)
{}

void CRecordDataForChase::CleanUpChaseScene()
{}

void CRecordDataForChase::SetUpCarsForChaseScene()
{}

void CRecordDataForChase::CleanUpCarsForChaseScene()
{}

void CRecordDataForChase::RemoveCarFromChase(int32_t i)
{}

CVehicle* CRecordDataForChase::TurnChaseCarIntoScriptCar(int32_t i)
{
	return nullptr;
}
