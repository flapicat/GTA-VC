#include "common.h"

#include "DMAudio.h"
#include "MusicManager.h"
#include "AudioManager.h"
#include "AudioScriptObject.h"
#include "sampman.h"

cDMAudio DMAudio;

void cDMAudio::Initialise()
{
	AudioManager.Initialise();
}

void cDMAudio::Terminate()
{
	AudioManager.Terminate();
}

void cDMAudio::Service()
{
	AudioManager.Service();
}

int32_t cDMAudio::CreateEntity(eAudioType type, void* UID)
{
	return AudioManager.CreateEntity(type, (CPhysical*)UID);
}

void cDMAudio::DestroyEntity(int32_t audioEntity)
{
	AudioManager.DestroyEntity(audioEntity);
}

bool8 cDMAudio::GetEntityStatus(int32_t audioEntity)
{
	return AudioManager.GetEntityStatus(audioEntity);
}

void cDMAudio::SetEntityStatus(int32_t audioEntity, bool8 status)
{
	AudioManager.SetEntityStatus(audioEntity, status);
}

void cDMAudio::PlayOneShot(int32_t audioEntity, uint16_t oneShot, float volume)
{
	AudioManager.PlayOneShot(audioEntity, oneShot, volume);
}

void cDMAudio::DestroyAllGameCreatedEntities()
{
	AudioManager.DestroyAllGameCreatedEntities();
}

void cDMAudio::SetOutputMode(bool8 surround)
{
	AudioManager.SetOutputMode(surround);
}

void cDMAudio::SetMP3BoostVolume(uint8_t volume)
{
	uint8_t vol = volume;
	if (vol > MAX_VOLUME)
		vol = MAX_VOLUME;

	AudioManager.SetMP3BoostVolume(vol);
}

void cDMAudio::SetEffectsMasterVolume(uint8_t volume)
{
	uint8_t vol = volume;
	if (vol > MAX_VOLUME)
		vol = MAX_VOLUME;

	AudioManager.SetEffectsMasterVolume(vol);
}

void cDMAudio::SetMusicMasterVolume(uint8_t volume)
{
	uint8_t vol = volume;
	if (vol > MAX_VOLUME)
		vol = MAX_VOLUME;

	AudioManager.SetMusicMasterVolume(vol);
}

void cDMAudio::SetEffectsFadeVol(uint8_t volume)
{
	uint8_t vol = volume;
	if (vol > MAX_VOLUME)
		vol = MAX_VOLUME;

	AudioManager.SetEffectsFadeVol(vol);
}

void cDMAudio::SetMusicFadeVol(uint8_t volume)
{
	uint8_t vol = volume;
	if (vol > MAX_VOLUME)
		vol = MAX_VOLUME;

	AudioManager.SetMusicFadeVol(vol);
}

uint8_t cDMAudio::GetNum3DProvidersAvailable()
{
	return AudioManager.GetNum3DProvidersAvailable();
}

char* cDMAudio::Get3DProviderName(uint8_t id)
{
	return AudioManager.Get3DProviderName(id);
}

int8_t cDMAudio::AutoDetect3DProviders()
{
	return AudioManager.AutoDetect3DProviders();
}

int8_t cDMAudio::GetCurrent3DProviderIndex()
{
	return AudioManager.GetCurrent3DProviderIndex();
}

int8_t cDMAudio::SetCurrent3DProvider(uint8_t which)
{
	return AudioManager.SetCurrent3DProvider(which);
}

void cDMAudio::SetSpeakerConfig(int32_t config)
{
	AudioManager.SetSpeakerConfig(config);
}

bool8 cDMAudio::IsMP3RadioChannelAvailable()
{
	return AudioManager.IsMP3RadioChannelAvailable();
}

void cDMAudio::ReleaseDigitalHandle()
{
	AudioManager.ReleaseDigitalHandle();
}

void cDMAudio::ReacquireDigitalHandle()
{
	AudioManager.ReacquireDigitalHandle();
}

void cDMAudio::SetDynamicAcousticModelingStatus(bool8 status)
{
	AudioManager.SetDynamicAcousticModelingStatus(status);
}

bool8 cDMAudio::CheckForAnAudioFileOnCD()
{
	return AudioManager.CheckForAnAudioFileOnCD();
}

char cDMAudio::GetCDAudioDriveLetter()
{
	return AudioManager.GetCDAudioDriveLetter();
}

bool8 cDMAudio::IsAudioInitialised()
{
	return AudioManager.IsAudioInitialised();
}

void cDMAudio::ResetPoliceRadio()
{
	AudioManager.ResetPoliceRadio();
}

void cDMAudio::ReportCrime(eCrimeType crime, const CVector& pos)
{
	AudioManager.ReportCrime(crime, pos);
}

int32_t cDMAudio::CreateLoopingScriptObject(cAudioScriptObject* scriptObject)
{
	int32_t audioEntity = AudioManager.CreateEntity(AUDIOTYPE_SCRIPTOBJECT, scriptObject);

	if (AEHANDLE_IS_OK(audioEntity))
		AudioManager.SetEntityStatus(audioEntity, TRUE);

	return audioEntity;
}

