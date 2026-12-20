#pragma once

#include "audio_enums.h"
#include "soundlist.h"
#include "Crime.h"

#define AEHANDLE_IS_FAILED(h) ((h) < 0)
#define AEHANDLE_IS_OK(h) ((h) >= 0)

#define NO_AUDIO_PROVIDER -3
#define AUDIO_PROVIDER_NOT_DETERMINED -99

class cAudioScriptObject;
class CEntity;

class cDMAudio
{
public:
	~cDMAudio() {}

	void Initialise();
	void Terminate();
	void Service();

	int32_t CreateEntity(eAudioType type, void* UID);
	void DestroyEntity(int32_t audioEntity);
	bool8 GetEntityStatus(int32_t audioEntity);
	void SetEntityStatus(int32_t audioEntity, bool8 status);
	void PlayOneShot(int32_t audioEntity, uint16_t oneShot, float volume);
	void DestroyAllGameCreatedEntities();

	void SetOutputMode(bool8 surround);
	void SetMP3BoostVolume(uint8_t volume);
	void SetEffectsMasterVolume(uint8_t volume);
	void SetMusicMasterVolume(uint8_t volume);
	void SetEffectsFadeVol(uint8_t volume);
	void SetMusicFadeVol(uint8_t volume);

	uint8_t GetNum3DProvidersAvailable();
	char* Get3DProviderName(uint8_t id);

	int8_t AutoDetect3DProviders();

	int8_t GetCurrent3DProviderIndex();
	int8_t SetCurrent3DProvider(uint8_t which);

	void SetSpeakerConfig(int32_t config);

	bool8 IsMP3RadioChannelAvailable();

	void ReleaseDigitalHandle();
	void ReacquireDigitalHandle();

	void SetDynamicAcousticModelingStatus(bool8 status);

	bool8 CheckForAnAudioFileOnCD();

	char GetCDAudioDriveLetter();
	bool8 IsAudioInitialised();

	void ResetPoliceRadio();
	void ReportCrime(eCrimeType crime, CVector const& pos);

	int32_t CreateLoopingScriptObject(cAudioScriptObject* scriptObject);
	void DestroyLoopingScriptObject(int32_t audioEntity);
	void CreateOneShotScriptObject(cAudioScriptObject* scriptObject);

	void PlaySuspectLastSeen(float x, float y, float z);

	void ReportCollision(CEntity* entityA, CEntity* entityB, uint8_t surfaceTypeA, uint8_t surfaceTypeB, float collisionPower, float velocity);

	void PlayFrontEndSound(uint16_t frontend, uint32_t volume);
	void PlayRadioAnnouncement(uint32_t announcement);
	void PlayFrontEndTrack(uint32_t track, bool8 frontendFlag);
	void StopFrontEndTrack();

	void ResetTimers(uint32_t time);

	void ChangeMusicMode(uint8_t mode);

	void PreloadCutSceneMusic(uint32_t track);
	void PlayPreloadedCutSceneMusic();
	void StopCutSceneMusic();

	void PreloadMissionAudio(uint8_t slot, Const char* missionAudio);
	uint8_t GetMissionAudioLoadingStatus(uint8_t slot);
	void SetMissionAudioLocation(uint8_t slot, float x, float y, float z);
	void PlayLoadedMissionAudio(uint8_t slot);
	bool8 IsMissionAudioSamplePlaying(uint8_t slot);
	bool8 IsMissionAudioSampleFinished(uint8_t slot);
	void ClearMissionAudio(uint8_t slot);
	const char* GetMissionAudioLoadedLabel(uint8_t slot);

	uint8_t GetRadioInCar();
	void SetRadioInCar(uint32_t radio);
	void SetRadioChannel(uint32_t radio, int32_t pos);

	void SetStartingTrackPositions(bool8 isStartGame);
	float* GetListenTimeArray();
	uint32_t GetFavouriteRadioStation();
	int32_t GetRadioPosition(uint32_t station);
	void SetPedTalkingStatus(class CPed* ped, bool8 status);
	void SetPlayersMood(uint8_t mood, uint32_t time);
	void ShutUpPlayerTalking(bool8 state);
};
extern cDMAudio DMAudio;
