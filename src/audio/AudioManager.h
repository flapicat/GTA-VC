#pragma once

#include "audio_enums.h"
#include "AudioCollision.h"
#include "PolRadio.h"
#include "VehicleModelInfo.h"
#include "Vehicle.h"

class tSound
{
public:
	int32_t m_nEntityIndex; // audio entity index
	uint32_t m_nCounter; // I'm not sure what this is but it looks like a virtual counter to determine the same sound in queue
	    // Values higher than 255 are used by reflections
	uint32_t m_nSampleIndex; // An index of sample from AudioSamples.h
	uint8_t m_nBankIndex; // A sound bank index. IDK what's the point of it here since samples are hardcoded anyway
	bool8 m_bIs2D; // If TRUE then sound is played in 2D space (such as frontend or police radio)
	uint32_t m_nPriority; // The multiplier for the sound priority (see m_nFinalPriority below). Lesser value means higher priority
	uint32_t m_nFrequency; // Sound frequency, plain and simple
	uint8_t m_nVolume; // Sound volume (0..127), only used as an actual volume without EXTERNAL_3D_SOUND (see m_nEmittingVolume)
	float m_fDistance; // Distance to camera (useless if m_bIs2D == TRUE)
	uint32_t m_nLoopCount; // 0 - always loop, 1 - don't loop, other values never seen
	// Loop offsets
	uint32_t m_nLoopStart;
	int32_t m_nLoopEnd;
	uint8_t m_nEmittingVolume; // The volume in 3D space, provided to 3D audio engine
	float m_fSpeedMultiplier; // Used for doppler effect. 0.0f - unaffected by doppler
	float
	    m_MaxDistance; // The maximum distance at which sound could be heard. Minimum distance = MaxDistance / 5 or MaxDistance / 4 in case of emitting volume (useless if m_bIs2D == TRUE)
	bool8 m_bStatic; // If TRUE then sound parameters cannot be changed during playback (frequency, position, etc.)
	CVector m_vecPos; // Position of sound in 3D space. Unused if m_bIs2D == TRUE
	bool8 m_bReverb; // Toggles reverb effect
	uint8_t
	    m_nReflectionDelay; // Number of frames before reflection could be played. This is calculated internally by AudioManager and shouldn't be set by queued sample
	bool8 m_bReflections; // Add sound reflections
	uint8_t
	    m_nPan; // Sound panning (0-127). Controls the volume of the playback coming from left and right speaker. Calculated internally unless m_bIs2D==TRUE.
	// 0 =   L 100%  R 0%
	// 63 =  L 100%  R 100%
	// 127 = L 0%    R 100%
	uint8_t m_nFrontRearPan; // Used on PS2 for surround panning
	float m_nFramesToPlay; // Made into float for high fps fix

	// all fields below are internal to AudioManager calculations and aren't set by queued sample
	bool8 m_bIsBeingPlayed; // Set to TRUE when the sound was added or changed on current frame to avoid it being overwritten
	bool8 m_bIsPlayingFinished; // Not sure about the name. Set to TRUE when sampman channel becomes free
	uint32_t m_nFinalPriority; // Actual value used to compare priority, calculated using volume and m_nPriority. Lesser value means higher priority
	int8_t m_nVolumeChange; // How much m_nVolume should reduce per each frame.
	int8_t m_nEmittingVolumeChange; // same as above but for m_nEmittingVolume
};

VALIDATE_SIZE(tSound, 96);

class CPhysical;
class CAutomobile;

class tAudioEntity
{
public:
	eAudioType m_nType;
	void* m_pEntity;
	bool8 m_bIsUsed;
	bool8 m_bStatus;
	int16_t m_awAudioEvent[NUM_AUDIOENTITY_EVENTS];
	float m_afVolume[NUM_AUDIOENTITY_EVENTS];
	uint8_t m_AudioEvents;
};

VALIDATE_SIZE(tAudioEntity, 40);

class tPedComment
{
public:
	uint32_t m_nSampleIndex;
	int32_t m_nEntityIndex;
	CVector m_vecPos;
	float m_fDistance;
	uint8_t m_nVolume;
	int8_t m_nLoadingTimeout; // how many iterations we gonna wait until dropping the sample if it's still not loaded (only useful on PS2)
	uint8_t m_nEmittingVolume;
};

