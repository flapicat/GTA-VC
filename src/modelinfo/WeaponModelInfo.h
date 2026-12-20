#pragma once

#include "SimpleModelInfo.h"
#include "WeaponType.h"

class CWeaponModelInfo : public CSimpleModelInfo
{
	union
	{
		int32_t m_animFileIndex;
		char* m_animFileName;
	};

public:
	CWeaponModelInfo() : CSimpleModelInfo(MITYPE_WEAPON) { m_animFileIndex = -1; }

	virtual void SetAnimFile(const char* file);
	virtual void ConvertAnimFileIndex();
	virtual int GetAnimFileIndex() { return m_animFileIndex; }
	virtual void SetAtomic(int n, RpAtomic* atomic);

	void Init();
	void SetWeaponInfo(int32_t weaponId);
	eWeaponType GetWeaponInfo();
};
