#include "pch.h"
#include "SweepPattern.h"
#include "MasterHand.h"
#include "COMManager.h"
#include "CircleCollider.h"

void SweepPattern::OnStart()
{
	m_dir = m_hand->IsRight() ? -1.f : 1.f;
	Ready();
}

void SweepPattern::OnUpdate()
{
	m_hand->SetDangerous(m_step == Step::Sweep);

	if (m_hand->IsMoving())
		return;

	switch (m_step)
	{
	case Step::Ready:
		StartWait();
		break;
	case Step::Wait:
		Wait();
		break;
	case Step::Sweep:
		Return();
		break;
	case Step::Return:
		Finish();
		break;
	}
}

void SweepPattern::Ready()
{
	constexpr float READY_TIME = 0.35f;
	constexpr float PEEK_RATIO = 0.3f;

	float width = m_hand->GetSize().x;
	float edgeX = (m_dir > 0.f) ? 0.f : (float)WINDOW_WIDTH;
	float startX = edgeX + m_dir * (width * PEEK_RATIO - width / 2.f);
	m_hand->MoveTo({ startX, GetSweepY() }, READY_TIME);
	m_step = Step::Ready;
}

void SweepPattern::StartWait()
{
	constexpr float WAIT_TIME = 0.5f;
	m_hand->SetAnim(HandAnim::Swipe);
	m_waitTimer = WAIT_TIME;
	m_step = Step::Wait;
}

void SweepPattern::Wait()
{
	m_waitTimer -= fDT;
	if (m_waitTimer <= 0.f)
		Sweep();
}

void SweepPattern::Sweep()
{
	constexpr float SWEEP_TIME = 2.f;
	constexpr float HIT_LOWER = 40.f;

	float half = m_hand->GetSize().x / 2.f;
	float endX = (m_dir > 0.f) ? WINDOW_WIDTH + half : -half;
	m_hand->MoveTo({ endX, GetSweepY() }, SWEEP_TIME);
	SetHitLower(HIT_LOWER);
	m_step = Step::Sweep;
}

void SweepPattern::Return()
{
	constexpr float RETURN_TIME = 0.8f;
	m_hand->SetAnim(HandAnim::Idle);
	m_hand->MoveHome(RETURN_TIME);
	SetHitLower(0.f);
	m_step = Step::Return;
}

void SweepPattern::SetHitLower(float lower)
{
	CircleCollider* collider = m_hand->GetComponent<CircleCollider>();
	if (collider)
		collider->SetOffset({ 0.f, lower });
}

float SweepPattern::GetSweepY() const
{
	constexpr float SHOW_HEIGHT = 140.f;

	return GET_SINGLE(COMManager)->GetFloorY() - SHOW_HEIGHT + m_hand->GetSize().y / 2.f;
}