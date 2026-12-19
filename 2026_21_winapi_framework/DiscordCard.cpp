#include "pch.h"
#include "DiscordCard.h"
#include "ResourceManager.h"
#include "Texture.h"

void DiscordCard::Setup(Texture* face, bool correct, Vec2 pos)
{
	m_face = face;
	m_cover = GET_SINGLE(ResourceManager)->GetTexture(L"Discord_Cover");
	m_correct = correct;
	m_covered = false;
	m_moving = false;
	SetMark(Mark::None);
	SetSize({ (float)m_face->GetWidth(), (float)m_face->GetHeight() });
	SetPos(pos);
}

void DiscordCard::MoveTo(Vec2 target, float duration, int depth)
{
	m_from = GetPos();
	m_to = target;
	m_depth = depth;
	m_progress = 0.f;
	m_time = 0.f;
	m_duration = duration;
	m_moving = true;
	SetZOrder(depth); // 앞으로 지나가는 카드가 뒤로 지나가는 카드 위에 그려진다
}

// 같은 표시를 다시 붙이면 시간을 처음부터 세지 않는다 (마우스를 올리고 있는 동안 계속 불려서)
void DiscordCard::SetMark(Mark mark)
{
	if (m_mark == mark)
		return;
	m_mark = mark;
	m_markTime = 0.f;
}

void DiscordCard::Update()
{
	m_markTime += fDT;
	if (!m_moving)
		return;
	m_time += fDT;
	m_progress = std::min(m_time / m_duration, 1.f);

	// 천천히 출발해서 빨라졌다가 딱 멈추는 곡선 (smoothstep)
	float eased = m_progress * m_progress * (3.f - 2.f * m_progress);
	SetPos(m_from + (m_to - m_from) * eased);

	if (m_progress >= 1.f)
	{
		m_moving = false;
		SetZOrder(0);
	}
}

void DiscordCard::Render(HDC hdc)
{
	constexpr BYTE BACK_DARK_ALPHA = 90; // 뒤로 지나갈 때 가장 어두워지는 정도

	Vec2 pos = GetPos() + Vec2{ GetShakeX(), 0.f };
	Vec2 size = GetSize() * GetScale();
	Utils::DrawTexture(hdc, m_covered ? m_cover : m_face, pos, size);

	// 뒤로 지나가는 카드는 가운데쯤에서 어둡게 해서 뒤에 있는 것처럼 보이게
	if (m_moving && m_depth < 0)
		Utils::DrawAlpha(hdc, pos, size, RGB(0, 0, 0), (BYTE)(BACK_DARK_ALPHA * std::sin(m_progress * PI)));

	if (m_mark != Mark::None)
		DrawMark(hdc, pos, size);
}

bool DiscordCard::Contains(Vec2 point) const
{
	RECT rt = Utils::MakeRect(GetPos(), GetSize());
	return point.x >= rt.left && point.x < rt.right
		&& point.y >= rt.top && point.y < rt.bottom;
}

// 이동 깊이와 표시에 따라 크기를 바꾼다
float DiscordCard::GetScale() const
{
	constexpr float DEPTH_SCALE = 0.1f;   // 앞/뒤로 지나갈 때 커지고 작아지는 정도
	constexpr float HOVER_SCALE = 1.05f;  // 마우스를 올렸을 때
	constexpr float PULSE_SCALE = 0.05f;  // 정답 알려줄 때 두근거리는 정도
	constexpr float PULSE_SPEED = 4.f;    // 초당 두근거리는 횟수
	constexpr float POP_SCALE = 0.12f;    // 맞혔을 때 한 번 튀는 정도
	constexpr float POP_TIME = 0.25f;

	float scale = 1.f;
	if (m_moving)
		scale += m_depth * DEPTH_SCALE * std::sin(m_progress * PI);

	switch (m_mark)
	{
	case Mark::Hover:
		scale *= HOVER_SCALE;
		break;
	case Mark::Answer:
		scale *= 1.f + PULSE_SCALE * std::abs(std::sin(m_markTime * PULSE_SPEED * PI));
		break;
	case Mark::Correct:
		scale *= 1.f + POP_SCALE * std::sin(std::min(m_markTime / POP_TIME, 1.f) * PI);
		break;
	default:
		break;
	}
	return scale;
}

// 틀린 카드는 잠깐 좌우로 부르르 떨린다
float DiscordCard::GetShakeX() const
{
	constexpr float SHAKE_TIME = 0.4f;
	constexpr float SHAKE_RANGE = 10.f;
	constexpr float SHAKE_SPEED = 50.f;

	if (m_mark != Mark::Wrong || m_markTime >= SHAKE_TIME)
		return 0.f;
	float remain = 1.f - m_markTime / SHAKE_TIME; // 점점 약해진다
	return std::sin(m_markTime * SHAKE_SPEED) * SHAKE_RANGE * remain;
}

// 표시 색으로 카드를 살짝 물들이고 테두리를 두른다 (DrawAlpha는 GDI 객체를 새로 만들지 않는다)
void DiscordCard::DrawMark(HDC hdc, Vec2 pos, Vec2 size) const
{
	constexpr float BORDER = 5.f;
	constexpr BYTE TINT_ALPHA = 45;
	constexpr BYTE BORDER_ALPHA = 255;

	COLORREF color = RGB(88, 101, 242); // Hover: 디스코드 파란색
	if (m_mark == Mark::Answer || m_mark == Mark::Correct)
		color = RGB(87, 242, 135); // 초록
	else if (m_mark == Mark::Wrong)
		color = RGB(237, 66, 69); // 빨강

	if (m_mark != Mark::Hover)
		Utils::DrawAlpha(hdc, pos, size, color, TINT_ALPHA);

	Vec2 half = size / 2.f;
	Vec2 outer = size + Vec2{ BORDER * 2.f, BORDER * 2.f };
	Utils::DrawAlpha(hdc, pos - Vec2{ 0.f, half.y + BORDER / 2.f }, { outer.x, BORDER }, color, BORDER_ALPHA); // 위
	Utils::DrawAlpha(hdc, pos + Vec2{ 0.f, half.y + BORDER / 2.f }, { outer.x, BORDER }, color, BORDER_ALPHA); // 아래
	Utils::DrawAlpha(hdc, pos - Vec2{ half.x + BORDER / 2.f, 0.f }, { BORDER, outer.y }, color, BORDER_ALPHA); // 왼쪽
	Utils::DrawAlpha(hdc, pos + Vec2{ half.x + BORDER / 2.f, 0.f }, { BORDER, outer.y }, color, BORDER_ALPHA); // 오른쪽
}