VALIDATE_SIZE(tPedComment, 28);

class cPedComments
{
public:
	tPedComment m_aPedCommentQueue[NUM_SOUND_QUEUES][NUM_PED_COMMENTS_SLOTS];
	uint8_t m_aPedCommentOrderList[NUM_SOUND_QUEUES][NUM_PED_COMMENTS_SLOTS];
	uint8_t m_nPedCommentCount[NUM_SOUND_QUEUES];
	uint8_t m_nActiveQueue;
	bool8 m_bDelay;
	uint32_t m_nDelayTimer;

	cPedComments()
	{
		for (int i = 0; i < NUM_PED_COMMENTS_SLOTS; i++)
			for (int j = 0; j < NUM_SOUND_QUEUES; j++)
			{
				m_aPedCommentQueue[j][i].m_nLoadingTimeout = -1;
				m_aPedCommentOrderList[j][i] = NUM_PED_COMMENTS_SLOTS;
			}

		for (int i = 0; i < NUM_SOUND_QUEUES; i++)
			m_nPedCommentCount[i] = 0;
		m_nActiveQueue = 0;
	}
	void Add(tPedComment* com);
	void Process();
};

VALIDATE_SIZE(cPedComments, 0x490);

#define MISSION_AUDIO_SLOTS (2)

// name made up
class cAudioScriptObjectManager
{
public:
	int32_t m_anScriptObjectEntityIndices[NUM_SCRIPT_MAX_ENTITIES];
	int32_t m_nScriptObjectEntityTotal;

	cAudioScriptObjectManager() { m_nScriptObjectEntityTotal = 0; }
	~cAudioScriptObjectManager() { m_nScriptObjectEntityTotal = 0; }
};

class cTransmission;
class CEntity;
class CPlane;
class CVehicle;
class CPed;

class cPedParams
{
public:
	bool8 m_bDistanceCalculated;
	float m_fDistance;
	CPed* m_pPed;

	cPedParams()
	{
		m_bDistanceCalculated = false;
		m_fDistance = 0.0f;
		m_pPed = nullptr;
	}
};

class cVehicleParams
{
public:
	int32_t m_VehicleType;
	bool8 m_bDistanceCalculated;
	float m_fDistance;
	CVehicle* m_pVehicle;
	cTransmission* m_pTransmission;
	uint32_t m_nIndex;
	float m_fVelocityChange;

	cVehicleParams()
	{
		m_VehicleType = -1;
		m_bDistanceCalculated = false;
		m_fDistance = 0.0f;
		m_pVehicle = nullptr;
		m_pTransmission = nullptr;
		m_nIndex = 0;
		m_fVelocityChange = 0.0f;
	}
};

VALIDATE_SIZE(cVehicleParams, 0x1C);

enum
{
	REFLECTION_NORTH = 0,
	REFLECTION_SOUTH,
	REFLECTION_WEST,
	REFLECTION_EAST,
	REFLECTION_CEIL_NORTH,
	REFLECTION_CEIL_SOUTH,
	REFLECTION_CEIL_WEST,
	REFLECTION_CEIL_EAST,
	MAX_REFLECTIONS,
};

enum PLAY_STATUS
{
	PLAY_STATUS_STOPPED = 0,
	PLAY_STATUS_PLAYING,
	PLAY_STATUS_FINISHED
};
enum LOADING_STATUS
{
	LOADING_STATUS_NOT_LOADED = 0,
	LOADING_STATUS_LOADED,
	LOADING_STATUS_LOADING
};

