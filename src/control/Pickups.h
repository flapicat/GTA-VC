#pragma once
#include "Weapon.h"

enum ePickupType
{
	PICKUP_NONE = 0,
	PICKUP_IN_SHOP,
	PICKUP_ON_STREET,
	PICKUP_ONCE,
	PICKUP_ONCE_TIMEOUT,
	PICKUP_ONCE_TIMEOUT_SLOW,
	PICKUP_COLLECTABLE1,
	PICKUP_IN_SHOP_OUT_OF_STOCK,
	PICKUP_MONEY,
	PICKUP_MINE_INACTIVE,
	PICKUP_MINE_ARMED,
	PICKUP_NAUTICAL_MINE_INACTIVE,
	PICKUP_NAUTICAL_MINE_ARMED,
	PICKUP_FLOATINGPACKAGE,
	PICKUP_FLOATINGPACKAGE_FLOATING,
	PICKUP_ON_STREET_SLOW,
	PICKUP_ASSET_REVENUE,
	PICKUP_PROPERTY_LOCKED,
	PICKUP_PROPERTY_FORSALE,
	PICKUP_NUMOFTYPES
};

class CEntity;
class CObject;
class CVehicle;
class CPlayerPed;

class CPickup
{
public:
	CVector m_vecPos;
	float m_fRevenue;
	CObject* m_pObject;
	CObject* m_pExtraObject;
	uint32_t m_nQuantity;
	uint32_t m_nTimer;
	uint16_t m_nMoneySpeed;
	int16_t m_eModelIndex;
	uint16_t m_nIndex;
	char m_sTextKey[8];
	uint8_t m_eType;
	bool m_bRemoved;
	uint8_t m_bWasAmmoCollected : 1;
	uint8_t m_bWasControlMessageShown : 1;

	CObject* GiveUsAPickUpObject(CObject** object, CObject** extraObject, int32_t handle, int32_t extraHandle);
	bool Update(CPlayerPed* player, CVehicle* vehicle, int playerId);
	void GetRidOfObjects();
	void ExtractAmmoFromPickup(CPlayerPed* player);
	void ProcessGunShot(CVector* vec1, CVector* vec2);

private:
	inline bool IsMine() { return m_eType >= PICKUP_MINE_INACTIVE && m_eType <= PICKUP_FLOATINGPACKAGE_FLOATING; }
	inline bool CanBePickedUp(CPlayerPed* player, int playerId);
	inline void Remove();
};

VALIDATE_SIZE(CPickup, 0x1C);

struct tPickupMessage
{
	CVector2D m_pos;
	eWeaponType m_weaponType;
	CVector2D m_dist;
	CRGBA m_color;
	uint8_t m_bOutOfStock;
	uint8_t m_quantity;
	uint16_t money;
};

class CPickups
{
	static int32_t aPickUpsCollected[NUMCOLLECTEDPICKUPS];
	static int16_t CollectedPickUpIndex;
	static int16_t NumMessages;
	static tPickupMessage aMessages[NUMPICKUPMESSAGES];

public:
	static int32_t PlayerOnWeaponPickup;

	static void Init();
	static void Update();
	static void RenderPickUpText();
	static void DoCollectableEffects(CEntity* ent);
	static void DoMoneyEffects(CEntity* ent);
	static void DoMineEffects(CEntity* ent);
	static void DoPickUpEffects(CEntity* ent);
	static int32_t GenerateNewOne(CVector pos, uint32_t modelIndex, uint8_t type, uint32_t quantity, uint32_t rate = 0, bool highPriority = false,
	                              char* pText = nullptr);
	static int32_t GenerateNewOne_WeaponType(CVector pos, eWeaponType weaponType, uint8_t type, uint32_t quantity);
	static void RemovePickUp(int32_t pickupIndex);
	static void AddToCollectedPickupsArray(int32_t index);
	static bool IsPickUpPickedUp(int32_t pickupId);
	static int32_t ModelForWeapon(eWeaponType weaponType);
	static enum eWeaponType WeaponForModel(int32_t model);
	static int32_t GetActualPickupIndex(int32_t index);
	static int32_t GetNewUniquePickupIndex(int32_t slot);
	static void PassTime(uint32_t time);
	static bool GivePlayerGoodiesWithPickUpMI(int16_t modelIndex, int playerIndex);
	static bool TestForPickupsInBubble(CVector pos, float range);
	static bool TryToMerge_WeaponType(CVector pos, eWeaponType weapon, uint8_t type, uint32_t quantity, bool unused);
	static void CreateSomeMoney(CVector, int);
	static void DetonateMinesHitByGunShot(CVector* vec1, CVector* vec2);
	static void RemoveUnnecessaryPickups(const CVector& center, float radius);
	static void Load(uint8_t* buf, uint32_t size);
	static void Save(uint8_t* buf, uint32_t* size);

	static CPickup aPickUps[NUMPICKUPS];

	// unused
	static bool bPickUpcamActivated;
	static CVehicle* pPlayerVehicle;
	static CVector StaticCamCoors;
	static uint32_t StaticCamStartTime;

	static void RemoveAllPickupsOfACertainWeaponGroupWithNoAmmo(eWeaponType);
	static CPickup* FindPickUpForThisObject(CEntity*);
};

extern uint16_t AmmoForWeapon[WEAPONTYPE_TOTALWEAPONS + 1];
extern uint16_t AmmoForWeapon_OnStreet[WEAPONTYPE_TOTALWEAPONS + 1];
extern uint16_t CostOfWeapon[WEAPONTYPE_TOTALWEAPONS + 3];

extern int32_t CollectPickupBuffer;

enum ePacmanPickupType
{
	PACMAN_NONE,
	PACMAN_SCRAMBLE,
	PACMAN_RACE,
};

class CPacManPickup
{
public:
	CVector m_vecPosn;
	CObject* m_pObject;
	uint8_t m_eType;

	void Update();
};

class CPacManPickups
{
	friend class CPacManPickup;

	static CPacManPickup aPMPickUps[NUMPACMANPICKUPS];
	static CVector LastPickUpCoors;
	static int PillsEatenInRace;
	static bool bPMActive;

public:
	static void Init();
	static void Update();
	static void GeneratePMPickUps(CVector, float, int16_t, uint8_t);
	static void GeneratePMPickUpsForRace(int32_t);
	static void GenerateOnePMPickUp(CVector);
	static void Render();
	static void StartPacManRace(int32_t);
	static void StartPacManRecord();
	static uint32_t QueryPowerPillsEatenInRace();
	static void ResetPowerPillsEatenInRace();
	static void ClearPMPickUps();
	static void CleanUpPacManStuff();
	static void StartPacManScramble(CVector, float, int16_t);
	static uint32_t QueryPowerPillsCarriedByPlayer();
	static void ResetPowerPillsCarriedByPlayer();
};
