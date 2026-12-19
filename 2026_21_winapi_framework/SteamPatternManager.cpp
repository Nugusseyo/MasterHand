#include "pch.h"
#include "SteamPatternManager.h"
#include "SansPattern.h"
#include "AmongUsPattern.h"
#include "BowserPattern.h"
#include "GeometryPattern.h"
#include "SpiralPattern.h"

void SteamPatternManager::Init(Scene* scene, Object* player)
{
	if (scene == nullptr || player == nullptr)
		return;
	m_scene = scene;
	m_player = player;
	m_playing.clear();
	m_testing = false;
	AddPattern<SansPattern>(SteamPatternType::Sans);
	AddPattern<AmongUsPattern>(SteamPatternType::AmongUs);
	AddPattern<BowserPattern>(SteamPatternType::Bowser);
	AddPattern<GeometryPattern>(SteamPatternType::Geometry);
	AddPattern<SpiralPattern>(SteamPatternType::Spiral);
}

void SteamPatternManager::Execute(SteamPatternType type, MasterHand* hand)
{
	if (type >= SteamPatternType::END || (int)type < 0)
		return;
	SteamPattern* pattern = m_patterns[(int)type].get();
	if (pattern == nullptr)
		return;
	if (std::find(m_playing.begin(), m_playing.end(), pattern) != m_playing.end())
		return;
	m_playing.push_back(pattern);
	pattern->Start(hand);
}

// 박민성 추가
bool SteamPatternManager::IsPlaying(SteamPatternType type)
{
	if (type >= SteamPatternType::END || (int)type < 0)
		return false;
	SteamPattern* pattern = m_patterns[(int)type].get();
	return std::find(m_playing.begin(), m_playing.end(), pattern) != m_playing.end();
}

void SteamPatternManager::Update()
{
	UpdateTest();
	for (SteamPattern* pattern : m_playing)
		pattern->Update();
	for (auto iter = m_playing.begin(); iter != m_playing.end(); )
	{
		if ((*iter)->IsFinished())
			iter = m_playing.erase(iter);
		else
			++iter;
	}
}

void SteamPatternManager::Render(HDC hdc)
{
	for (SteamPattern* pattern : m_playing)
		pattern->Render(hdc);
}

void SteamPatternManager::Release()
{
	m_playing.clear();
	m_testing = false;
	for (auto& pattern : m_patterns)
		pattern.reset();
	m_scene = nullptr;
	m_player = nullptr;
}


void SteamPatternManager::ToggleTest()
{
	m_testing = !m_testing;
	if (!m_testing)
		return;
	m_testInterval = TEST_START_INTERVAL;
	ExecuteTestPattern();
}

void SteamPatternManager::UpdateTest()
{
	if (!m_testing)
		return;
	m_testTimer -= fDT;
	if (m_testTimer <= 0.f)
		ExecuteTestPattern();
}

void SteamPatternManager::ExecuteTestPattern()
{
	m_testTimer = m_testInterval;
	m_testInterval = std::max(m_testInterval - TEST_INTERVAL_STEP, TEST_MIN_INTERVAL);
	vector<SteamPatternType> idleTypes;
	for (int i = 0; i < (int)SteamPatternType::END; ++i)
	{
		SteamPattern* pattern = m_patterns[i].get();
		if (pattern != nullptr && std::find(m_playing.begin(), m_playing.end(), pattern) == m_playing.end())
			idleTypes.push_back((SteamPatternType)i);
	}
	if (idleTypes.empty())
		return;
	Execute(idleTypes[std::rand() % idleTypes.size()]);
}