class cAudioManager
{
public:
	bool8 m_bIsInitialised;
	bool8 m_bIsSurround; // used on PS2
	bool8 m_bReduceReleasingPriority;
	uint8_t m_nActiveSamples;
	bool8 m_bDoubleVolume; // unused
	bool8 m_bDynamicAcousticModelingStatus;
	uint8_t m_nChannelOffset;
	float m_fSpeedOfSound;
	bool8 m_bTimerJustReset;
	uint32_t m_nTimer;
	tSound m_sQueueSample;
	uint8_t m_nActiveQueue;
	tSound m_aRequestedQueue[NUM_SOUND_QUEUES][NUM_CHANNELS_GENERIC];
	uint8_t m_aRequestedOrderList[NUM_SOUND_QUEUES][NUM_CHANNELS_GENERIC];
	uint8_t m_nRequestedCount[NUM_SOUND_QUEUES];
	tSound m_asActiveSamples[NUM_CHANNELS_GENERIC];
	tAudioEntity m_asAudioEntities[NUM_AUDIOENTITIES];
	uint32_t m_aAudioEntityOrderList[NUM_AUDIOENTITIES];
	uint32_t m_nAudioEntitiesCount;
	CVector m_avecReflectionsPos[MAX_REFLECTIONS];
	float m_afReflectionsDistances[MAX_REFLECTIONS];
	cAudioScriptObjectManager m_sAudioScriptObjectManager;

	// miami
	bool8 m_bIsPlayerShutUp;
	uint8_t m_nPlayerMood;
	uint32_t m_nPlayerMoodTimer;
	uint32_t field_4B38_vc;
	bool8 m_bGenericSfx;

	cPedComments m_sPedComments;
	int32_t m_nFireAudioEntity;
	int32_t m_nWaterCannonEntity;
	int32_t m_nPoliceChannelEntity;
	cPoliceRadioQueue m_sPoliceRadioQueue;
	cAMCrime m_aCrimes[10];
	int32_t m_nFrontEndEntity;
	int32_t m_nCollisionEntity;
	cAudioCollisionManager m_sCollisionManager;
	int32_t m_nProjectileEntity;
	int32_t m_nEscalatorEntity;
	int32_t m_nExtraSoundsEntity;

	// Mission audio stuff
	// So instead of making an array of struct they've added [MISSION_AUDIO_SLOTS] to every field...
	// Only someone with a VERY EXTRAORDINARY mind could have come up with that
	CVector m_vecMissionAudioPosition[MISSION_AUDIO_SLOTS];
	bool8 m_bIsMissionAudio2D[MISSION_AUDIO_SLOTS];
	uint32_t m_nMissionAudioSampleIndex[MISSION_AUDIO_SLOTS];
	uint8_t m_nMissionAudioLoadingStatus[MISSION_AUDIO_SLOTS];
	uint8_t m_nMissionAudioPlayStatus[MISSION_AUDIO_SLOTS];
	bool8 m_bIsMissionAudioPlaying[MISSION_AUDIO_SLOTS];
	int32_t m_nMissionAudioFramesToPlay[MISSION_AUDIO_SLOTS]; // possibly unsigned
	bool8 m_bIsMissionAudioAllowedToPlay[MISSION_AUDIO_SLOTS];
	bool8 m_bIsMissionAudioPhoneCall[MISSION_AUDIO_SLOTS];
	uint8_t m_nGlobalSfxVolumeMultiplier; // used to lower sfx volume during phone calls

	int32_t m_anRandomTable[5];
	uint8_t m_nTimeSpent;
	bool8 m_bIsPaused;
	bool8 m_bWasPaused;
	uint32_t m_FrameCounter;

	cAudioManager();
	~cAudioManager();

	void Initialise();
	void Terminate();
	void Service();
	int32_t CreateEntity(eAudioType type, void* entity);
	void DestroyEntity(int32_t id); // inlined in vc
	bool8 GetEntityStatus(int32_t id);
	void SetEntityStatus(int32_t id, bool8 status);
	void* GetEntityPointer(int32_t id);
	void PlayOneShot(int32_t index, uint16_t sound, float vol);
	void SetEffectsMasterVolume(uint8_t volume);
	void SetMusicMasterVolume(uint8_t volume);
	void SetMP3BoostVolume(uint8_t volume);
	void SetEffectsFadeVol(uint8_t volume);
	void SetMusicFadeVol(uint8_t volume);
	void SetOutputMode(bool8 surround);
	void ResetTimers(uint32_t time);
	void DestroyAllGameCreatedEntities();

