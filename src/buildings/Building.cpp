#include "common.h"

#include "Building.h"
#include "Streaming.h"
#include "Pools.h"

void* CBuilding::operator new(size_t sz) throw()
{
	return CPools::GetBuildingPool()->New();
}
void CBuilding::operator delete(void* p, size_t sz) throw()
{
	CPools::GetBuildingPool()->Delete((CBuilding*)p);
}

void CBuilding::ReplaceWithNewModel(int32_t id)
{
	DeleteRwObject();

	if (CModelInfo::GetModelInfo(m_modelIndex)->GetNumRefs() == 0)
		CStreaming::RemoveModel(m_modelIndex);
	m_modelIndex = id;

	if (bIsBIGBuilding)
		if (m_level == LEVEL_GENERIC || m_level == CGame::currLevel)
			CStreaming::RequestModel(id, STREAMFLAGS_DONT_REMOVE);
}

bool IsBuildingPointerValid(CBuilding* pBuilding)
{
	if (!pBuilding)
		return false;
	if (pBuilding->GetIsATreadable())
	{
		int index = CPools::GetTreadablePool()->GetJustIndex_NoFreeAssert((CTreadable*)pBuilding);
		return index >= 0 && index < CPools::GetTreadablePool()->GetSize();
	}
	else
	{
		int index = CPools::GetBuildingPool()->GetJustIndex_NoFreeAssert(pBuilding);
		return index >= 0 && index < CPools::GetBuildingPool()->GetSize();
	}
}
