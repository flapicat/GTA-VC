#pragma once

#include "config.h"

class CVehicle;
class CCopPed;

enum eSetPieceType
{
	SETPIECE_NONE = 0,
	SETPIECE_TWOCOPCARSINALLEY,
	SETPIECE_CARBLOCKINGPLAYERFROMSIDE,
	SETPIECE_CARRAMMINGPLAYERFROMSIDE,
	SETPIECE_CREATECOPPERONFOOT,
	SETPIECE_CREATETWOCOPPERSONFOOT,
	SETPIECE_TWOCARSBLOCKINGPLAYERFROMSIDE,
	SETPIECE_TWOCARSRAMMINGPLAYERFROMSIDE
};

class CSetPiece
{
public:
	uint8_t m_nType;
	uint32_t m_nLastTimeCreated;
	CVector2D m_vTriggerInf;
	CVector2D m_vTriggerSup;
	CVector2D m_vSpawn1;
	CVector2D m_vSpawn2;
	CVector2D m_vTarget1;
	CVector2D m_vTarget2;

	CVehicle* TryToGenerateCopCar(CVector2D, CVector2D);
	CCopPed* TryToGenerateCopPed(CVector2D);
	void Update();
};

class CSetPieces
{
	static bool bDebug;
	static uint32_t NumSetPieces;
	static CSetPiece aSetPieces[NUM_SETPIECES];

public:
	static void Init();
	static void AddOne(uint8_t type, CVector2D, CVector2D, CVector2D, CVector2D, CVector2D, CVector2D);
	static void Save(uint8_t*, uint32_t*);
	static void Load(uint8_t*, uint32_t);
	static void Update();
};
