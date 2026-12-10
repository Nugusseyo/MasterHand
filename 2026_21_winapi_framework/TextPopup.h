#pragma once
#include "UI.h"

class TextPopup : public UI
{
public:
	void Update() override;
	void Render(HDC hdc) override;
public:
	void Setup(const wstring& text, float duration, COLORREF color = RGB(255, 255, 255));
private:
	wstring  m_text;
	COLORREF m_color = RGB(255, 255, 255);
	float    m_time = 0.f;
	float    m_duration = 0.f;
};
