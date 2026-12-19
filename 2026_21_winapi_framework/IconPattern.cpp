#include "pch.h"
#include "IconPattern.h"
#include "MasterHand.h"

void IconPattern::StartGrab(const wstring& iconName)
{
	constexpr float CARRY_Y_RATIO = 0.2f; // 들고 오는 높이 (화면 높이 비율)

	m_grab.Init(m_hand);
	m_grab.SetCarryPos({ m_hand->GetHome().x, WINDOW_HEIGHT * CARRY_Y_RATIO }); // 자기 쪽 위로 (두 손이 겹치지 않게)
	m_grab.HandMoveIcon(iconName);
}

bool IconPattern::UpdateGrab()
{
	m_grab.Update();
	return !m_grab.IsPlaying();
}
