#pragma once

#include "Game.h"

enum
{
	STREAM_OFFSET_TXD = MODELINFOSIZE,
	STREAM_OFFSET_COL = STREAM_OFFSET_TXD + TXDSTORESIZE,
	STREAM_OFFSET_ANIM = STREAM_OFFSET_COL + COLSTORESIZE,
	NUMSTREAMINFO = STREAM_OFFSET_ANIM + NUMANIMBLOCKS
};

enum StreamFlags
{
	STREAMFLAGS_DONT_REMOVE = 0x01,
	STREAMFLAGS_SCRIPTOWNED = 0x02,
	STREAMFLAGS_DEPENDENCY = 0x04, // Is this right?
	STREAMFLAGS_PRIORITY = 0x08,
	STREAMFLAGS_NOFADE = 0x10,
	STREAMFLAGS_20 = 0x20, // TODO(MIAMI): what's this

	STREAMFLAGS_CANT_REMOVE = STREAMFLAGS_DONT_REMOVE | STREAMFLAGS_SCRIPTOWNED,
	STREAMFLAGS_KEEP_IN_MEMORY = STREAMFLAGS_DONT_REMOVE | STREAMFLAGS_SCRIPTOWNED | STREAMFLAGS_DEPENDENCY,
};

enum StreamLoadState
{
	STREAMSTATE_NOTLOADED = 0,
	STREAMSTATE_LOADED = 1,
	STREAMSTATE_INQUEUE = 2,
	STREAMSTATE_READING = 3, // channel is reading
	STREAMSTATE_STARTED = 4, // first part loaded
};

enum ChannelState
{
	CHANNELSTATE_IDLE = 0,
	CHANNELSTATE_READING = 1,
	CHANNELSTATE_STARTED = 2,
	CHANNELSTATE_ERROR = 3,
};

class CStreamingInfo
{
public:
	CStreamingInfo* m_next;
	CStreamingInfo* m_prev;
	uint8_t m_loadState;
	uint8_t m_flags;

	int16_t m_nextID;
	uint32_t m_position;
	uint32_t m_size;

	bool GetCdPosnAndSize(uint32_t& posn, uint32_t& size);
	void SetCdPosnAndSize(uint32_t posn, uint32_t size);
	void AddToList(CStreamingInfo* link);
	void RemoveFromList();
	uint32_t GetCdSize() { return m_size; }
	bool IsPriority() { return !!(m_flags & STREAMFLAGS_PRIORITY); }
};

struct CStreamingChannel
{
	int32_t streamIds[4];
	int32_t offsets[4];
	int32_t state;
	int32_t field24;
	int32_t position;
	int32_t size;
	int32_t numTries;
	int32_t status; // from CdStream
};

class CDirectory;
class CPtrList;

class CStreaming
{
public:
	static bool ms_disableStreaming;
	static bool ms_bLoadingBigModel;
	static int32_t ms_numModelsRequested;
	static CStreamingInfo ms_aInfoForModel[NUMSTREAMINFO];
	static CStreamingInfo ms_startLoadedList;
	static CStreamingInfo ms_endLoadedList;
	static CStreamingInfo ms_startRequestedList;
	static CStreamingInfo ms_endRequestedList;
	static int32_t ms_oldSectorX;
	static int32_t ms_oldSectorY;
	static int32_t ms_streamingBufferSize;
	static int8_t* ms_pStreamingBuffer[2];
	static size_t ms_memoryUsed;
	static CStreamingChannel ms_channel[2];
	static int32_t ms_channelError;
	static int32_t ms_numVehiclesLoaded;
	static int32_t ms_numPedsLoaded;
	static int32_t ms_vehiclesLoaded[MAXVEHICLESLOADED];
	static int32_t ms_lastVehicleDeleted;
	static bool ms_bIsPedFromPedGroupLoaded[NUMMODELSPERPEDGROUP];
	static CDirectory* ms_pExtraObjectsDir;
	static int32_t ms_numPriorityRequests;
	static int32_t ms_currentPedGrp;
	static int32_t ms_lastCullZone;
	static uint16_t ms_loadedGangs;
	static uint16_t ms_loadedGangCars;
	static int32_t ms_currentPedLoading;
	static int32_t ms_imageOffsets[NUMCDIMAGES];
	static int32_t ms_lastImageRead;
	static int32_t ms_imageSize;
	static size_t ms_memoryAvailable;

