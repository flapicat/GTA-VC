#pragma once

#include "Pools.h"
#include "World.h"
#include "WeaponEffects.h"
#include "ParticleType.h"

class CVehicle;
struct CReference;

struct CAddressInReplayBuffer
{
	uint32_t m_nOffset;
	uint8_t* m_pBase;
	uint8_t m_bSlot;
};

struct CStoredAnimationState
{
	uint8_t animId;
	uint8_t time;
	uint8_t speed;
	uint8_t groupId;
	uint8_t secAnimId;
	uint8_t secTime;
	uint8_t secSpeed;
	uint8_t secGroupId;
	uint8_t blendAmount;
	uint8_t partAnimId;
	uint8_t partAnimTime;
	uint8_t partAnimSpeed;
	uint8_t partBlendAmount;
	uint8_t partGroupId;
};

enum
{
	NUM_MAIN_ANIMS_IN_REPLAY = 3,
	NUM_PARTIAL_ANIMS_IN_REPLAY = 6
};

struct CStoredDetailedAnimationState
{
	uint8_t aAnimId[NUM_MAIN_ANIMS_IN_REPLAY];
	uint8_t aCurTime[NUM_MAIN_ANIMS_IN_REPLAY];
	uint8_t aSpeed[NUM_MAIN_ANIMS_IN_REPLAY];
	uint8_t aBlendAmount[NUM_MAIN_ANIMS_IN_REPLAY];
	int8_t aBlendDelta[NUM_MAIN_ANIMS_IN_REPLAY];
	uint8_t aFunctionCallbackID[NUM_MAIN_ANIMS_IN_REPLAY];
	uint16_t aFlags[NUM_MAIN_ANIMS_IN_REPLAY];
	uint8_t aGroupId[NUM_MAIN_ANIMS_IN_REPLAY];
	uint8_t aAnimId2[NUM_PARTIAL_ANIMS_IN_REPLAY];
	uint8_t aCurTime2[NUM_PARTIAL_ANIMS_IN_REPLAY];
	uint8_t aSpeed2[NUM_PARTIAL_ANIMS_IN_REPLAY];
	uint8_t aBlendAmount2[NUM_PARTIAL_ANIMS_IN_REPLAY];
	int8_t aBlendDelta2[NUM_PARTIAL_ANIMS_IN_REPLAY];
	uint8_t aFunctionCallbackID2[NUM_PARTIAL_ANIMS_IN_REPLAY];
	uint16_t aFlags2[NUM_PARTIAL_ANIMS_IN_REPLAY];
	uint8_t aGroupId2[NUM_PARTIAL_ANIMS_IN_REPLAY];
};

#define REPLAY_STUB

class CReplay
{
	enum
	{
		MODE_RECORD = 0,
		MODE_PLAYBACK = 1
	};

	enum
	{
		REPLAYCAMMODE_ASSTORED = 0,
		REPLAYCAMMODE_TOPDOWN,
		REPLAYCAMMODE_FIXED
	};

	enum
	{
		REPLAYPACKET_END = 0,
		REPLAYPACKET_VEHICLE,
		REPLAYPACKET_BIKE,
		REPLAYPACKET_PED_HEADER,
		REPLAYPACKET_PED_UPDATE,
		REPLAYPACKET_GENERAL,
		REPLAYPACKET_CLOCK,
		REPLAYPACKET_WEATHER,
		REPLAYPACKET_ENDOFFRAME,
		REPLAYPACKET_TIMER,
		REPLAYPACKET_BULLET_TRACES,
		REPLAYPACKET_PARTICLE,
		REPLAYPACKET_MISC
	};

	enum
	{
		REPLAYBUFFER_UNUSED = 0,
		REPLAYBUFFER_PLAYBACK = 1,
		REPLAYBUFFER_RECORD = 2
	};

	enum
	{
		NUM_REPLAYBUFFERS = 8,
		REPLAYBUFFERSIZE = 100000
	};

	struct tGeneralPacket
	{
		uint8_t type;
		bool in_rcvehicle;
		CMatrix camera_pos;
		CVector player_pos;
	};

	VALIDATE_SIZE(tGeneralPacket, 88);

	struct tClockPacket
	{
		uint8_t type;
		uint8_t hours;
		uint8_t minutes;

	private:
		uint8_t __align;
	};
	VALIDATE_SIZE(tClockPacket, 4);

	struct tWeatherPacket
	{
		uint8_t type;
		uint8_t old_weather;
		uint8_t new_weather;
		float interpolation;
	};
	VALIDATE_SIZE(tWeatherPacket, 8);

	struct tTimerPacket
	{
		uint8_t type;
		uint32_t timer;
	};
	VALIDATE_SIZE(tTimerPacket, 8);

	struct tPedHeaderPacket
	{
		uint8_t type;
		uint8_t index;
		uint16_t mi;
		uint8_t pedtype;

