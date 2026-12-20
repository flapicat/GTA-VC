#pragma once

#include "AnimBlendHierarchy.h"
#include "AnimationId.h"

enum AssocGroupId
{
	ASSOCGRP_STD,
	ASSOCGRP_VAN,
	ASSOCGRP_COACH,
	ASSOCGRP_BIKE_STANDARD,
	ASSOCGRP_BIKE_VESPA,
	ASSOCGRP_BIKE_HARLEY,
	ASSOCGRP_BIKE_DIRT,
	ASSOCGRP_UNARMED,
	ASSOCGRP_SCREWDRIVER,
	ASSOCGRP_KNIFE,
	ASSOCGRP_BASEBALLBAT,
	ASSOCGRP_GOLFCLUB,
	ASSOCGRP_CHAINSAW,
	ASSOCGRP_PYTHON,
	ASSOCGRP_COLT,
	ASSOCGRP_SHOTGUN,
	ASSOCGRP_BUDDY,
	ASSOCGRP_TEC,
	ASSOCGRP_UZI,
	ASSOCGRP_RIFLE,
	ASSOCGRP_M60,
	ASSOCGRP_SNIPER,
	ASSOCGRP_THROW,
	ASSOCGRP_FLAMETHROWER,
	ASSOCGRP_MEDIC,
	ASSOCGRP_SUNBATHE,
	ASSOCGRP_PLAYER_IDLE,
	ASSOCGRP_RIOT,
	ASSOCGRP_STRIP,
	ASSOCGRP_LANCE,
	ASSOCGRP_PLAYER,
	ASSOCGRP_PLAYERROCKET,
	ASSOCGRP_PLAYER1ARMED,
	ASSOCGRP_PLAYER2ARMED,
	ASSOCGRP_PLAYERBBBAT,
	ASSOCGRP_PLAYERCHAINSAW,
	ASSOCGRP_SHUFFLE,
	ASSOCGRP_OLD,
	ASSOCGRP_GANG1,
	ASSOCGRP_GANG2,
	ASSOCGRP_FAT,
	ASSOCGRP_OLDFAT,
	ASSOCGRP_JOGGER,
	ASSOCGRP_WOMAN,
	ASSOCGRP_WOMANSHOP,
	ASSOCGRP_BUSYWOMAN,
	ASSOCGRP_SEXYWOMAN,
	ASSOCGRP_FATWOMAN,
	ASSOCGRP_OLDWOMAN,
	ASSOCGRP_JOGWOMAN,
	ASSOCGRP_PANICCHUNKY,
	ASSOCGRP_SKATE,
	ASSOCGRP_PLAYERBACK,
	ASSOCGRP_PLAYERLEFT,
	ASSOCGRP_PLAYERRIGHT,
	ASSOCGRP_ROCKETBACK,
	ASSOCGRP_ROCKETLEFT,
	ASSOCGRP_ROCKETRIGHT,
	ASSOCGRP_CHAINSAWBACK,
	ASSOCGRP_CHAINSAWLEFT,
	ASSOCGRP_CHAINSAWRIGHT,

	NUM_ANIM_ASSOC_GROUPS
};

class CAnimBlendAssociation;
class CAnimBlendAssocGroup;

#define MAX_ANIMBLOCK_NAME 20

// A block of hierarchies
struct CAnimBlock
{
	char name[MAX_ANIMBLOCK_NAME];
	bool isLoaded;
	int16_t refCount;
	int32_t firstIndex; // first animtion in ms_aAnimations
	int32_t numAnims;
};

struct AnimAssocDesc
{
	int32_t animId;
	int32_t flags;
};

struct AnimAssocDefinition
{
	char const* name;
	char const* blockName;
	int32_t modelIndex;
	int32_t numAnims;
	char const** animNames;
	AnimAssocDesc* animDescs;
};

class CAnimManager
{
	static const AnimAssocDefinition ms_aAnimAssocDefinitions[NUM_ANIM_ASSOC_GROUPS];
	static CAnimBlock ms_aAnimBlocks[NUMANIMBLOCKS];
	static CAnimBlendHierarchy ms_aAnimations[NUMANIMATIONS];
	static int32_t ms_numAnimBlocks;
	static int32_t ms_numAnimations;
	static CAnimBlendAssocGroup* ms_aAnimAssocGroups;
	static CLinkList<CAnimBlendHierarchy*> ms_animCache;

public:
	static void Initialise();
	static void Shutdown();
	static void UncompressAnimation(CAnimBlendHierarchy* anim);
	static void RemoveFromUncompressedCache(CAnimBlendHierarchy* hier);
	static CAnimBlock* GetAnimationBlock(int32_t block) { return &ms_aAnimBlocks[block]; }
	static CAnimBlock* GetAnimationBlock(const char* name);
	static int32_t GetAnimationBlockIndex(const char* name);
	static int32_t RegisterAnimBlock(const char* name);
	static int32_t GetNumRefsToAnimBlock(int32_t block);
	static void AddAnimBlockRef(int32_t block);
	static void RemoveAnimBlockRefWithoutDelete(int32_t block);
	static void RemoveAnimBlockRef(int32_t block);
	static void RemoveAnimBlock(int32_t block);
	static CAnimBlendHierarchy* GetAnimation(const char* name, CAnimBlock* animBlock);
	static CAnimBlendHierarchy* GetAnimation(int32_t n) { return &ms_aAnimations[n]; }
	static const char* GetAnimGroupName(AssocGroupId groupId);
	static CAnimBlendAssociation* CreateAnimAssociation(AssocGroupId groupId, AnimationId animId);
	static CAnimBlendAssociation* GetAnimAssociation(AssocGroupId groupId, AnimationId animId);
	static CAnimBlendAssociation* GetAnimAssociation(AssocGroupId groupId, const char* name);
	static CAnimBlendAssociation* AddAnimation(RpClump* clump, AssocGroupId groupId, AnimationId animId);
	static CAnimBlendAssociation* AddAnimationAndSync(RpClump* clump, CAnimBlendAssociation* syncanim, AssocGroupId groupId, AnimationId animId);
	static CAnimBlendAssociation* BlendAnimation(RpClump* clump, AssocGroupId groupId, AnimationId animId, float delta);
	static void LoadAnimFiles();
	static void LoadAnimFile(const char* filename);
	static void LoadAnimFile(RwStream* stream, bool compress, char (*uncompressedAnims)[32] = nullptr);
	static void CreateAnimAssocGroups();
	static void RemoveLastAnimFile();
	static CAnimBlendAssocGroup* GetAnimAssocGroups() { return ms_aAnimAssocGroups; }
};
