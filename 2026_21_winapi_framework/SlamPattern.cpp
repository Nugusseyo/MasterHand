#include "pch.h"
#include "SlamPattern.h"
#include "MasterHand.h"
#include "COMManager.h"
#include "SoundManager.h"
#include "Core.h"

constexpr int SLAM_COUNT = 3;

void SlamPattern::OnStart()
{
	m_hand->SetAnim(HandAnim::Fist);
	m_slamCount = 0;
	StartFollow();
}

void SlamPattern::OnUpdate()
{
	m_hand->SetDangerous(m_step == Step::Down);
	m_hand->SetHittable(m_step == Step::Stuck);

	if (m_hand->IsMoving())
		return;

	switch (m_step)
	{
	case Step::Follow:
		Follow();
		break;
	case Step::Raise:
		Down();
		break;
	case Step::Down:
		Land();
		break;
	case Step::Stuck:
		Stuck();
		break;
	case Step::Return:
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

void SlamPattern::Follow()
{
	constexpr float HOVER_HEIGHT = 350.f; // 플레이어 머리에서 어느 정도 위에 있을지
	constexpr float FOLLOW_SPEED = 6.f;

	Vec2 target = m_player->GetPos() - Vec2{ 0.f, HOVER_HEIGHT };
	Vec2 pos = m_hand->GetPos();
	float t = std::min(FOLLOW_SPEED * fDT, 1.f);
	m_hand->SetPos(pos + (target - pos) * t);

	m_followTimer -= fDT;
	if (m_followTimer <= 0.f)
		Raise();
}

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
	constexpr float STUCK_DEPTH = 40.f; // 마지막 한 방에서 아래로 더 가는 정도

	float floorY = GET_SINGLE(COMManager)->GetFloorY() - m_hand->GetSize().y / 2.f;
	bool isLast = m_slamCount == SLAM_COUNT - 1;
	if (isLast)
		floorY += STUCK_DEPTH;
	m_hand->MoveTo({ m_hand->GetPos().x, floorY }, DOWN_TIME);
	m_step = Step::Down;
}

// 땅에 닿을 때마다 쿵! 마지막 한 방은 더 세게 흔들리고 그대로 박힌다
void SlamPattern::Land()
{
	constexpr float WEAK_SHAKE_TIME = 0.2f;
	constexpr float WEAK_SHAKE_POWER = 8.f;
	constexpr float STRONG_SHAKE_TIME = 0.4f;
	constexpr float STRONG_SHAKE_POWER = 20.f;

	++m_slamCount;
	bool last = m_slamCount >= SLAM_COUNT;
	GET_SINGLE(SoundManager)->Play(last ? "Fist_Strong" : "Fist_Weak");
	GET_SINGLE(Core)->ShakeScreen(last ? STRONG_SHAKE_TIME : WEAK_SHAKE_TIME, last ? STRONG_SHAKE_POWER : WEAK_SHAKE_POWER);
	if (last)
		StartStuck();
	else
		StartFollow();
}

void SlamPattern::StartStuck()
{
	constexpr float STUCK_TIME = 3.2f;
	m_stuckTimer = STUCK_TIME;
	m_stuckPos = m_hand->GetPos();
	m_step = Step::Stuck;
}


void SlamPattern::Stuck()
{
	constexpr float SHAKE_WIDTH = 6.f;  // 흔들리는 폭
	constexpr float SHAKE_SPEED = 30.f; // 흔들리는 빠르기

	m_stuckTimer -= fDT;
	float offsetX = std::sin(m_stuckTimer * SHAKE_SPEED) * SHAKE_WIDTH;
	m_hand->SetPos(m_stuckPos + Vec2{ offsetX, 0.f });

	if (m_stuckTimer <= 0.f)
	{
		m_hand->SetPos(m_stuckPos);
		Return();
	}
}

void SlamPattern::Return()
{
	constexpr float RETURN_TIME = 0.8f;
	m_hand->MoveHome(RETURN_TIME);
	m_step = Step::Return;
}