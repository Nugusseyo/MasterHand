#include "pch.h"
#include "TraceGuide.h"
void TraceGuide::SetPath(const vector<Vec2>& path, Vec2 origin)
{
	constexpr float DOT_GAP = 12.f;
	m_dots.clear();
	// 꺾이는 점 사이(선분)마다 DOT_GAP 간격으로 점 찍기
	for (size_t i = 0; i + 1 < path.size(); ++i)
	{
		Vec2 from = origin + path[i];
		Vec2 to = origin + path[i + 1];
		float length = Vec2::Distance(from, to);
		Vec2 dir = (to - from).Normalized();
		for (float d = 0.f; d < length; d += DOT_GAP)
			m_dots.push_back(from + dir * d);
	}
	// 마지막 끝점
	if (!path.empty())
		m_dots.push_back(origin + path.back());
}

void TraceGuide::Render(HDC hdc)
{
	GDISelector pen(hdc, PenType::Guide);
	// 점 두 개씩 이어서 선, 그다음 두 개 사이는 비우기 -> 점선
	for (size_t i = 0; i + 1 < m_dots.size(); i += 2)
		Utils::DrawLine(hdc, m_dots[i], m_dots[i + 1]);
}