	uint8_t GetNum3DProvidersAvailable();
	char* Get3DProviderName(uint8_t id);
	int8_t GetCurrent3DProviderIndex();
	int8_t AutoDetect3DProviders();
	int8_t SetCurrent3DProvider(uint8_t which);
	void SetSpeakerConfig(int32_t conf);
	bool8 IsMP3RadioChannelAvailable();
	void ReleaseDigitalHandle();
	void ReacquireDigitalHandle();
	void SetDynamicAcousticModelingStatus(bool8 status);
	bool8 CheckForAnAudioFileOnCD();
	char GetCDAudioDriveLetter();
	bool8 IsAudioInitialised();

	void ServiceSoundEffects();
	uint8_t ComputeVolume(uint8_t emittingVolume, float maxDistance, float distance);
	void TranslateEntity(Const CVector* v1, CVector* v2);
	int32_t ComputeFrontRearMix(float, CVector*);
	int32_t ComputePan(float, CVector*);
	uint32_t ComputeDopplerEffectedFrequency(uint32_t oldFreq, float position1, float position2, float speedMultiplier);
	int32_t RandomDisplacement(uint32_t seed);
	void InterrogateAudioEntities(); // inlined
	void AddSampleToRequestedQueue();
	void AddDetailsToRequestedOrderList(uint8_t sample); // inlined in vc
	void AddReflectionsToRequestedQueue();
	void UpdateReflections();
	void AddReleasingSounds();
	void ProcessActiveQueues();
	void ClearRequestedQueue(); // inlined in vc
	void ClearActiveSamples();
	void GenerateIntegerRandomNumberTable();

	void AdjustSamplesVolume(); // inlined
	uint8_t ComputeEmittingVolume(uint8_t emittingVolume, float maxDistance, float distance); // inlined

	// audio logic
	void PreInitialiseGameSpecificSetup();
	void PostInitialiseGameSpecificSetup();
	void PreTerminateGameSpecificShutdown();
	void PostTerminateGameSpecificShutdown();
	void ResetAudioLogicTimers(uint32_t timer);
	void ProcessReverb();
	float GetDistanceSquared(const CVector& v); // inlined in vc
	void CalculateDistance(bool8& condition, float dist);
	CVehicle* FindVehicleOfPlayer();
	void ProcessSpecial();
	void ProcessEntity(int32_t sound);
	void ProcessPhysical(int32_t id);

	// vehicles
	void ProcessVehicle(CVehicle* vehicle);
	bool8 ProcessCarHeli(cVehicleParams& params);
	void ProcessRainOnVehicle(cVehicleParams& params);
	bool8 ProcessReverseGear(cVehicleParams& params);
	void ProcessModelHeliVehicle(cVehicleParams& params);
	void ProcessModelVehicle(cVehicleParams& params);
	bool8 ProcessVehicleFlatTyre(cVehicleParams& params);
	bool8 ProcessVehicleRoadNoise(cVehicleParams& params);
	bool8 ProcessWetRoadNoise(cVehicleParams& params);
	bool8 ProcessVehicleEngine(cVehicleParams& params);
	void UpdateGasPedalAudio(CVehicle* veh, int vehType);
	void PlayerJustGotInCar();
	void PlayerJustLeftCar();
	void AddPlayerCarSample(uint8_t emittingVolume, uint32_t freq, uint32_t sample, uint8_t bank, uint8_t counter, bool8 notLooping);
	void ProcessCesna(cVehicleParams& params);
	void ProcessPlayersVehicleEngine(cVehicleParams& params, CVehicle* veh);
	bool8 ProcessVehicleSkidding(cVehicleParams& params);
	float GetVehicleDriveWheelSkidValue(CVehicle* veh, tWheelState wheelState, float gasPedalAudio, cTransmission* transmission, float velocityChange);
	float GetVehicleNonDriveWheelSkidValue(CVehicle* veh, tWheelState wheelState, cTransmission* transmission, float velocityChange);
	bool8 ProcessVehicleHorn(cVehicleParams& params);
	bool8 UsesSiren(cVehicleParams& params);
	bool8 UsesSirenSwitching(cVehicleParams& params);
	bool8 ProcessVehicleSirenOrAlarm(cVehicleParams& params);
	bool8 UsesReverseWarning(uint32_t model);
	bool8 ProcessVehicleReverseWarning(cVehicleParams& params);
	bool8 ProcessVehicleDoors(cVehicleParams& params);
	bool8 ProcessAirBrakes(cVehicleParams& params);
	bool8 HasAirBrakes(uint32_t model);
	bool8 ProcessEngineDamage(cVehicleParams& params);
	bool8 ProcessCarBombTick(cVehicleParams& params);
	void ProcessVehicleOneShots(cVehicleParams& params);
	bool8 ProcessBoatEngine(cVehicleParams& params);
	bool8 ProcessBoatMovingOverWater(cVehicleParams& params);
	void ProcessPlane(cVehicleParams& params);
	void ProcessJumbo(cVehicleParams& params);
	void ProcessJumboTaxi();
	void ProcessJumboAccel(CPlane* plane);
	void ProcessJumboTakeOff(CPlane* plane);
	void ProcessJumboFlying();
	void ProcessJumboLanding(CPlane* plane);
	void ProcessJumboDecel(CPlane* plane);
	bool8 SetupJumboTaxiSound(uint8_t vol);
	bool8 SetupJumboWhineSound(uint8_t emittingVol, uint32_t freq);
	bool8 SetupJumboEngineSound(uint8_t vol, uint32_t freq);
	bool8 SetupJumboFlySound(uint8_t emittingVol);
	bool8 SetupJumboRumbleSound(uint8_t emittingVol);
	int32_t GetJumboTaxiFreq(); // inlined in vc

