#include "common.h"

#include "ModelInfo.h"
#include "AnimManager.h"
#include "VisibilityPlugins.h"

void CWeaponModelInfo::SetAnimFile(const char* file)
{
	if (strcasecmp(file, "null") == 0)
		return;

	m_animFileName = new char[strlen(file) + 1];
	strcpy(m_animFileName, file);
}

void CWeaponModelInfo::ConvertAnimFileIndex()
{
	if (m_animFileIndex != -1)
	{
		// we have a string pointer in that union
		int32_t index = CAnimManager::GetAnimationBlockIndex(m_animFileName);
		delete[] m_animFileName;
		m_animFileIndex = index;
	}
}

void CWeaponModelInfo::Init()
{
	CSimpleModelInfo::Init();
	SetWeaponInfo(0);
}

void CWeaponModelInfo::SetWeaponInfo(int32_t weaponId)
{
	m_atomics[2] = (RpAtomic*)weaponId;
}

eWeaponType CWeaponModelInfo::GetWeaponInfo()
{
	return (eWeaponType)(uintptr_t)m_atomics[2];
}

void CWeaponModelInfo::SetAtomic(int n, RpAtomic* atomic)
{
	CSimpleModelInfo::SetAtomic(n, atomic);
	CVisibilityPlugins::SetAtomicRenderCallback(atomic, CVisibilityPlugins::RenderWeaponCB);
}
