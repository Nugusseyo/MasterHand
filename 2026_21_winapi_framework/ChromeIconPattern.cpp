#include "pch.h"
#include "ChromeIconPattern.h"
#include "MasterHand.h"
#include "AlarmManager.h"
#include "AlarmStorage.h"

void ChromeIconPattern::OnStart()
{
	if (!m_guided)
	{
		GET_SINGLE(AlarmManager)->ToastAlarm(ChromeGuide.title, ChromeGuide.message);
		m_guided = true;
	}
	StartGrab(L"Google Chrome");
	m_search.SetScene(m_scene);
	m_search.SetPlayer(m_player);
	m_step = Step::Grab;
}

void ChromeIconPattern::Render(HDC hdc)
{
	if (m_search.IsRunning())
		m_search.Render(hdc);
}

void ChromeIconPattern::OnUpdate()
{
	switch (m_step)
	{
	case Step::Grab:
		Grab();
		break;
	case Step::Play:
		m_search.Update();
		if (!m_search.IsRunning())
			Return();
		break;
	case Step::Return:
		if (!m_hand->IsMoving())
			Finish();
		break;
	}
}

void ChromeIconPattern::Grab()
{
	if (!UpdateGrab())
		return;
	m_search.Start(m_hand);
	m_step = Step::Play;
}

void ChromeIconPattern::Return()
{
	constexpr float RETURN_TIME = 0.8f;
	m_hand->SetGrabIcon(nullptr);
	m_hand->SetAnim(HandAnim::Idle);
	m_hand->MoveHome(RETURN_TIME);
	m_step = Step::Return;
}
