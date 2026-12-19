#pragma once
#include "UI.h"

constexpr int   SKEW = 14;
constexpr float SHADOW_OFFSET = 6.f;
constexpr float TAG_HEIGHT = 30.f;
constexpr float TAG_PADDING = 18.f;
constexpr int   TAG_SKEW = 12;
constexpr float TAG_GAP = 9.f;
constexpr float TAG_OFFSET_X = 4.f;
constexpr float ACCENT_OFFSET_X = 8.f;
constexpr float ACCENT_OFFSET_Y = 5.f;

class HealthBar : public UI
{
public:
	void Render(HDC hdc) override;
public:
	void SetName(const wstring& name) { m_name = name; }
	void SetHp(int cur, int max) { m_cur = std::clamp(cur, 0, std::max(0, max)); m_max = max; }
	void SetInvincible(bool invincible) { m_invincible = invincible; }
	float GetRatio() { return m_max > 0 ? (float)m_cur / m_max : 0.f; }
private:
	void RenderBar(HDC hdc);
	void RenderTag(HDC hdc);
private:
	wstring m_name;
	int m_cur = 0;
	int m_max = 0;
	bool m_invincible = false;
};
