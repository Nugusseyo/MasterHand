#pragma once
#include "UI.h"

class HealthBar : public UI
{
public:
	void Render(HDC hdc) override;
public:
	void SetName(const wstring& name) { m_name = name; }
	void SetHp(int cur, int max) { m_cur = std::clamp(cur, 0, std::max(0, max)); m_max = max; }
	float GetRatio() const { return m_max > 0 ? (float)m_cur / m_max : 0.f; }
private:
	void RenderBar(HDC hdc);
	void RenderTag(HDC hdc);
private:
	wstring m_name;
	int m_cur = 0;
	int m_max = 0;
};
