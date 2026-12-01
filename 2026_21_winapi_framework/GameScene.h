#pragma once
#include "Scene.h"
class GameScene : public Scene
{
public:
	// Scene을(를) 통해 상속됨
	void Init() override;
protected:
	void OnUpdate() override;
	void OnRender(HDC hdc) override;
private:
	float m_fade = 1.f;
};

