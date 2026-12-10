#include "pch.h"
#include "TraceGuide.h"

void TraceGuide::SetPath(const vector<Vec2>& path, Vec2 origin)
{
	m_dots.clear();
	for (size_t i = 0; i + 1 < path.size(); ++i)
		AddLine(origin + path[i], origin + path[i + 1]);
	// 마지막 끝점
	if (!path.empty())
		m_dots.push_back(origin + path.back());
	// 처음엔 전부 안 칠해진 상태
	m_painted.assign(m_dots.size(), false);
	m_dotColors.assign(m_dots.size(), RGB(0, 0, 0));
}

void TraceGuide::AddLine(Vec2 from, Vec2 to)
{
	constexpr float DOT_GAP = 12.f;
	int count = (int)(Vec2::Distance(from, to) / DOT_GAP);
	for (int k = 0; k < count; ++k)
	{
		float t = (float)k / count;
		m_dots.push_back(from + (to - from) * t);
	}
}

void TraceGuide::Paint(Vec2 pos, float range, COLORREF color)
{
	for (size_t i = 0; i < m_dots.size(); ++i)
	{
		if (Vec2::Distance(pos, m_dots[i]) <= range)
		{
			m_painted[i] = true;
			m_dotColors[i] = color;
		}
	}
}


// 칠한 점 수 / 전체 점 수
float TraceGuide::GetProgress() const
{
	if (m_dots.empty())
		return 0.f;
	int count = 0;
	for (bool painted : m_painted)
	{
		if (painted)
			++count;
	}
	return (float)count / m_dots.size();
}

void TraceGuide::Render(HDC hdc)
{
	RenderGuide(hdc);
	RenderPainted(hdc);
}

void TraceGuide::RenderGuide(HDC hdc)
{
	GDISelector pen(hdc, PenType::Guide);
	for (size_t i = 0; i + 1 < m_dots.size(); i += 2)
		Utils::DrawLine(hdc, m_dots[i], m_dots[i + 1]);
}

void TraceGuide::RenderPainted(HDC hdc)
{
	constexpr int PAINT_WIDTH = 8;
	// 이웃한 두 점이 둘 다 칠해졌으면 앞 점 색으로 잇기
	for (size_t i = 0; i + 1 < m_dots.size(); ++i)
	{
		if (!m_painted[i] || !m_painted[i + 1])
			continue;
		HPEN pen = ::CreatePen(PS_SOLID, PAINT_WIDTH, m_dotColors[i]);
		HPEN oldPen = (HPEN)::SelectObject(hdc, pen);
		Utils::DrawLine(hdc, m_dots[i], m_dots[i + 1]);
		::SelectObject(hdc, oldPen);
		::DeleteObject(pen);
	}
}