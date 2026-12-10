#include "pch.h"
#include "TextPopup.h"

void TextPopup::Setup(const wstring& text, float duration, COLORREF color)
{
	m_text = text;
	m_duration = duration;
	m_color = color;
	m_time = 0.f;
}

void TextPopup::Update()
{
	if (m_duration <= 0.f)
		return;
	m_time += Time::GetUnscaledDT();
	if (m_time >= m_duration)
		Destroy();
}

void TextPopup::Render(HDC hdc)
{
	Utils::DrawTextColorBox(hdc, GetPos(), GetSize(), m_text, m_color);
}
