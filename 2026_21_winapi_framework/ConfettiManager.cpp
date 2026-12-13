#include "pch.h"
#include "ConfettiManager.h"
#include "Core.h"

void ConfettiManager::Fire()
{
	if (GET_SINGLE(Core)->GetFakeHwnd() == nullptr)
		return;
	m_area = GET_SINGLE(Core)->GetFakeClientRect();
	Shoot({ (float)m_area.left, (float)m_area.bottom }, 1.f);
	Shoot({ (float)m_area.right, (float)m_area.bottom }, -1.f);
}

void ConfettiManager::ShowCongrats()
{
	if (GET_SINGLE(Core)->GetFakeHwnd() == nullptr)
		return;
	m_congratsArea = GET_SINGLE(Core)->GetFakeClientRect();
	m_congratsTime = CONGRATS_TIME;
}

void ConfettiManager::RenderCongrats(HDC hdc)
{
	Vec2 pos = { (m_congratsArea.left + m_congratsArea.right) * 0.5f, (m_congratsArea.top + m_congratsArea.bottom) * 0.5f };
	Vec2 size = { (float)(m_congratsArea.right - m_congratsArea.left), (float)(m_congratsArea.bottom - m_congratsArea.top) };
	GDISelector font(hdc, FontType::Congrats);
	Utils::DrawTextColorBox(hdc, pos, size, CONGRATS_TEXT, RGB(0, 0, 0));
}

void ConfettiManager::Shoot(Vec2 origin, float dirX)
{
	float height = (float)(m_area.bottom - m_area.top);
	int colorCount = (int)BrushType::ConfettiCyan - (int)BrushType::ConfettiRed + 1;
	for (int i = 0; i < PIECE_COUNT; ++i)
	{
		float rad = DegToRad(Utils::RandRange(50.f, 80.f));
		float speed = height * Utils::RandRange(2.6f, 3.6f);
		float width = height * Utils::RandRange(0.010f, 0.016f);

		Piece piece = {};
		piece.pos = origin;
		piece.velocity = { std::cos(rad) * speed * dirX, -std::sin(rad) * speed };
		piece.size = { width, width };
		piece.brush = (BrushType)((int)BrushType::ConfettiRed + std::rand() % colorCount);
		m_pieces.push_back(piece);
	}
}

void ConfettiManager::Update()
{
	if (m_congratsTime > 0.f)
		m_congratsTime -= fDT;
	if (m_pieces.empty())
		return;
	float height = (float)(m_area.bottom - m_area.top);
	for (Piece& piece : m_pieces)
	{
		piece.velocity.y += GRAVITY * height * fDT;
		piece.velocity -= piece.velocity * (DRAG * fDT);
		piece.pos += piece.velocity * fDT;
	}
	float bottom = (float)m_area.bottom;
	std::erase_if(m_pieces, [bottom](const Piece& piece)
		{
			return piece.velocity.y > 0.f && piece.pos.y - piece.size.y > bottom;
		});
}

void ConfettiManager::Render(HDC hdc)
{
	if (!m_pieces.empty())
	{
		::IntersectClipRect(hdc, m_area.left, m_area.top, m_area.right, m_area.bottom);
		GDISelector pen(hdc, PenType::Hollow);
		for (const Piece& piece : m_pieces)
		{
			GDISelector brush(hdc, piece.brush);
			Utils::DrawRect(hdc, piece.pos, piece.size);
		}
		::SelectClipRgn(hdc, nullptr);
	}
	if (m_congratsTime > 0.f)
		RenderCongrats(hdc);
}

void ConfettiManager::Release()
{
	m_pieces.clear();
	m_congratsTime = 0.f;
}
