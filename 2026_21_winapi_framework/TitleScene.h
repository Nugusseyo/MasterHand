#pragma once
#include "Scene.h"
class Texture;
class TitleScene : public Scene
{
public:
	// Scene을(를) 통해 상속됨
	void Init() override;
protected:
	void OnUpdate() override;
	void OnRender(HDC hdc) override;
private:
	void DrawLogo(HDC hdc);
	Vec2 ToArea(float x, float y) const;
private:
	static constexpr float POSTER_X = 0.75f;
	static constexpr float POSTER_Y = 0.5f;
	static constexpr float POSTER_W = 0.45f;
	static constexpr float POSTER_H = 0.9f;
	static constexpr float LOGO_X = 0.25f;
	static constexpr float LOGO_Y = 0.15f;
	static constexpr float LOGO_W = 0.45f;
	static constexpr float LOGO_H = 0.2f;
	static constexpr float START_X = 0.25f;
	static constexpr float START_Y = 0.5f;
	static constexpr float START_W = 0.4f;
	static constexpr float START_H = 0.15f;
	static constexpr float EXIT_X = 0.2f;
	static constexpr float EXIT_Y = 0.8f;
	static constexpr float EXIT_W = 0.3f;
	static constexpr float EXIT_H = 0.15f;
	static constexpr float COLOR_INTERVAL = 0.1f;
	static constexpr float PULSE_TIME = 0.4f;
	static constexpr int RAINBOW_COUNT = 7;
	static constexpr COLORREF RAINBOW[RAINBOW_COUNT] =
	{
		RGB(255, 0, 0), RGB(255, 127, 0), RGB(255, 200, 0), RGB(0, 190, 0),
		RGB(0, 90, 255), RGB(75, 0, 130), RGB(148, 0, 211)
	};
	static constexpr COLORREF MENU_COLOR = RGB(0, 0, 0);
private:
	Vec2 m_areaLT = {};
	Vec2 m_areaSize = {};
	Texture* m_posterTex = nullptr;
	Vec2 m_posterPos = {};
	Vec2 m_posterSize = {};
	float m_time = 0.f;
};

