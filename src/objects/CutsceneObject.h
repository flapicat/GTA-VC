#pragma once

#include "Object.h"

class CCutsceneShadow;

class CCutsceneObject : public CObject
{
public:
	CCutsceneShadow* m_pShadow;
	void* m_pAttachTo;
	CObject* m_pAttachmentObject;

	CCutsceneObject();
	~CCutsceneObject();

	void SetModelIndex(uint32_t id);
	void CreateShadow();
	void ProcessControl();
	void PreRender();
	void Render();
	bool SetupLighting();
	void RemoveLighting(bool reset);
};
