#include "pch.h"
#include "SteamIconPattern.h"
#include "MasterHand.h"
#include "MasterHandController.h"

void SteamIconPattern::OnStart()
{
	MasterHandController* controller = GET_SINGLE(MasterHandController);
	controller->Init(m_hand);
	controller->HandMoveIcon(L"steam");
	m_step = Step::Grab;
}

void SteamIconPattern::OnUpdate()
{
	switch (m_step)
	{
	case Step::Grab:
		Grab();
		break;
	case Step::Play:
		Play();
		break;
	case Step::WaitEnd:
		// 이미 나온 스팀 패턴이 다 끝날 때까지 아이콘을 들고 기다린다
		if (!GET_SINGLE(SteamPatternManager)->IsPlaying())
			Return();
		break;
	case Step::Return:
		if (!m_hand->IsMoving())
			Finish();
		break;
	}
}

// 아이콘으로 가서 집어 오는 건 팀원의 컨트롤러가 한다
void SteamIconPattern::Grab()
{
	MasterHandController* controller = GET_SINGLE(MasterHandController);
	controller->Update();
	if (!controller->IsPlaying())
		StartPlay();
}

void SteamIconPattern::StartPlay()
{
	constexpr float PLAY_TIME = 20.f;     // 아이콘을 들고 스팀 패턴을 내보내는 시간 (미정)
	constexpr float START_INTERVAL = 9.f; // 팀원 ToggleTest와 같은 값

	m_remaining.clear();
	for (int i = 0; i < (int)SteamPatternType::END; ++i)
	{
		if ((SteamPatternType)i == SteamPatternType::Search)
			continue; // 검색(크롬) 패턴은 ChromeIconPattern에서만 나온다
		m_remaining.push_back((SteamPatternType)i);
	}

	m_playTimer = PLAY_TIME;
	m_interval = START_INTERVAL;
	PlayNext(); // 들고 오자마자 하나 바로
	m_step = Step::Play;
}

void SteamIconPattern::Play()
{
	m_playTimer -= fDT;
	if (m_playTimer <= 0.f)
	{
		m_step = Step::WaitEnd; // 더는 안 내보내고 끝나길 기다린다
		return;
	}
	m_spawnTimer -= fDT;
	if (m_spawnTimer <= 0.f)
		PlayNext();
}

// 이번에 아직 안 나온 종류 하나를 실행하고, 다음 간격은 조금 짧게 (팀원 ToggleTest와 같은 방식)
void SteamIconPattern::PlayNext()
{
	constexpr float INTERVAL_STEP = 0.2f;
	constexpr float MIN_INTERVAL = 3.f;

	m_spawnTimer = m_interval;
	m_interval = std::max(m_interval - INTERVAL_STEP, MIN_INTERVAL);

	if (m_remaining.empty())
		return;
	int index = std::rand() % m_remaining.size();
	GET_SINGLE(SteamPatternManager)->Execute(m_remaining[index]);
	m_remaining.erase(m_remaining.begin() + index);
}

void SteamIconPattern::Return()
{
	constexpr float RETURN_TIME = 0.8f;
	m_hand->SetGrabIcon(nullptr); // 아이콘을 놓는다
	m_hand->SetAnim(HandAnim::Idle);
	m_hand->MoveHome(RETURN_TIME);
	m_step = Step::Return;
}