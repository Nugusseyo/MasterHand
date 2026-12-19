#include "pch.h"
#include "Palette.h"

constexpr float BUTTON_GAP = 50.f;
constexpr float BUTTON_SIZE = 30.f;

Vec2 Palette::GetButtonPos(size_t index) const
{
	return GetPos() + Vec2{ index * BUTTON_GAP, 0.f };
}

void Palette::Update()
{
	if (!GET_KEYDOWN(Key::LBUTTON))
		return;
	Vec2 mousePos = Input::GetMousePos();

	for (size_t i = 0; i < m_colors.size(); ++i)
	{
		if (Vec2::Distance(mousePos, GetButtonPos(i)) <= BUTTON_SIZE / 2.f)
		{
			m_select = i;
			return;
		}
	}
}

void Palette::Render(HDC hdc)
{
	constexpr float SELECT_SCALE = 1.3f; // 고른 색은 살~짝 크게

	for (size_t i = 0; i < m_colors.size(); ++i)
	{
		float size = (i == m_select) ? BUTTON_SIZE * SELECT_SCALE : BUTTON_SIZE;
		HBRUSH brush = ::CreateSolidBrush(m_colors[i]);
		HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, brush);
		Utils::DrawEllipse(hdc, GetButtonPos(i), { size, size });
		::SelectObject(hdc, oldBrush);
		::DeleteObject(brush);
	}
}