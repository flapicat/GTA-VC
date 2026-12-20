#include "common.h"

#include "ctype.h"

#include "General.h"
#include "RwHelper.h"
#include "ModelIndices.h"
#include "ModelInfo.h"
#include "AnimManager.h"
#include "RpAnimBlend.h"
#include "AnimBlendAssociation.h"
#include "AnimBlendAssocGroup.h"

CAnimBlendAssocGroup::CAnimBlendAssocGroup()
{
	animBlock = nullptr;
	assocList = nullptr;
	numAssociations = 0;
	firstAnimId = 0;
	groupId = -1;
}

CAnimBlendAssocGroup::~CAnimBlendAssocGroup()
{
	DestroyAssociations();
}

void CAnimBlendAssocGroup::DestroyAssociations()
{
	if (assocList)
	{
		delete[] assocList;
		assocList = nullptr;
		numAssociations = 0;
	}
}

CAnimBlendAssociation* CAnimBlendAssocGroup::GetAnimation(uint32_t id)
{
	return &assocList[id - firstAnimId];
}

CAnimBlendAssociation* CAnimBlendAssocGroup::GetAnimation(const char* name)
{
	int i;
	for (i = 0; i < numAssociations; i++)
		if (!CGeneral::faststricmp(assocList[i].hierarchy->name, name))
			return &assocList[i];
	debug("\n\nCan't find the fucking animation %s\n\n\n", name);
	return nullptr;
}

CAnimBlendAssociation* CAnimBlendAssocGroup::CopyAnimation(uint32_t id)
{
	CAnimBlendAssociation* anim = GetAnimation(id);
	if (anim == nullptr)
		return nullptr;
	CAnimManager::UncompressAnimation(anim->hierarchy);
	return new CAnimBlendAssociation(*anim);
}

CAnimBlendAssociation* CAnimBlendAssocGroup::CopyAnimation(const char* name)
{
	CAnimBlendAssociation* anim = GetAnimation(name);
	if (anim == nullptr)
		return nullptr;
	CAnimManager::UncompressAnimation(anim->hierarchy);
	return new CAnimBlendAssociation(*anim);
}

bool strcmpIgnoringDigits(const char* s1, const char* s2)
{
	char c1, c2;

	for (;;)
	{
		c1 = *s1;
		c2 = *s2;
		if (c1)
			s1++;
		if (c2)
			s2++;
		if (c1 == '\0' && c2 == '\0')
			return true;
		if (__ascii_isdigit(c1) && __ascii_isdigit(c2))
			continue;
		c1 = __ascii_toupper(c1);
		c2 = __ascii_toupper(c2);

		if (c1 && c2 && c1 != c2)
			return false;
	}
}

CBaseModelInfo* GetModelFromName(const char* name)
{
	int i;
	CBaseModelInfo* mi;
	char playername[32];

	if (strncasecmp(name, "CSplay", 6) == 0 && strncasecmp(CModelInfo::GetModelInfo(MI_PLAYER)->GetModelName(), "ig", 2) == 0)
	{
		strcpy(playername, CModelInfo::GetModelInfo(MI_PLAYER)->GetModelName());
		playername[0] = 'C';
		playername[1] = 'S';
		name = playername;
	}

	for (i = 0; i < MODELINFOSIZE; i++)
	{
		mi = CModelInfo::GetModelInfo(i);
		if (mi && mi->GetRwObject() && RwObjectGetType(mi->GetRwObject()) == rpCLUMP && strcmpIgnoringDigits(mi->GetModelName(), name))
			return mi;
	}
	return nullptr;
}

void CAnimBlendAssocGroup::CreateAssociations(const char* name)
{
	int i;
	CAnimBlock* animBlock;

	DestroyAssociations();

	animBlock = CAnimManager::GetAnimationBlock(name);
	assocList = new CAnimBlendAssociation[animBlock->numAnims];
	numAssociations = 0;

	for (i = 0; i < animBlock->numAnims; i++)
	{
		CAnimBlendHierarchy* anim = CAnimManager::GetAnimation(animBlock->firstIndex + i);
		CBaseModelInfo* model = GetModelFromName(anim->name);
		if (model)
		{
			debug("Associated anim %s with model %s\n", anim->name, model->GetModelName());
			RpClump* clump = (RpClump*)model->CreateInstance();
			RpAnimBlendClumpInit(clump);
			assocList[i].Init(clump, anim);
			if (IsClumpSkinned(clump))
				RpClumpForAllAtomics(clump, AtomicRemoveAnimFromSkinCB, nullptr);
			RpClumpDestroy(clump);
			assocList[i].animId = firstAnimId + i;
			assocList[i].groupId = groupId;
		}
		else
			debug("\n\nCANNOT FIND MODELINFO WITH NAME %s\n\n\n", anim->name);
	}
	numAssociations = animBlock->numAnims;
}

// Create associations from hierarchies for a given clump
void CAnimBlendAssocGroup::CreateAssociations(const char* blockName, RpClump* clump, const char** animNames, int numAssocs)
{
	int i;

	DestroyAssociations();

	animBlock = CAnimManager::GetAnimationBlock(blockName);
	assocList = new CAnimBlendAssociation[numAssocs];

	numAssociations = 0;
	for (i = 0; i < numAssocs; i++)
	{
		assocList[i].Init(clump, CAnimManager::GetAnimation(animNames[i], animBlock));
		assocList[i].animId = firstAnimId + i;
		assocList[i].groupId = groupId;
	}
	numAssociations = numAssocs;
}
