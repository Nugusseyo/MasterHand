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
	// 쓸고 지나가는 동안만 아프다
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

// 자기 쪽 화면 끝으로 가서 손을 살짝만 보여준다 (어느 쪽에서 오는지 알려주기)

void SweepPattern::Ready()
{
	constexpr float READY_TIME = 0.35f;
	constexpr float PEEK_RATIO = 0.3f; // 화면 안으로 보이는 손 너비의 비율

	float width = m_hand->GetSize().x;
	float edgeX = (m_dir > 0.f) ? 0.f : (float)WINDOW_WIDTH;
	float startX = edgeX + m_dir * (width * PEEK_RATIO - width / 2.f);
	m_hand->MoveTo({ startX, GetSweepY() }, READY_TIME);
	m_step = Step::Ready;
}

void SweepPattern::StartWait()
{
	constexpr float WAIT_TIME = 0.5f;
	m_hand->SetAnim(HandAnim::Swipe); // 자리에 도착하고 나서 쓸 자세를 잡는다
	m_waitTimer = WAIT_TIME;
	m_step = Step::Wait;
}

void SweepPattern::Wait()
{
	m_waitTimer -= fDT;
	if (m_waitTimer <= 0.f)
		Sweep();
}

// 반대쪽 화면 밖까지 쓸고 지나간다
void SweepPattern::Sweep()
{
	constexpr float SWEEP_TIME = 4.f;
	constexpr float HIT_LOWER = 40.f; // 맞는 범위를 내리는 만큼 (손 윗부분은 스쳐도 안 맞게)

	float half = m_hand->GetSize().x / 2.f;
	float endX = (m_dir > 0.f) ? WINDOW_WIDTH + half : -half;
	m_hand->MoveTo({ endX, GetSweepY() }, SWEEP_TIME);
	SetHitLower(HIT_LOWER);
	m_step = Step::Sweep;
}

void SweepPattern::Return()
{
	constexpr float RETURN_TIME = 0.8f;
	m_hand->SetAnim(HandAnim::Idle); // 다 쓸었으니 원래 모습으로 돌아간다
	m_hand->MoveHome(RETURN_TIME);
	SetHitLower(0.f); // 다른 패턴에서는 원래 범위로
	m_step = Step::Return;
}

// 손 콜라이더를 아래로 내린다 (손 그림은 그대로)
void SweepPattern::SetHitLower(float lower)
{
	CircleCollider* collider = m_hand->GetComponent<CircleCollider>();
	if (collider)
		collider->SetOffset({ 0.f, lower });
}

// 손이 바닥 위로 조금만 나오는 높이 (점프로 넘을 수 있게 나머지는 바닥 아래에 묻는다)
float SweepPattern::GetSweepY() const
{
	constexpr float SHOW_HEIGHT = 140.f; // 바닥 위로 나오는 높이

	float floorY = WINDOW_HEIGHT - GET_SINGLE(COMManager)->GetABMHeight();
	return floorY - SHOW_HEIGHT + m_hand->GetSize().y / 2.f;
}