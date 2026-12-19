#pragma once
#include "Scene.h"
class EndingScene : public Scene
{
public:
	void Init() override;
protected:
	void OnUpdate() override;
	void OnRender(HDC hdc) override;
private:
	static constexpr COLORREF TEXT_COLOR = RGB(0, 0, 0);
private:
	Vec2 m_areaLT = {};
	Vec2 m_areaSize = {};
};