	// peds
	void ProcessPed(CPhysical* ped);
	void ProcessPedOneShots(cPedParams& params);
	void SetPedTalkingStatus(CPed* ped, bool8 status);
	void SetPlayersMood(uint8_t mood, uint32_t time);
	void ProcessPlayerMood();

	// ped comments
	void SetupPedComments(cPedParams& params, uint16_t sound);
	uint32_t GetPedCommentSfx(CPed* ped, uint16_t sound);
	void GetPhrase(uint32_t& phrase, uint32_t& prevPhrase, uint32_t sample, uint32_t maxOffset);
	uint32_t GetPlayerTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetGenericMaleTalkSfx(CPed* ped, uint16_t sound); // inlined in vc
	uint32_t GetGenericFemaleTalkSfx(CPed* ped, uint16_t sound); // inlined in vc
	uint32_t GetDefaultTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetCopTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetSwatTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetFBITalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetArmyTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetMedicTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetFiremanTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWFYG1TalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWFYG2TalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetHFYSTTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetHFOSTTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetHMYSTTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetHMOSTTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetHFYRITalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetHFORITalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetHMYRITalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetHMORITalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetHFYBETalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetHFOBETalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetHMYBETalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetHMOBETalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetHFYBUTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetHFYMDTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetHFYCGTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetHFYPRTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetHFOTRTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetHMOTRTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetHMOCATalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetBMYCRTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetBFYSTTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetBFOSTTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetBMYSTTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetBMOSTTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetBFYRITalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetBFORITalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetBMYRITalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetBFYBETalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetBMYBETalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetBFOBETalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetBMOBETalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetBMYBUTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetBFYPRTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetBFOTRTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetBMOTRTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetBMYPITalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetBMYBBTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWMYCRTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWFYSTTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWFYSKTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWMYSKTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWFOSTTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWMYSTTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWMOSTTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWFYRITalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWFORITalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWMYRITalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWMORITalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWFYBETalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWMYBETalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWFOBETalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWMOBETalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWMYCWTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWMYGOTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWFOGOTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWMOGOTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWFYLGTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWMYLGTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWFYBUTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWMYBUTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWMOBUTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWFYPRTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWFOTRTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWMOTRTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWMYPITalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWMOCATalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWFYSHTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWFOSHTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetJFOTOTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetJMOTOTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetHNTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetBKTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetCBTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetSGTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetCLTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetGDTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetPGTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetViceWhiteTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetViceBlackTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetBMODKTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetHMYAPTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWFYJGTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetWMYJGTalkSfx(CPed* ped, uint16_t sound);
	uint32_t GetSpecialCharacterTalkSfx(CPed* ped, int32_t model, uint16_t sound);

	void DebugPlayPedComment(int32_t sound);

