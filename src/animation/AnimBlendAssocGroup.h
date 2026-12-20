#pragma once

class CAnimBlendAssociation;
struct CAnimBlock;

class CAnimBlendAssocGroup
{
public:
	CAnimBlock* animBlock;
	CAnimBlendAssociation* assocList;
	int32_t numAssociations;
	int32_t firstAnimId;
	int32_t groupId; // id of self in ms_aAnimAssocGroups

	CAnimBlendAssocGroup();
	~CAnimBlendAssocGroup();
	void DestroyAssociations();
	CAnimBlendAssociation* GetAnimation(uint32_t id);
	CAnimBlendAssociation* GetAnimation(const char* name);
	CAnimBlendAssociation* CopyAnimation(uint32_t id);
	CAnimBlendAssociation* CopyAnimation(const char* name);
	void CreateAssociations(const char* name);
	void CreateAssociations(const char* blockName, RpClump* clump, const char** animNames, int numAssocs);
};
