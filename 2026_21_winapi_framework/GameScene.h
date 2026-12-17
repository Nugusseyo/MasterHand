#pragma once
#include "Scene.h"
class Player;
class GameScene : public Scene
{
public:
	// Scene을(를) 통해 상속됨
	void Init() override;
protected:
	void OnUpdate() override;
	void OnRender(HDC hdc) override;
	void OnRelease() override;
private:
	void RenderCrack(HDC hdc);
private:
	float m_fade = 1.f;
	Player* m_player = nullptr;
};

