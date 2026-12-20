#pragma once

class CAutomobile;
class CVehicle;
class CControllerState;

class CCarStateEachFrame
{
public:
	int16_t velX;
	int16_t velY;
	int16_t velZ;
	int8_t rightX;
	int8_t rightY;
	int8_t rightZ;
	int8_t forwardX;
	int8_t forwardY;
	int8_t forwardZ;
	int8_t wheel;
	int8_t gas;
	int8_t brake;
	bool handbrake;
	CVector pos;
};

extern char gString[256];

class CRecordDataForChase
{
	enum
	{
		NUM_CHASE_CARS = 20
	};
	enum
	{
		STATE_NONE = 0,
		STATE_RECORD = 1,
		STATE_PLAYBACK_INIT = 2,
		STATE_PLAYBACK = 3,
		STATE_PLAYBACK_BEFORE_RECORDING = 4
	};
	static uint8_t Status;
	static int PositionChanges;
	static uint8_t CurrentCar;
	static CAutomobile* pChaseCars[NUM_CHASE_CARS];
	static float AnimTime;
	static uint32_t AnimStartTime;
	static CCarStateEachFrame* pBaseMemForCar[NUM_CHASE_CARS];
	static float TimeMultiplier;
	static int FId2;

public:
	static bool IsRecording() { return Status == STATE_RECORD; }

	static void Init();
	static void SaveOrRetrieveDataForThisFrame();
	static void SaveOrRetrieveCarPositions();
	static void StoreInfoForCar(CAutomobile*, CCarStateEachFrame*);
	static void RestoreInfoForMatrix(CMatrix&, CCarStateEachFrame*);
	static void RestoreInfoForCar(CAutomobile*, CCarStateEachFrame*, bool);
	static void ProcessControlCars();
	static bool ShouldThisPadBeLeftAlone(uint8_t pad);
	static void GiveUsACar(int32_t, CVector, float, CAutomobile**, uint8_t, uint8_t);
	static void StartChaseScene(float);
	static void CleanUpChaseScene();
	static void SetUpCarsForChaseScene();
	static void CleanUpCarsForChaseScene();
	static void RemoveCarFromChase(int32_t);
	static CVehicle* TurnChaseCarIntoScriptCar(int32_t);
};

struct tGameBuffer
{
	float m_fTimeStep;
	uint32_t m_nTimeInMilliseconds;
	uint8_t m_nSizeOfPads[2];
	uint16_t m_nChecksum;
	uint8_t m_ControllerBuffer[116];
};

class CRecordDataForGame
{
	enum
	{
		STATE_NONE = 0,
		STATE_RECORD = 1,
		STATE_PLAYBACK = 2,
	};
	static uint16_t RecordingState;
	static uint8_t* pDataBuffer;
	static uint8_t* pDataBufferPointer;
	static int FId;
	static tGameBuffer pDataBufferForFrame;

public:
	static bool IsRecording() { return RecordingState == STATE_RECORD; }
	static bool IsPlayingBack() { return RecordingState == STATE_PLAYBACK; }

	static void SaveOrRetrieveDataForThisFrame();
	static void Init();

private:
	static uint16_t CalcGameChecksum();
	static uint8_t* PackCurrentPadValues(uint8_t*, CControllerState*, CControllerState*);
	static uint8_t* UnPackCurrentPadValues(uint8_t*, uint8_t, CControllerState*);
};
