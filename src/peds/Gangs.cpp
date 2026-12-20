#include "common.h"

#include "ModelIndices.h"
#include "Gangs.h"
#include "General.h"
#include "Streaming.h"
#include "Weapon.h"
#include "SaveBuf.h"

CGangInfo CGangs::Gang[NUM_GANGS];
bool CGangs::GangAttackWithCops[NUM_GANGS];

CGangInfo::CGangInfo()
    : m_nVehicleMI(-1),
      m_nPedModel1MI(-1),
      m_nPedModel2MI(-1),
      m_nPedModelOverride(-1),
      m_Weapon1(WEAPONTYPE_UNARMED),
      m_Weapon2(WEAPONTYPE_UNARMED)
{}

void CGangs::Initialise()
{
	SetGangPedModels(GANG_CUBAN, MI_CBA, MI_CBB);
	SetGangPedModels(GANG_HAITIAN, MI_HNA, MI_HNB);
	SetGangPedModels(GANG_STREET, MI_SGA, MI_SGB);
	SetGangPedModels(GANG_DIAZ, MI_CLA, MI_CLB);
	SetGangPedModels(GANG_SECURITY, MI_GDA, MI_GDB);
	SetGangPedModels(GANG_BIKER, MI_BKA, MI_BKB);
	SetGangPedModels(GANG_PLAYER, MI_PGA, MI_PGB);
	SetGangPedModels(GANG_GOLFER, MI_WFOGO, MI_WMOGO);
	SetGangVehicleModel(GANG_CUBAN, MI_CUBAN);
	SetGangVehicleModel(GANG_HAITIAN, MI_VOODOO);
	SetGangVehicleModel(GANG_STREET, MI_GANGBUR);
	SetGangVehicleModel(GANG_DIAZ, -1);
	SetGangVehicleModel(GANG_SECURITY, -1);
	SetGangVehicleModel(GANG_BIKER, MI_ANGEL);
	SetGangVehicleModel(GANG_PLAYER, -1);
	SetGangVehicleModel(GANG_GOLFER, MI_CADDY);
	SetGangWeapons(GANG_GOLFER, WEAPONTYPE_GOLFCLUB, WEAPONTYPE_GOLFCLUB);
	for (int i = 0; i < NUM_GANGS; i++)
		SetGangPedModelOverride(i, -1);
}

bool CGangs::HaveGangModelsLoaded(int16_t gang)
{
	CGangInfo* pGangInfo = GetGangInfo(gang);
	return CStreaming::HasModelLoaded(pGangInfo->m_nPedModel1MI) && CStreaming::HasModelLoaded(pGangInfo->m_nPedModel2MI);
}

void CGangs::SetGangPedModels(int16_t gang, int32_t mi1, int32_t mi2)
{
	GetGangInfo(gang)->m_nPedModel1MI = mi1;
	GetGangInfo(gang)->m_nPedModel2MI = mi2;
}

void CGangs::SetWillAttackPlayerWithCops(ePedType type, bool will)
{
	if (type >= PEDTYPE_GANG1 && type <= PEDTYPE_GANG9)
		GangAttackWithCops[type - PEDTYPE_GANG1] = will;
}

bool CGangs::GetWillAttackPlayerWithCops(ePedType type)
{
	if (type >= PEDTYPE_GANG1 && type <= PEDTYPE_GANG9)
		return GangAttackWithCops[type - PEDTYPE_GANG1];
	return false;
}

int32_t CGangs::ChooseGangPedModel(int16_t gang)
{
	CGangInfo* pGangInfo = GetGangInfo(gang);
	if (pGangInfo->m_nPedModelOverride != -1 || CGeneral::GetRandomTrueFalse())
		return pGangInfo->m_nPedModel1MI;
	else
		return pGangInfo->m_nPedModel2MI;
}

void CGangs::SetGangVehicleModel(int16_t gang, int32_t model)
{
	GetGangInfo(gang)->m_nVehicleMI = model;
}

void CGangs::SetGangWeapons(int16_t gang, int32_t weapon1, int32_t weapon2)
{
	CGangInfo* gi = GetGangInfo(gang);
	gi->m_Weapon1 = weapon1;
	gi->m_Weapon2 = weapon2;
}

void CGangs::SetGangPedModelOverride(int16_t gang, int8_t ovrd)
{
	GetGangInfo(gang)->m_nPedModelOverride = ovrd;
}

int8_t CGangs::GetGangPedModelOverride(int16_t gang)
{
	return GetGangInfo(gang)->m_nPedModelOverride;
}

void CGangs::SaveAllGangData(uint8_t* buf, uint32_t* size)
{
	INITSAVEBUF

	*size = SAVE_HEADER_SIZE + sizeof(Gang);
	WriteSaveHeader(buf, 'G', 'N', 'G', '\0', *size - SAVE_HEADER_SIZE);
	for (int i = 0; i < NUM_GANGS; i++)
		WriteSaveBuf(buf, Gang[i]);

	VALIDATESAVEBUF(*size);
}

void CGangs::LoadAllGangData(uint8_t* buf, uint32_t size)
{
	Initialise();

	INITSAVEBUF
	CheckSaveHeader(buf, 'G', 'N', 'G', '\0', size - SAVE_HEADER_SIZE);

	for (int i = 0; i < NUM_GANGS; i++)
		ReadSaveBuf(&Gang[i], buf);
	VALIDATESAVEBUF(size);
}
