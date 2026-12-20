#pragma once
class CEntity;

enum eZoneAttribs
{
	ATTRZONE_CAMCLOSEIN = 1,
	ATTRZONE_STAIRS = 2,
	ATTRZONE_1STPERSON = 4,
	ATTRZONE_NORAIN = 8,
	ATTRZONE_NOPOLICE = 0x10,
	ATTRZONE_NOTCULLZONE = 0x20,
	ATTRZONE_DOINEEDCOLLISION = 0x40,
	ATTRZONE_SUBWAYVISIBLE = 0x80,
	ATTRZONE_POLICEABANDONCARS = 0x100,
	ATTRZONE_ROOMFORAUDIO = 0x200,
	ATTRZONE_WATERFUDGE = 0x400,
};

struct CAttributeZone
{
	int16_t minx;
	int16_t maxx;
	int16_t miny;
	int16_t maxy;
	int16_t minz;
	int16_t maxz;
	int16_t attributes;
	int16_t wantedLevel;
};

class CCullZones
{
public:
	static int32_t NumAttributeZones;
	static CAttributeZone aAttributeZones[NUMATTRIBZONES];

	static int32_t CurrentWantedLevelDrop_Player;
	static int32_t CurrentFlags_Camera;
	static int32_t CurrentFlags_Player;
	static bool bCurrentSubwayIsInvisible;
	static bool bAtBeachForAudio;

	static void Init();
	static void Update();
	static void UpdateAtBeachForAudio();
	static void ForceCullZoneCoors(CVector coors);
	static int32_t FindAttributesForCoors(CVector coors, int32_t* wantedLevel);
	static CAttributeZone* FindZoneWithStairsAttributeForPlayer();
	static void MarkSubwayAsInvisible(bool visible);
	static void AddCullZone(CVector const& position, float minx, float maxx, float miny, float maxy, float minz, float maxz, uint16_t flag,
	                        int16_t wantedLevel);
	static bool CamCloseInForPlayer() { return (CurrentFlags_Player & ATTRZONE_CAMCLOSEIN) != 0; }
	static bool CamStairsForPlayer() { return (CurrentFlags_Player & ATTRZONE_STAIRS) != 0; }
	static bool Cam1stPersonForPlayer() { return (CurrentFlags_Player & ATTRZONE_1STPERSON) != 0; }
	static bool NoPolice() { return (CurrentFlags_Player & ATTRZONE_NOPOLICE) != 0; }
	static bool DoINeedToLoadCollision() { return (CurrentFlags_Player & ATTRZONE_DOINEEDCOLLISION) != 0; }
	static bool PlayerNoRain() { return (CurrentFlags_Player & ATTRZONE_NORAIN) != 0; }
	static bool CamNoRain() { return (CurrentFlags_Camera & ATTRZONE_NORAIN) != 0; }
	static bool PoliceAbandonCars() { return (CurrentFlags_Camera & ATTRZONE_POLICEABANDONCARS) != 0; }
	static bool InRoomForAudio() { return (CurrentFlags_Camera & ATTRZONE_ROOMFORAUDIO) != 0; }
	static bool WaterFudge() { return (CurrentFlags_Camera & ATTRZONE_WATERFUDGE) != 0; }
	static int32_t GetWantedLevelDrop() { return CurrentWantedLevelDrop_Player; }
};
