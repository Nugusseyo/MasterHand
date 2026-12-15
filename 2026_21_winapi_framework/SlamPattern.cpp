#include "pch.h"
#include "SlamPattern.h"
#include "MasterHand.h"

void SlamPattern::OnStart()
{
	m_hand = (std::rand() % 2 == 0) ? m_left : m_right;
	m_hand->SetAnim(HandAnim::Fist);
	m_slamCount = 0;
	StartFollow();
}

void SlamPattern::OnUpdate()
{
	constexpr int SLAM_COUNT = 3;

	// 아직 움직이는 중이면 다음 동작으로 안 넘어간다
	if (m_hand->IsMoving())
		return;

	switch (m_step)
	{
	case Step::Follow:
		Follow();
		break;
	case Step::Raise: // 다 들어올렸다
		Down();
		break;
	case Step::Down: // 바닥에 닿았다
		++m_slamCount;
		if (m_slamCount < SLAM_COUNT)
			StartFollow();
		else
			Return();
		break;
	case Step::Return: // 제자리에 돌아왔다
		m_hand->SetAnim(HandAnim::Idle);
		Finish();
		break;
	}
}

void SlamPattern::StartFollow()
{
	constexpr float FOLLOW_TIME = 1.5f;
	m_followTimer = FOLLOW_TIME;
	m_step = Step::Follow;
}

// 플레이어 머리 위로 부드럽게 따라간다
void SlamPattern::Follow()
{
	constexpr float HOVER_HEIGHT = 350.f; // 플레이어보다 얼마나 위에 있을지
	constexpr float FOLLOW_SPEED = 6.f;

	Vec2 target = m_player->GetPos() - Vec2{ 0.f, HOVER_HEIGHT };
	Vec2 pos = m_hand->GetPos();
	float t = std::min(FOLLOW_SPEED * fDT, 1.f);
	m_hand->SetPos(pos + (target - pos) * t);

	m_followTimer -= fDT;
	if (m_followTimer <= 0.f)
		Raise();
}

// 때리기 전에 살짝 들어올려서 알려준다
void SlamPattern::Raise()
{
	constexpr float RAISE_HEIGHT = 80.f;
	constexpr float RAISE_TIME = 0.3f;
	m_hand->MoveTo(m_hand->GetPos() - Vec2{ 0.f, RAISE_HEIGHT }, RAISE_TIME);
	m_step = Step::Raise;
}

void SlamPattern::Down()
{
	constexpr float DOWN_TIME = 0.15f;
	float floorY = WINDOW_HEIGHT - m_hand->GetSize().y / 2.f;
	m_hand->MoveTo({ m_hand->GetPos().x, floorY }, DOWN_TIME);
	m_step = Step::Down;
}

void SlamPattern::Return()
{
	constexpr float RETURN_TIME = 0.8f;
	m_hand->MoveHome(RETURN_TIME);
	m_step = Step::Return;
}