	private:
		uint8_t __align[3];
	};
	VALIDATE_SIZE(tPedHeaderPacket, 8);

	struct tBulletTracePacket
	{
		uint8_t type;
		uint8_t frames;
		uint8_t lifetime;
		uint8_t index;
		CVector inf;
		CVector sup;
	};
	VALIDATE_SIZE(tBulletTracePacket, 28);

	struct tEndOfFramePacket
	{
		uint8_t type;

	private:
		uint8_t __align[3];
	};
	VALIDATE_SIZE(tEndOfFramePacket, 4);

	struct tPedUpdatePacket
	{
		uint8_t type;
		uint8_t index;
		int8_t heading;
		int8_t vehicle_index;
		CStoredAnimationState anim_state;
		CCompressedMatrixNotAligned matrix;
		uint16_t weapon_model;
		int8_t assoc_group_id;
		bool is_visible;
	};
	VALIDATE_SIZE(tPedUpdatePacket, 40);

	struct tVehicleUpdatePacket
	{
		uint8_t type;
		uint8_t index;
		uint8_t health;
		uint8_t acceleration;
		CCompressedMatrixNotAligned matrix;
		int8_t door_angles[2];
		uint16_t mi;
		uint32_t panels;
		int8_t velocityX;
		int8_t velocityY;
		int8_t velocityZ;
		union
		{
			int8_t car_gun;
			int8_t wheel_state;
		};
		uint8_t wheel_susp_dist[4];
		uint8_t wheel_rotation[4];
		uint8_t door_status;
		uint8_t primary_color;
		uint8_t secondary_color;
		bool render_scorched;
		int8_t skimmer_speed;
		int8_t vehicle_type;
	};
	VALIDATE_SIZE(tVehicleUpdatePacket, 52);

	struct tBikeUpdatePacket
	{
		uint8_t type;
		uint8_t index;
		uint8_t health;
		uint8_t acceleration;
		CCompressedMatrixNotAligned matrix;
		int8_t door_angles[2];
		uint16_t mi;
		int8_t velocityX;
		int8_t velocityY;
		int8_t velocityZ;
		int8_t wheel_state;
		uint8_t wheel_susp_dist[4];
		uint8_t wheel_rotation[4];
		uint8_t primary_color;
		uint8_t secondary_color;
		int8_t lean_angle;
		int8_t wheel_angle;
	};
	VALIDATE_SIZE(tBikeUpdatePacket, 44);

	struct tParticlePacket
	{
		uint8_t type;
		uint8_t particle_type;
		int8_t dir_x;
		int8_t dir_y;
		int8_t dir_z;
		uint8_t r;
		uint8_t g;
		uint8_t b;
		uint8_t a;
		int16_t pos_x;
		int16_t pos_y;
		int16_t pos_z;
		float size;
	};
	VALIDATE_SIZE(tParticlePacket, 20);

	struct tMiscPacket
	{
		uint8_t type;
		uint32_t cam_shake_start;
		float cam_shake_strength;
		uint8_t cur_area;
		uint8_t video_cam : 1;
		uint8_t lift_cam : 1;
	};

