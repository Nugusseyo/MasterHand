#include "pch.h"
#include "SteamIconPattern.h"

void SteamIconPattern::OnStart()
{
	StartGrab(L"steam");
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
	}
}

// 아이콘으로 가서 집어 오는 건 팀원의 컨트롤러가 한다
void SteamIconPattern::Grab()
{
	if (UpdateGrab())
		StartPlay();
}

void SteamIconPattern::StartPlay()
{
	constexpr float START_INTERVAL = 9.f; // 팀원 ToggleTest와 같은 값

	ResetRemaining();
	m_interval = START_INTERVAL;
	PlayNext(); // 들고 오자마자 하나 바로
	m_step = Step::Play;
}

// 마지막 페이즈 패턴이라 끝내지 않는다. 보스가 쓰러질 때까지 아이콘을 계속 들고 스팀 패턴을 내보낸다
void SteamIconPattern::Play()
{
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
		ResetRemaining(); // 한 바퀴 다 나왔으면 다시 처음부터
	if (m_remaining.empty())
		return;
	int index = std::rand() % m_remaining.size();
	GET_SINGLE(SteamPatternManager)->Execute(m_remaining[index], m_hand);
	m_remaining.erase(m_remaining.begin() + index);
}

void SteamIconPattern::ResetRemaining()
{
	m_remaining.clear();
	for (int i = 0; i < (int)SteamPatternType::END; ++i)
		m_remaining.push_back((SteamPatternType)i);
}