#pragma once
#include "Scene.h"
#include "MasterHandAsset.h"
class MasterHand;
class MasterHandTestScene : public Scene
{
public:
	void Init() override;
protected:
	void OnUpdate() override;
	void OnRender(HDC hdc) override;
	void OnRelease() override;
private:
	int  m_iconIndex = -1;
	bool m_highlight = false;
	MasterHand* m_leftHand = nullptr;
	MasterHandAsset m_rightAsset;
	MasterHandAsset m_leftAsset;
};