void cDMAudio::DestroyLoopingScriptObject(int32_t audioEntity)
{
	AudioManager.DestroyEntity(audioEntity);
}

void cDMAudio::CreateOneShotScriptObject(cAudioScriptObject* scriptObject)
{
	int32_t audioEntity = AudioManager.CreateEntity(AUDIOTYPE_SCRIPTOBJECT, scriptObject);

	if (AEHANDLE_IS_OK(audioEntity))
	{
		AudioManager.SetEntityStatus(audioEntity, TRUE);
		AudioManager.PlayOneShot(audioEntity, scriptObject->AudioId, 0.0f);
	}
}

void cDMAudio::PlaySuspectLastSeen(float x, float y, float z)
{
	AudioManager.PlaySuspectLastSeen(x, y, z);
}

void cDMAudio::ReportCollision(CEntity* entityA, CEntity* entityB, uint8_t surfaceTypeA, uint8_t surfaceTypeB, float collisionPower, float velocity)
{
	AudioManager.ReportCollision(entityA, entityB, surfaceTypeA, surfaceTypeB, collisionPower, velocity);
}

void cDMAudio::PlayFrontEndSound(uint16_t frontend, uint32_t volume)
{
	AudioManager.PlayOneShot(AudioManager.m_nFrontEndEntity, frontend, (float)volume);
}

void cDMAudio::PlayRadioAnnouncement(uint32_t announcement)
{
	MusicManager.PlayAnnouncement(announcement);
}

void cDMAudio::PlayFrontEndTrack(uint32_t track, bool8 frontendFlag)
{
	MusicManager.PlayFrontEndTrack(track, frontendFlag);
}

void cDMAudio::StopFrontEndTrack()
{
	MusicManager.StopFrontEndTrack();
}

void cDMAudio::ResetTimers(uint32_t time)
{
	AudioManager.ResetTimers(time);
}

void cDMAudio::ChangeMusicMode(uint8_t mode)
{
	MusicManager.ChangeMusicMode(mode);
}

void cDMAudio::PreloadCutSceneMusic(uint32_t track)
{
	MusicManager.PreloadCutSceneMusic(track);
}

void cDMAudio::PlayPreloadedCutSceneMusic()
{
	MusicManager.PlayPreloadedCutSceneMusic();
}

void cDMAudio::StopCutSceneMusic()
{
	MusicManager.StopCutSceneMusic();
}

void cDMAudio::PreloadMissionAudio(uint8_t slot, Const char* missionAudio)
{
	AudioManager.PreloadMissionAudio(slot, missionAudio);
}

uint8_t cDMAudio::GetMissionAudioLoadingStatus(uint8_t slot)
{
	return AudioManager.GetMissionAudioLoadingStatus(slot);
}

void cDMAudio::SetMissionAudioLocation(uint8_t slot, float x, float y, float z)
{
	AudioManager.SetMissionAudioLocation(slot, x, y, z);
}

void cDMAudio::PlayLoadedMissionAudio(uint8_t slot)
{
	AudioManager.PlayLoadedMissionAudio(slot);
}

bool8 cDMAudio::IsMissionAudioSamplePlaying(uint8_t slot)
{
	return AudioManager.IsMissionAudioSamplePlaying(slot);
}

bool8 cDMAudio::IsMissionAudioSampleFinished(uint8_t slot)
{
	return AudioManager.IsMissionAudioSampleFinished(slot);
}

void cDMAudio::ClearMissionAudio(uint8_t slot)
{
	AudioManager.ClearMissionAudio(slot);
}

const char* cDMAudio::GetMissionAudioLoadedLabel(uint8_t slot)
{
	return AudioManager.GetMissionAudioLoadedLabel(slot);
}

uint8_t cDMAudio::GetRadioInCar()
{
	return MusicManager.GetRadioInCar();
}

void cDMAudio::SetRadioInCar(uint32_t radio)
{
	MusicManager.SetRadioInCar(radio);
}

void cDMAudio::SetRadioChannel(uint32_t radio, int32_t pos)
{
	MusicManager.SetRadioChannelByScript(radio, pos);
}

void cDMAudio::SetStartingTrackPositions(bool8 isStartGame)
{
	MusicManager.SetStartingTrackPositions(isStartGame);
}

float* cDMAudio::GetListenTimeArray()
{
	return MusicManager.GetListenTimeArray();
}

uint32_t cDMAudio::GetFavouriteRadioStation()
{
	return MusicManager.GetFavouriteRadioStation();
}

int32_t cDMAudio::GetRadioPosition(uint32_t station)
{
	return MusicManager.GetRadioPosition(station);
}

void cDMAudio::SetPedTalkingStatus(CPed* ped, bool8 status)
{
	return AudioManager.SetPedTalkingStatus(ped, status);
}

void cDMAudio::SetPlayersMood(uint8_t mood, uint32_t time)
{
	return AudioManager.SetPlayersMood(mood, time);
}

void cDMAudio::ShutUpPlayerTalking(bool8 state)
{
	AudioManager.m_bIsPlayerShutUp = state;
}