	static void Init();
	static void Init2();
	static void ReInit();
	static void Shutdown();
	static void Update();
	static void LoadCdDirectory();
	static void LoadCdDirectory(const char* dirname, int32_t n);
	static bool ConvertBufferToObject(int8_t* buf, int32_t streamId);
	static bool FinishLoadingLargeFile(int8_t* buf, int32_t streamId);
	static bool HasModelLoaded(int32_t id) { return ms_aInfoForModel[id].m_loadState == STREAMSTATE_LOADED; }
	static bool HasTxdLoaded(int32_t id) { return HasModelLoaded(id + STREAM_OFFSET_TXD); }
	static bool HasColLoaded(int32_t id) { return HasModelLoaded(id + STREAM_OFFSET_COL); }
	static bool HasAnimLoaded(int32_t id) { return HasModelLoaded(id + STREAM_OFFSET_ANIM); }
	static bool CanRemoveModel(int32_t id) { return (ms_aInfoForModel[id].m_flags & STREAMFLAGS_CANT_REMOVE) == 0; }
	static bool CanRemoveTxd(int32_t id) { return CanRemoveModel(id + STREAM_OFFSET_TXD); }
	static bool CanRemoveCol(int32_t id) { return CanRemoveModel(id + STREAM_OFFSET_COL); }
	static bool CanRemoveAnim(int32_t id) { return CanRemoveModel(id + STREAM_OFFSET_ANIM); }
	static void RequestModel(int32_t model, int32_t flags);
	static void ReRequestModel(int32_t model) { RequestModel(model, ms_aInfoForModel[model].m_flags); }
	static void RequestTxd(int32_t txd, int32_t flags) { RequestModel(txd + STREAM_OFFSET_TXD, flags); }
	static void ReRequestTxd(int32_t txd) { ReRequestModel(txd + STREAM_OFFSET_TXD); }
	static void RequestCol(int32_t col, int32_t flags) { RequestModel(col + STREAM_OFFSET_COL, flags); }
	static void ReRequestCol(int32_t col) { ReRequestModel(col + STREAM_OFFSET_COL); }
	static void RequestAnim(int32_t col, int32_t flags) { RequestModel(col + STREAM_OFFSET_ANIM, flags); }
	static void ReRequestAnim(int32_t col) { ReRequestModel(col + STREAM_OFFSET_ANIM); }
	static void RequestBigBuildings(eLevelName level);
	static void RequestBigBuildings(eLevelName level, const CVector& pos);
	static void InstanceBigBuildings(eLevelName level, const CVector& pos);
	static void InstanceLoadedModelsInSectorList(CPtrList& list);
	static void InstanceLoadedModels(const CVector& pos);
	static void RequestIslands(eLevelName level);
	static void RequestSpecialModel(int32_t modelId, const char* modelName, int32_t flags);
	static void RequestSpecialChar(int32_t charId, const char* modelName, int32_t flags);
	static bool HasSpecialCharLoaded(int32_t id);
	static void SetMissionDoesntRequireSpecialChar(int32_t id);
	static void DecrementRef(int32_t id);
	static void RemoveModel(int32_t id);
	static void RemoveTxd(int32_t id) { RemoveModel(id + STREAM_OFFSET_TXD); }
	static void RemoveCol(int32_t id) { RemoveModel(id + STREAM_OFFSET_COL); }
	static void RemoveAnim(int32_t id) { RemoveModel(id + STREAM_OFFSET_ANIM); }
	static void RemoveUnusedBuildings(eLevelName level);
	static void RemoveBuildings(eLevelName level);
	static void RemoveBuildingsNotInArea(int32_t area);
	static void RemoveUnusedBigBuildings(eLevelName level);
	static void RemoveIslandsNotUsed(eLevelName level);
	static void RemoveBigBuildings(eLevelName level);
	static bool RemoveLoadedVehicle();
	static bool RemoveLeastUsedModel(uint32_t excludeMask);
	static void RemoveAllUnusedModels();
	static void RemoveUnusedModelsInLoadedList();
	static bool RemoveLoadedZoneModel();
	static int32_t GetAvailableVehicleSlot();
	static bool IsTxdUsedByRequestedModels(int32_t txdId);
	static bool AreAnimsUsedByRequestedModels(int32_t animId);
	static bool AddToLoadedVehiclesList(int32_t modelId);
	static bool IsObjectInCdImage(int32_t id);
	static void SetModelIsDeletable(int32_t id);
	static void SetModelTxdIsDeletable(int32_t id);
	static void SetMissionDoesntRequireModel(int32_t id);
	static void LoadInitialPeds();
	static void LoadInitialWeapons();
	static void LoadInitialVehicles();
	static void StreamVehiclesAndPeds();
	static void StreamZoneModels(const CVector& pos);
	static void RemoveCurrentZonesModels();
	static void LoadBigBuildingsWhenNeeded();

	static int32_t GetCdImageOffset(int32_t lastPosn);
	static int32_t GetNextFileOnCd(int32_t position, bool priority);
	static void RequestModelStream(int32_t ch);
	static bool ProcessLoadingChannel(int32_t ch);
	static void RetryLoadFile(int32_t ch);
	static void LoadRequestedModels();
	static void LoadAllRequestedModels(bool priority);
	static void FlushChannels();
	static void FlushRequestList();

	static void MakeSpaceFor(int32_t size);
	static void ImGonnaUseStreamingMemory();
	static void IHaveUsedStreamingMemory();
	static void UpdateMemoryUsed();

	static void AddModelsToRequestList(const CVector& pos, int32_t flags);
	static void ProcessEntitiesInSectorList(CPtrList& list, float x, float y, float xmin, float ymin, float xmax, float ymax, int32_t flags);
	static void ProcessEntitiesInSectorList(CPtrList& list, int32_t flags);
	static void DeleteFarAwayRwObjects(const CVector& pos);
	static void DeleteAllRwObjects();
	static void DeleteRwObjectsAfterDeath(const CVector& pos);
	static void DeleteRwObjectsBehindCamera(size_t mem); // originally signed
	static void DeleteRwObjectsInSectorList(CPtrList& list);
	static void DeleteRwObjectsInOverlapSectorList(CPtrList& list, int32_t x, int32_t y);
	static bool DeleteRwObjectsBehindCameraInSectorList(CPtrList& list, size_t mem); // originally signed
	static bool DeleteRwObjectsNotInFrustumInSectorList(CPtrList& list, size_t mem); // originally signed

	static void LoadScene(const CVector& pos);
	static void LoadSceneCollision(const CVector& pos);

	static void MemoryCardSave(uint8_t* buffer, uint32_t* length);
	static void MemoryCardLoad(uint8_t* buffer, uint32_t length);

	static void UpdateForAnimViewer();

	static void PrintStreamingBufferState();
};
