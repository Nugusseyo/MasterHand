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
	for (auto& pattern : m_patterns)
		pattern.reset();
	m_scene = nullptr;
	m_player = nullptr;
}
