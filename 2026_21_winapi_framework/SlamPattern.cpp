#include "pch.h"
#include "SlamPattern.h"
#include "MasterHand.h"

void SlamPattern::OnStart()
{
	constexpr float DOWN_TIME = 0.3f;

	m_hand = (std::rand() % 2 == 0) ? m_left : m_right;
	m_hand->SetAnim(HandAnim::Fist);
	float floorY = WINDOW_HEIGHT - m_hand->GetSize().y / 2.f;
	m_hand->MoveTo({ m_hand->GetPos().x, floorY }, DOWN_TIME);
	m_step = Step::Down;
}

void SlamPattern::OnUpdate()
{
	constexpr float RETURN_TIME = 0.8f;

	// 아직 움직이는 중이면 다음 동작으로 안 넘어간다
	if (m_hand->IsMoving())
		return;

	switch (m_step)
	{
	case Step::Down:
		m_hand->MoveHome(RETURN_TIME);
		m_step = Step::Return;
		break;
	case Step::Return:
		m_hand->SetAnim(HandAnim::Idle);
		Finish();
		break;
	}
}