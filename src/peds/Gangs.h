#pragma once

#include "PedType.h"

struct CGangInfo
{
	int32_t m_nVehicleMI;
	int32_t m_nPedModel1MI;
	int32_t m_nPedModel2MI;
	int8_t m_nPedModelOverride;
	int32_t m_Weapon1;
	int32_t m_Weapon2;

	CGangInfo();
};

VALIDATE_SIZE(CGangInfo, 0x10);

enum
{
	GANG_CUBAN = 0,
	GANG_HAITIAN,
	GANG_STREET,
	GANG_DIAZ,
	GANG_SECURITY,
	GANG_BIKER,
	GANG_PLAYER,
	GANG_GOLFER,
	GANG_9,
	NUM_GANGS
};

class CGangs
{
public:
	static void Initialise();
	static void SetGangVehicleModel(int16_t, int32_t);
	static void SetGangWeapons(int16_t, int32_t, int32_t);
	static void SetGangPedModelOverride(int16_t, int8_t);
	static int8_t GetGangPedModelOverride(int16_t);
	static void SaveAllGangData(uint8_t*, uint32_t*);
	static void LoadAllGangData(uint8_t*, uint32_t);

	static void SetGangPedModels(int16_t, int32_t, int32_t);
	static void SetWillAttackPlayerWithCops(ePedType type, bool will);
	static bool GetWillAttackPlayerWithCops(ePedType type);
	static int32_t ChooseGangPedModel(int16_t);

	static bool HaveGangModelsLoaded(int16_t gang);
	static int32_t GetGangPedModel1(int16_t gang) { return Gang[gang].m_nPedModel1MI; }
	static int32_t GetGangPedModel2(int16_t gang) { return Gang[gang].m_nPedModel2MI; }
	static int32_t GetGangVehicleModel(int16_t gang) { return Gang[gang].m_nVehicleMI; }
	static CGangInfo* GetGangInfo(int16_t gang) { return &Gang[gang]; }

private:
	static CGangInfo Gang[NUM_GANGS];
	static bool GangAttackWithCops[NUM_GANGS];
};
