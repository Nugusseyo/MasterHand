#pragma once
#include "Scene.h"
class Texture;
class DeadScene : public Scene
{
public:
	void Init() override;
protected:
	void OnUpdate() override;
	void OnRender(HDC hdc) override;
private:
	static constexpr float GUIDE_DELAY = 2.f;
	static constexpr float GUIDE_Y_RATIO = 0.86f;
	static constexpr float LINE_GAP_RATIO = 0.05f;
	static constexpr COLORREF GUIDE_COLOR = RGB(255, 255, 255);
private:
	Texture* m_bsodTex = nullptr;
	float m_time = 0.f;
};
