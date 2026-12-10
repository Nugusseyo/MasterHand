#include "pch.h"
#include "HealthBar.h"

namespace
{
	constexpr int   SKEW = 14;
	constexpr float SHADOW_OFFSET = 6.f;
	constexpr float TAG_HEIGHT = 30.f;
	constexpr float TAG_PADDING = 18.f;
	constexpr int   TAG_SKEW = 12;
	constexpr float TAG_GAP = 9.f;
	constexpr float TAG_OFFSET_X = 4.f;
	constexpr float ACCENT_OFFSET_X = 8.f;
	constexpr float ACCENT_OFFSET_Y = 5.f;
}

void HealthBar::Render(HDC hdc)
{
	RenderBar(hdc);
	if (!m_name.empty())
		RenderTag(hdc);
}

void HealthBar::RenderBar(HDC hdc)
{
	Vec2 pos = GetPos();
	Vec2 size = GetSize();
	float fillW = size.x * GetRatio();
	{
		GDISelector pen(hdc, PenType::Hollow);
		{
			GDISelector brush(hdc, BrushType::HpShadow);
			Utils::DrawParallelogram(hdc, pos + Vec2{ SHADOW_OFFSET, SHADOW_OFFSET }, size, SKEW);
		}
		{
			GDISelector brush(hdc, BrushType::HpBack);
			Utils::DrawParallelogram(hdc, pos, size, SKEW);
		}
		if (fillW >= 1.f)
		{
			GDISelector brush(hdc, BrushType::HpFill);
			Vec2 fillPos = { pos.x - size.x * 0.5f + fillW * 0.5f, pos.y };
			Utils::DrawParallelogram(hdc, fillPos, { fillW, size.y }, SKEW);
		}
	}
	GDISelector brush(hdc, BrushType::Hollow);
	GDISelector pen(hdc, PenType::HpOutline);
	Utils::DrawParallelogram(hdc, pos, size, SKEW);
}

void HealthBar::RenderTag(HDC hdc)
{
	GDISelector font(hdc, FontType::BossName);
	SIZE textSize = {};
	::GetTextExtentPoint32W(hdc, m_name.c_str(), (int)m_name.length(), &textSize);

	Vec2 size = { textSize.cx + TAG_PADDING * 2.f, TAG_HEIGHT };
	float barLeft = GetPos().x - GetSize().x * 0.5f;
	float barTop = GetPos().y - GetSize().y * 0.5f;
	Vec2 pos = { barLeft + TAG_OFFSET_X + size.x * 0.5f, barTop - TAG_GAP - size.y * 0.5f };
	{
		GDISelector pen(hdc, PenType::Hollow);
		{
			GDISelector brush(hdc, BrushType::HpAccent);
			Utils::DrawParallelogram(hdc, pos + Vec2{ ACCENT_OFFSET_X, ACCENT_OFFSET_Y }, size, TAG_SKEW);
		}
		GDISelector brush(hdc, BrushType::HpTag);
		Utils::DrawParallelogram(hdc, pos, size, TAG_SKEW);
	}
	Utils::DrawTextColorBox(hdc, pos + Vec2{ TAG_SKEW * 0.5f, 0.f }, size, m_name, RGB(255, 255, 255));
}
