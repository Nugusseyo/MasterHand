#include "pch.h"
#include "Canvas.h"
#include "TraceGuide.h"
#include "Palette.h"

constexpr float PAINT_RANGE = 18.f;

void Canvas::Update()
{
	constexpr float STEP = 5.f;
	// 버튼 떼면 끊기
	if (!GET_KEY(Key::LBUTTON))
	{
		m_drawing = false;
		return;
	}
	Vec2 mousePos = Input::GetMousePos();
	
	if (!m_drawing)
		m_prevPos = mousePos;

	COLORREF color = m_palette->GetColor();
	int count = (int)(Vec2::Distance(m_prevPos, mousePos) / STEP);
	for (int k = 0; k < count; ++k)
	{
		float t = (float)k / count;
		m_guide->Paint(m_prevPos + (mousePos - m_prevPos) * t, PAINT_RANGE, color);
	}
	m_guide->Paint(mousePos, PAINT_RANGE, color);

	m_prevPos = mousePos;
	m_drawing = true;
}

void Canvas::Render(HDC hdc)
{
	constexpr int BRUSH_WIDTH = 2;
	COLORREF color = m_palette->GetColor();

	HPEN pen = ::CreatePen(PS_SOLID, BRUSH_WIDTH, color);
	HBRUSH brush = ::CreateSolidBrush(color);
	HPEN oldPen = (HPEN)::SelectObject(hdc, pen);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, brush);

	Utils::DrawEllipse(hdc, Input::GetMousePos(), { PAINT_RANGE * 2.f, PAINT_RANGE * 2.f });

	::SelectObject(hdc, oldPen);
	::SelectObject(hdc, oldBrush);
	::DeleteObject(pen);
	::DeleteObject(brush);
}