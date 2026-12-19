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

void SteamIconPattern::Grab()
{
	if (UpdateGrab())
		StartPlay();
}

void SteamIconPattern::StartPlay()
{
	constexpr float START_INTERVAL = 6.f;

	m_interval = START_INTERVAL;
	PlayNext();
	m_step = Step::Play;
}

void SteamIconPattern::Play()
{
	GET_SINGLE(SteamPatternManager)->Execute(SteamPatternType::Spiral, m_hand);

	m_spawnTimer -= fDT;
	if (m_spawnTimer <= 0.f)
		PlayNext();
}

void SteamIconPattern::PlayNext()
{
	constexpr float INTERVAL_SHRINK = 0.90f;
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
	steam->Execute(idle[std::rand() % idle.size()], m_hand);
}