#include "pch.h"
#include "BossManager.h"
#include "Scene.h"
#include "MasterHand.h"
#include "ResourceManager.h"
#include "SlamPattern.h"
#include "ClapManager.h"


void BossManager::Init(Scene* scene, Object* player)
{
	if (scene == nullptr || player == nullptr)
		return;
	m_player = player;

	ResourceManager* res = GET_SINGLE(ResourceManager);
	m_leftAsset = MasterHandAsset(false, res->GetTexture(L"MasterHand_IdleL"), 3, 0.2f,
		res->GetTexture(L"MasterHand_FistL"), res->GetTexture(L"MasterHand_GrabL"),
		res->GetTexture(L"MasterHand_SwipeL"), res->GetTexture(L"MasterHand_Hand"), { 0.066f, 0.242f });
	m_rightAsset = MasterHandAsset(true, res->GetTexture(L"MasterHand_IdleR"), 3, 0.2f,
		res->GetTexture(L"MasterHand_FistR"), res->GetTexture(L"MasterHand_GrabR"),
		res->GetTexture(L"MasterHand_SwipeR"), res->GetTexture(L"MasterHand_Hand"), { 0.105f, 0.262f });

	Vec2 leftHome = { WINDOW_WIDTH * 0.35f, WINDOW_HEIGHT * 0.25f };
	Vec2 rightHome = { WINDOW_WIDTH * 0.65f, WINDOW_HEIGHT * 0.25f };
	m_leftHand = CreateHand(scene, &m_leftAsset, leftHome);
	m_rightHand = CreateHand(scene, &m_rightAsset, rightHome);
	m_rightHand->ShowHealthBar(); // 체력바는 오른손이 갖고 있다

	m_phase = 0;
	m_delayTimer = PATTERN_DELAY;

	Vec2 clapCenter = GET_SINGLE(ClapManager)->GetCenter();
	float clapOffset = GET_SINGLE(ClapManager)->GetOffset();
	if (clapCenter.x != 0.f || clapCenter.y != 0.f)
	{
		m_leftHand->SetPos({ clapCenter.x - clapOffset, clapCenter.y });
		m_rightHand->SetPos({ clapCenter.x + clapOffset, clapCenter.y });
		m_leftHand->MoveHome(INTRO_TIME);
		m_rightHand->MoveHome(INTRO_TIME);
		m_delayTimer += INTRO_TIME;
	}
	RegisterPatterns();
}

MasterHand* BossManager::CreateHand(Scene* scene, MasterHandAsset* asset, Vec2 home)
{
	MasterHand* hand = scene->AddObject<MasterHand>(Layer::Enemy);
	hand->SetAsset(asset);
	hand->SetPos(home);
	hand->SetHome(home);
	return hand;
}

void BossManager::RegisterPatterns()
{
	// 패턴을 새로 만들면 여기에 한 줄씩 추가
	AddPattern<SlamPattern>(0);
}

void BossManager::StartRandomPattern()
{
	auto& patterns = m_patterns[m_phase];
	if (patterns.empty())
		return;
	m_curPattern = patterns[std::rand() % patterns.size()].get();
	m_curPattern->Start();
}

void BossManager::Update()
{
	if (m_leftHand == nullptr || m_rightHand == nullptr)
		return;

	// 패턴을 하는 중
	if (m_curPattern != nullptr)
	{
		m_curPattern->Update();
		if (m_curPattern->IsFinished())
		{
			m_curPattern = nullptr;
			m_delayTimer = PATTERN_DELAY;
		}
		return;
	}

	// 잠깐 쉬고 다음 패턴
	m_delayTimer -= fDT;
	if (m_delayTimer <= 0.f)
		StartRandomPattern();
}
void BossManager::Release()
{
	m_curPattern = nullptr;
	for (auto& patterns : m_patterns)
		patterns.clear();
	m_leftHand = nullptr;
	m_rightHand = nullptr;
	m_player = nullptr;
}