	VALIDATE_SIZE(tMiscPacket, 16);

private:
	static uint8_t Mode;
	static CAddressInReplayBuffer Record;
	static CAddressInReplayBuffer Playback;
	static uint8_t* pBuf0;
	static CAutomobile* pBuf1;
	static uint8_t* pBuf2;
	static CPlayerPed* pBuf3;
	static uint8_t* pBuf4;
	static CCutsceneObject* pBuf5;
	static uint8_t* pBuf6;
	static CPtrNode* pBuf7;
	static uint8_t* pBuf8;
	static CEntryInfoNode* pBuf9;
	static uint8_t* pBuf10;
	static CDummyPed* pBuf11;
	static uint8_t* pRadarBlips;
	static uint8_t* pStoredCam;
	static uint8_t* pWorld1;
	static CReference* pEmptyReferences;
	static CStoredDetailedAnimationState* pPedAnims;
	static uint8_t* pPickups;
	static uint8_t* pReferences;
	static uint8_t BufferStatus[NUM_REPLAYBUFFERS];
	static uint8_t Buffers[NUM_REPLAYBUFFERS][REPLAYBUFFERSIZE];
	static bool bPlayingBackFromFile;
	static bool bReplayEnabled;
	static uint32_t SlowMotion;
	static uint32_t FramesActiveLookAroundCam;
	static bool bDoLoadSceneWhenDone;
	static CPtrNode* WorldPtrList;
	static CPtrNode* BigBuildingPtrList;
	static CWanted PlayerWanted;
	static CPlayerInfo PlayerInfo;
	static uint32_t Time1;
	static uint32_t Time2;
	static uint32_t Time3;
	static uint32_t Time4;
	static uint32_t Frame;
	static uint8_t ClockHours;
	static uint8_t ClockMinutes;
	static uint16_t OldWeatherType;
	static uint16_t NewWeatherType;
	static float WeatherInterpolationValue;
	static float TimeStepNonClipped;
	static float TimeStep;
	static float TimeScale;
	static float CameraFixedX;
	static float CameraFixedY;
	static float CameraFixedZ;
	static int32_t OldRadioStation;
	static int8_t CameraMode;
	static bool bAllowLookAroundCam;
	static float LoadSceneX;
	static float LoadSceneY;
	static float LoadSceneZ;
	static float CameraFocusX;
	static float CameraFocusY;
	static float CameraFocusZ;
	static bool bPlayerInRCBuggy;
	static float fDistanceLookAroundCam;
	static float fAlphaAngleLookAroundCam;
	static float fBetaAngleLookAroundCam;
	static int ms_nNumCivMale_Stored;
	static int ms_nNumCivFemale_Stored;
	static int ms_nNumCop_Stored;
	static int ms_nNumEmergency_Stored;
	static int ms_nNumGang1_Stored;
	static int ms_nNumGang2_Stored;
	static int ms_nNumGang3_Stored;
	static int ms_nNumGang4_Stored;
	static int ms_nNumGang5_Stored;
	static int ms_nNumGang6_Stored;
	static int ms_nNumGang7_Stored;
	static int ms_nNumGang8_Stored;
	static int ms_nNumGang9_Stored;
	static int ms_nNumDummy_Stored;
	static int ms_nTotalCarPassengerPeds_Stored;
	static int ms_nTotalCivPeds_Stored;
	static int ms_nTotalGangPeds_Stored;
	static int ms_nTotalPeds_Stored;
	static int ms_nTotalMissionPeds_Stored;
	static uint8_t* pGarages;
	static CFire* FireArray;
	static uint32_t NumOfFires;
	static uint8_t* paProjectileInfo;
	static uint8_t* paProjectiles;
	static uint8_t CurrArea;
	static int nHandleOfPlayerPed[NUMPLAYERS];

public:
	static void Init() REPLAY_STUB;
	static void DisableReplays() REPLAY_STUB;
	static void EnableReplays() REPLAY_STUB;
	static void Update() REPLAY_STUB;
	static void FinishPlayback() REPLAY_STUB;
	static void EmptyReplayBuffer() REPLAY_STUB;
	static void Display() REPLAY_STUB;
	static void TriggerPlayback(uint8_t cam_mode, float cam_x, float cam_y, float cam_z, bool load_scene) REPLAY_STUB;
	static void StreamAllNecessaryCarsAndPeds() REPLAY_STUB;
	static void RecordParticle(tParticleType type, CVector const& vecPos, CVector const& vecDir, float fSize, RwRGBA const& color) REPLAY_STUB;

	static bool ShouldStandardCameraBeProcessed();
	static bool IsPlayingBack() { return Mode == MODE_PLAYBACK; }
	static bool IsPlayingBackFromFile() { return bPlayingBackFromFile; }

private:
	static void RecordThisFrame();
	static void StorePedUpdate(CPed* ped, int id);
	static void StorePedAnimation(CPed* ped, CStoredAnimationState* state);
	static void StoreDetailedPedAnimation(CPed* ped, CStoredDetailedAnimationState* state);
	static void ProcessPedUpdate(CPed* ped, float interpolation, CAddressInReplayBuffer* buffer);
	static void RetrievePedAnimation(CPed* ped, CStoredAnimationState* state);
	static void RetrieveDetailedPedAnimation(CPed* ped, CStoredDetailedAnimationState* state);
	static void PlaybackThisFrame();
	static void TriggerPlaybackLastCoupleOfSeconds(uint32_t, uint8_t, float, float, float, uint32_t);
	static bool FastForwardToTime(uint32_t);
	static void StoreCarUpdate(CVehicle* vehicle, int id);
	static void StoreBikeUpdate(CVehicle* vehicle, int id);
	static void ProcessCarUpdate(CVehicle* vehicle, float interpolation, CAddressInReplayBuffer* buffer);
	static void ProcessBikeUpdate(CVehicle* vehicle, float interpolation, CAddressInReplayBuffer* buffer);
	static bool PlayBackThisFrameInterpolation(CAddressInReplayBuffer* buffer, float interpolation, uint32_t* pTimer);
	static void ProcessReplayCamera();
	static void StoreStuffInMem();
	static void RestoreStuffFromMem();
	static void EmptyPedsAndVehiclePools();
	static void EmptyAllPools();
	static void MarkEverythingAsNew();
	static void SaveReplayToHD();
	static void PlayReplayFromHD(); // out of class in III PC and later because of SecuROM
	static void FindFirstFocusCoordinate(CVector* coord);
	static void ProcessLookAroundCam();
	static size_t FindSizeOfPacket(uint8_t);
	static void GoToNextBlock();
};
