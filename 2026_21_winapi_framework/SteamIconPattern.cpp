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
	constexpr float START_INTERVAL = 6.f;

	m_interval = START_INTERVAL;
	PlayNext(); // 들고 오자마자 하나 바로
	m_step = Step::Play;
}

// 마지막 페이즈 패턴이라 끝내지 않는다. 보스가 쓰러질 때까지 아이콘을 계속 들고 스팀 패턴을 내보낸다
// 스팀을 들고 있는 동안 소용돌이는 이 손에서 계속 나온다 (이미 나오고 있으면 Execute가 무시한다)
void SteamIconPattern::Play()
{
	GET_SINGLE(SteamPatternManager)->Execute(SteamPatternType::Spiral, m_hand);

	m_spawnTimer -= fDT;
	if (m_spawnTimer <= 0.f)
		PlayNext();
}

// 지금 안 나오고 있는 종류 하나를 실행하고, 다음 간격은 일정 비율로 줄인다
// 간격이 패턴 길이보다 짧아지면 앞 패턴이 끝나기 전에 다음이 나와서 4~5개가 겹친다
// (소용돌이는 Play에서 계속 켜 두니 여기서는 안 고른다)
void SteamIconPattern::PlayNext()
{
	constexpr float INTERVAL_SHRINK = 0.90f; // 한 번 나올 때마다 간격이 85%로
	constexpr float MIN_INTERVAL = 1.2f;

	m_spawnTimer = m_interval;
	m_interval = std::max(m_interval * INTERVAL_SHRINK, MIN_INTERVAL);

	SteamPatternManager* steam = GET_SINGLE(SteamPatternManager);
	vector<SteamPatternType> idle;
	for (int i = 0; i < (int)SteamPatternType::END; ++i)
	{
		SteamPatternType type = (SteamPatternType)i;
		if (type != SteamPatternType::Spiral && !steam->IsPlaying(type))
			idle.push_back(type);
	}
	if (idle.empty())
		return;
	steam->Execute(idle[std::rand() % idle.size()], m_hand); // 스팀을 든 손에서 나오게 (팀원 변경)
}