#include "pch.h"
#include "ChromeIconPattern.h"
#include "MasterHand.h"
#include "MasterHandController.h"
#include "SteamPatternManager.h"

void ChromeIconPattern::OnStart()
{
	MasterHandController* controller = GET_SINGLE(MasterHandController);
	controller->Init(m_hand);
	controller->HandMoveIcon(L"Google Chrome");
	m_step = Step::Grab;
}

void ChromeIconPattern::OnUpdate()
{
	switch (m_step)
	{
	case Step::Grab:
		Grab();
		break;
	case Step::Play:
		// 검색 패턴이 끝날 때까지 아이콘을 들고 기다린다
		if (!GET_SINGLE(SteamPatternManager)->IsPlaying())
			Return();
		break;
	case Step::Return:
		if (!m_hand->IsMoving())
			Finish();
		break;
	}
}

// 아이콘으로 가서 집어 오는 건 팀원의 컨트롤러가 하고, 다 집어 오면 검색 패턴을 실행한다
void ChromeIconPattern::Grab()
{
	MasterHandController* controller = GET_SINGLE(MasterHandController);
	controller->Update();
	if (controller->IsPlaying())
		return;
	GET_SINGLE(SteamPatternManager)->Execute(SteamPatternType::Search);
	m_step = Step::Play;
}

void ChromeIconPattern::Return()
{
	constexpr float RETURN_TIME = 0.8f;
	m_hand->SetGrabIcon(nullptr); // 아이콘을 놓는다
	m_hand->SetAnim(HandAnim::Idle);
	m_hand->MoveHome(RETURN_TIME);
	m_step = Step::Return;
}
