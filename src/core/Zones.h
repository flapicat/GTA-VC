#pragma once

#include "Game.h"
#include "Gangs.h"
#include "CarCtrl.h"

enum eZoneType
{
	ZONE_DEFAULT,
	ZONE_NAVIG,
	ZONE_INFO,
	ZONE_MAPZONE,
};

class CZone
{
public:
	char name[8];
	float minx;
	float miny;
	float minz;
	float maxx;
	float maxy;
	float maxz;
	eZoneType type;
	eLevelName level;
	int16_t zoneinfoDay;
	int16_t zoneinfoNight;
	CZone* child;
	CZone* parent;
	CZone* next;

	wchar* GetTranslatedName();
};

class CZoneInfo
{
public:
	// Car data
	int16_t carDensity;
	int16_t carThreshold[CCarCtrl::NUM_CAR_CLASSES];
	int16_t boatThreshold[CCarCtrl::NUM_BOAT_CLASSES];
	int16_t gangThreshold[NUM_GANGS];
	int16_t copThreshold;

	// Ped data
	uint16_t pedDensity;
	uint16_t gangPedThreshold[NUM_GANGS];
	uint16_t copPedThreshold;
	uint16_t pedGroup;
};

class CTheZones
{
	static int16_t FindIndex;

	static uint16_t NumberOfAudioZones;
	static int16_t AudioZoneArray[NUMAUDIOZONES];
	static uint16_t TotalNumberOfMapZones;
	static uint16_t TotalNumberOfInfoZones;
	static uint16_t TotalNumberOfNavigationZones;
	static CZone InfoZoneArray[NUMINFOZONES];
	static CZone MapZoneArray[NUMMAPZONES];
	static CZone NavigationZoneArray[NUMNAVIGZONES];
	static uint16_t TotalNumberOfZoneInfos;
	static CZoneInfo ZoneInfoArray[2 * NUMINFOZONES];

public:
	static eLevelName m_CurrLevel;

	static void Init();
	static void Update();
	static void CreateZone(char* name, eZoneType type, float minx, float miny, float minz, float maxx, float maxy, float maxz, eLevelName level);
	static CZone* GetInfoZone(uint16_t i) { return &InfoZoneArray[i]; }
	static CZone* GetNavigationZone(uint16_t i) { return &NavigationZoneArray[i]; }
	static CZone* GetMapZone(uint16_t i) { return &MapZoneArray[i]; }
	static CZone* GetAudioZone(uint16_t i) { return &NavigationZoneArray[AudioZoneArray[i]]; }
	static void PostZoneCreation();
	static void CheckZonesForOverlap();
	static void InsertZoneIntoZoneHierarchy(CZone* zone);
	static bool InsertZoneIntoZoneHierRecursive(CZone* z1, CZone* z2);
	static bool ZoneIsEntirelyContainedWithinOtherZone(CZone* z1, CZone* z2);
	static bool PointLiesWithinZone(const CVector* v, CZone* zone);
	static eLevelName GetLevelFromPosition(const CVector* v);
	static CZone* FindInformationZoneForPosition(const CVector* v);
	static CZone* FindSmallestNavigationZoneForPosition(const CVector* v, bool findDefault, bool findNavig);
	static int16_t FindZoneByLabelAndReturnIndex(char* name, eZoneType type);
	static int16_t FindNextZoneByLabelAndReturnIndex(char* name, eZoneType type);
	static CZoneInfo* GetZoneInfo(const CVector* v, uint8_t day);
	static void GetZoneInfoForTimeOfDay(const CVector* pos, CZoneInfo* info);
	static void SetZoneCarInfo(uint16_t zoneid, uint8_t day, int16_t carDensity, int16_t copCarDensity, const int16_t* gangCarDensities /*[NUMGANGS]*/);
	static void SetZoneCivilianCarInfo(uint16_t zoneid, uint8_t day, const int16_t* carDensities, const int16_t* boatDensities);
	static void SetZonePedInfo(uint16_t zoneid, uint8_t day, int16_t pedDensity, int16_t gang0Density, int16_t gang1Density, int16_t gang2Density,
	                           int16_t gang3Density, int16_t gang4Density, int16_t gang5Density, int16_t gang6Density, int16_t gang7Density,
	                           int16_t gang8Density, int16_t copDensity);
	static void SetCarDensity(uint16_t zoneid, uint8_t day, uint16_t cardensity);
	static void SetPedDensity(uint16_t zoneid, uint8_t day, uint16_t peddensity);
	static void SetPedGroup(uint16_t zoneid, uint8_t day, uint16_t pedgroup);
	static int16_t FindAudioZone(CVector* pos);
	static CZone* GetPointerForNavigationZoneIndex(ssize_t i) { return i == -1 ? nullptr : &NavigationZoneArray[i]; }
	static ssize_t GetIndexForNavigationZonePointer(CZone* zone) { return zone == nullptr ? -1 : zone - NavigationZoneArray; }
	static void AddZoneToAudioZoneArray(CZone* zone);
	static void InitialiseAudioZoneArray();
	static void SaveAllZones(uint8_t* buffer, uint32_t* length);
	static void SaveOneZone(CZone* zone, uint8_t** buffer, uint32_t* length, eZoneType zoneType);
	static void LoadAllZones(uint8_t* buffer, uint32_t length);
	static void LoadOneZone(CZone* zone, uint8_t** buffer, uint32_t* length, eZoneType zoneType);
};