	// particles
	void ProcessExplosions(int32_t explosion);
	void ProcessFires(int32_t entity);
	void ProcessWaterCannon(int32_t);

	// script objects
	void ProcessScriptObject(int32_t id);
	void ProcessOneShotScriptObject(uint8_t sound);
	void ProcessLoopingScriptObject(uint8_t sound);

	// misc
	void ProcessWeather(int32_t id);
	void ProcessFrontEnd();
	//void ProcessCrane();
	void ProcessProjectiles();
	void ProcessEscalators();
	void ProcessExtraSounds();
	void ProcessGarages();
	void ProcessFireHydrant();

	// mission audio
	const char* GetMissionAudioLoadedLabel(uint8_t slot);
	bool8 MissionScriptAudioUsesPoliceChannel(uint32_t soundMission);
	void PreloadMissionAudio(uint8_t slot, Const char* name);
	uint8_t GetMissionAudioLoadingStatus(uint8_t slot);
	void SetMissionAudioLocation(uint8_t slot, float x, float y, float z);
	void PlayLoadedMissionAudio(uint8_t slot);
	bool8 ShouldDuckMissionAudio(uint8_t slot);
	bool8 IsMissionAudioSamplePlaying(uint8_t slot);
	bool8 IsMissionAudioSampleFinished(uint8_t slot);
	void ClearMissionAudio(uint8_t slot); // inlined in vc
	void ProcessMissionAudioSlot(uint8_t slot);
	void ProcessMissionAudio();

	// police radio
	void InitialisePoliceRadioZones();
	void InitialisePoliceRadio();
	void ResetPoliceRadio();
	void SetMissionScriptPoliceAudio(uint32_t sfx); // inlined and optimized
	int8_t GetMissionScriptPoliceAudioPlayingStatus();
	void DoPoliceRadioCrackle();
	void ServicePoliceRadio();
	void ServicePoliceRadioChannel(uint8_t wantedLevel);
	bool8 SetupCrimeReport();
	void SetupSuspectLastSeenReport();
	void ReportCrime(eCrimeType crime, const CVector& pos);
	void PlaySuspectLastSeen(float x, float y, float z);
	void AgeCrimes(); // inlined in vc

	// collision stuff
	void ReportCollision(CEntity* entity1, CEntity* entity2, uint8_t surface1, uint8_t surface2, float collisionPower, float intensity2);
	void ServiceCollisions();
	void SetUpOneShotCollisionSound(const cAudioCollision& col);
	void SetUpLoopingCollisionSound(const cAudioCollision& col, uint8_t counter);
	uint32_t SetLoopingCollisionRequestedSfxFreqAndGetVol(const cAudioCollision& audioCollision);
	float GetCollisionOneShotRatio(uint32_t a, float b);
	float GetCollisionLoopingRatio(uint32_t a, uint32_t b, float c); // not used
	float GetCollisionRatio(float a, float b, float c, float d); // inlined in vc

	float Sqrt(float v) const { return v <= 0.0f ? 0.0f : ::Sqrt(v); }
};

/*
   Manual loop points are not on PS2 so let's have these macros to avoid massive ifndefs.
   Setting these manually was pointless anyway since they never change from sdt values.
   What were they thinking?
*/
#define RESET_LOOP_OFFSETS \
	m_sQueueSample.m_nLoopStart = 0; \
	m_sQueueSample.m_nLoopEnd = -1;
#define SET_LOOP_OFFSETS(sample) \
	m_sQueueSample.m_nLoopStart = SampleManager.GetSampleLoopStartOffset(sample); \
	m_sQueueSample.m_nLoopEnd = SampleManager.GetSampleLoopEndOffset(sample);
#define SET_EMITTING_VOLUME(vol) m_sQueueSample.m_nEmittingVolume = vol
#define SET_SOUND_REFLECTION(b) m_sQueueSample.m_bReflections = b
#define SET_SOUND_REVERB(b) m_sQueueSample.m_bReverb = b

extern cAudioManager AudioManager;

enum
{
	PED_COMMENT_VOLUME = 127,
	PED_COMMENT_VOLUME_BEHIND_WALL = 31,
	COLLISION_MAX_DIST = 60,
};
