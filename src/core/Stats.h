#pragma once

#include "PedType.h"
#include "audio_enums.h"

class CStats
{
public:
	enum
	{
		TOTAL_FASTEST_TIMES = 23,
		TOTAL_HIGHEST_SCORES = 5,
		TOTAL_BEST_POSITIONS = 1,
		TOTAL_PROPERTIES = 15
	};
	static int32_t SeagullsKilled;
	static int32_t DaysPassed;
	static int32_t HeadsPopped;
	static int32_t CommercialPassed;
	static int32_t IndustrialPassed;
	static int32_t SuburbanPassed;
	static int32_t NumberKillFrenziesPassed;
	static int32_t PeopleKilledByOthers;
	static int32_t HelisDestroyed;
	static int32_t PedsKilledOfThisType[NUM_PEDTYPES];
	static int32_t TimesDied;
	static int32_t TimesArrested;
	static int32_t KillsSinceLastCheckpoint;
	static float DistanceTravelledByCar;
	static float DistanceTravelledByHelicoptor;
	static float DistanceTravelledByBike;
	static float DistanceTravelledByBoat;
	static float DistanceTravelledByPlane;
	static float DistanceTravelledByGolfCart;
	static float DistanceTravelledOnFoot;
	static int32_t FlightTime;
	static int32_t TimesDrowned;
	static int32_t PhotosTaken;
	static float LoanSharks;
	static float StoresKnockedOff;
	static float MovieStunts;
	static float Assassinations;
	static float PizzasDelivered;
	static float GarbagePickups;
	static float IceCreamSold;
	static float TopShootingRangeScore;
	static float ShootingRank;
	static int32_t CarsExploded;
	static int32_t BoatsExploded;
	static int32_t WantedStarsAttained;
	static int32_t WantedStarsEvaded;
	static int32_t PeopleKilledByPlayer;
	static float ProgressMade;
	static float TotalProgressInGame;
	static float MaximumJumpDistance;
	static float MaximumJumpHeight;
	static int32_t MaximumJumpFlips;
	static int32_t MaximumJumpSpins;
	static int32_t BestStuntJump;
	static int32_t NumberOfUniqueJumpsFound;
	static int32_t TotalNumberOfUniqueJumps;
	static int32_t PassengersDroppedOffWithTaxi;
	static int32_t MoneyMadeWithTaxi;
	static int32_t MissionsGiven;
	static int32_t MissionsPassed;
	static char LastMissionPassedName[8];
	static int32_t TotalLegitimateKills;
	static int32_t LivesSavedWithAmbulance;
	static int32_t CriminalsCaught;
	static int32_t HighestLevelAmbulanceMission;
	static int32_t HighestLevelVigilanteMission;
	static int32_t HighestLevelFireMission;
	static int32_t FiresExtinguished;
	static int32_t TotalNumberKillFrenzies;
	static int32_t TotalNumberMissions;
	static int32_t RoundsFiredByPlayer;
	static int32_t KgsOfExplosivesUsed;
	static int32_t BulletsThatHit;
	static int32_t BestTimeBombDefusal;
	static int32_t FastestTimes[TOTAL_FASTEST_TIMES];
	static int32_t HighestScores[TOTAL_HIGHEST_SCORES];
	static int32_t BestPositions[TOTAL_BEST_POSITIONS];
	static bool PropertyOwned[TOTAL_PROPERTIES];
	static int32_t NumPropertyOwned;
	static int32_t PropertyDestroyed;
	static float HighestChaseValue;
	static int32_t CheatedCount;
	static int32_t ShowChaseStatOnScreen;
	static int32_t PamphletMissionPassed;
	static bool abSonyCDs[1];
	static int32_t BloodRingKills;
	static int32_t BloodRingTime;
	static float FavoriteRadioStationList[NUM_RADIOS];
	static int32_t Sprayings;
	static float AutoPaintingBudget;
	static int32_t NoMoreHurricanes;
	static float FashionBudget;
	static float PropertyBudget;
	static float WeaponBudget;
	static int32_t SafeHouseVisits;
	static int32_t TyresPopped;

	static int32_t LongestWheelie;
	static int32_t LongestStoppie;
	static int32_t Longest2Wheel;
	static float LongestWheelieDist;
	static float LongestStoppieDist;
	static float Longest2WheelDist;

public:
	static void Init();
	static void RegisterFastestTime(int32_t, int32_t);
	static void RegisterHighestScore(int32_t, int32_t);
	static void RegisterBestPosition(int32_t, int32_t);
	static void AnotherLifeSavedWithAmbulance();
	static void AnotherCriminalCaught();
	static void RegisterLevelAmbulanceMission(int32_t);
	static void RegisterLevelVigilanteMission(int32_t);
	static void RegisterLevelFireMission(int32_t);
	static void AnotherFireExtinguished();
	static wchar* FindCriminalRatingString();
	static wchar* FindChaseString(float fMediaLevel);
	static void AnotherKillFrenzyPassed();
	static void SetTotalNumberKillFrenzies(int32_t);
	static void SetTotalNumberMissions(int32_t);
	static void CheckPointReachedSuccessfully()
	{
		TotalLegitimateKills += KillsSinceLastCheckpoint;
		KillsSinceLastCheckpoint = 0;
	};
	static void CheckPointReachedUnsuccessfully() { KillsSinceLastCheckpoint = 0; };
	static int32_t FindCriminalRatingNumber();
	static void SaveStats(uint8_t* buf, uint32_t* size);
	static void LoadStats(uint8_t* buf, uint32_t size);
	static float GetPercentageProgress();

	static void MoneySpentOnWeapons(int32_t);
	static void MoneySpentOnProperty(int32_t);
	static void MoneySpentOnAutoPainting(int32_t);
	static void MoneySpentOnFashion(int32_t);

	static void NumOfVisitsFromLoanSharks(int32_t);
	static void NumOfStoresKnockedOff(int32_t);
	static void NumOfMovieStunts(int32_t);
	static void NumOfAssassinations(int32_t);
	static void NumOfPizzasDelivered(int32_t);
	static void NumOfGarbagePickups(int32_t);
	static void NumOfIceCreamSold(int32_t);
	static void AddNumBloodRingKills(int32_t);

	static void LongestTimeInBloodRing(int32_t);
	static void AddPropertyAsOwned(int32_t);
	static void PopulateFavoriteRadioStationList();
	static float GetFavoriteRadioStationList(int32_t);
	static void BuildStatLine(Const char*, void*, int, void*, int);
	static int ConstructStatLine(int);
};
