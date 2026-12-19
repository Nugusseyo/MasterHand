#include "pch.h"
#include "IconPattern.h"
#include "MasterHand.h"

void IconPattern::StartGrab(const wstring& iconName)
{
	constexpr float CARRY_Y_RATIO = 0.2f;

	m_grab.Init(m_hand);
	m_grab.SetCarryPos({ m_hand->GetHome().x, WINDOW_HEIGHT * CARRY_Y_RATIO });
	m_grab.HandMoveIcon(iconName);
}

bool IconPattern::UpdateGrab()
{
	m_grab.Update();
	return !m_grab.IsPlaying();
}
