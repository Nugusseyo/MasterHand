#include "pch.h"
#include "BossManager.h"
#include "Scene.h"
#include "SceneManager.h"
#include "MasterHand.h"
#include "ResourceManager.h"
#include "SlamPattern.h"
#include "ClapManager.h"
#include "SweepPattern.h"
#include "SearchPattern.h"
#include "SteamIconPattern.h"
#include "TrashIconPattern.h"
#include "ChromeIconPattern.h"
#include "DiscordIconPattern.h"
#include "MasterHandController.h"


void BossManager::Init(Scene* scene, Object* player)
{
	if (scene == nullptr || player == nullptr)
		return;
	m_player = player;
	m_scene = scene;

	m_leftAsset = MasterHandAsset(false, L"MasterHand_IdleL", 3, 0.2f,
		L"MasterHand_FistL", L"MasterHand_GrabL",
		L"MasterHand_SwipeL", L"MasterHand_Hand", L"MasterHand_GunL", { 0.066f, 0.242f });
	m_rightAsset = MasterHandAsset(true, L"MasterHand_IdleR", 3, 0.2f,
		L"MasterHand_FistR", L"MasterHand_GrabR",
		L"MasterHand_SwipeR", L"MasterHand_Hand", L"MasterHand_GunR", { 0.105f, 0.262f });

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
	// 패턴을 새로 만들면 여기에 한 줄씩 추가 (페이즈, 몫) 몫이 클수록 자주 나온다
	AddPattern<SlamPattern>(0, 1);
	AddPattern<SweepPattern>(0, 3);
	AddIconPattern<TrashIconPattern>(0, 3);
	AddIconPattern<ChromeIconPattern>(1, 3);
	AddIconPattern<DiscordIconPattern>(2, 3); 
	AddIconPattern<SteamIconPattern>(3, 3); 

	m_searchPattern = std::make_unique<SearchPattern>();
	m_searchPattern->SetScene(m_scene);
	m_searchPattern->SetPlayer(m_player);
}

void BossManager::StartSearchPattern()
{
	if (m_searchPattern == nullptr || m_searchPattern->IsRunning())
		return;
	MasterHand* hand = PickFreeHand();
	if (hand == nullptr)
		return;
	m_searchPattern->Start(hand);
	m_running.push_back(m_searchPattern.get());
}

void BossManager::Render(HDC hdc)
{
	for (BossPattern* pattern : m_running)
		pattern->Render(hdc);
}

// 체력이 줄어든 만큼 페이즈가 올라간다
void BossManager::UpdatePhase()
{
	float lost = 1.f - (float)m_rightHand->GetHp() / m_rightHand->GetMaxHp();
	m_phase = std::min((int)(lost * PHASE_COUNT), PHASE_COUNT - 1);
}

void BossManager::Update()
{
	if (m_leftHand == nullptr || m_rightHand == nullptr)
		return;

	if (m_rightHand->GetHp() <= 0)
	{
		GET_SINGLE(SceneManager)->LoadScene(L"Title"); // 임시: 클리어 연출이 생기면 바꾼다
		return;
	}

	UpdatePhase();
	UpdatePatterns();

	// 이 페이즈에서 두 손이 동시에 공격할 수 있나 (체력이 내려갈수록 true)
	constexpr bool DUAL_HAND[PHASE_COUNT] = { false, true, true, true };
	if (!m_running.empty() && !DUAL_HAND[m_phase])
		return;

	// 잠깐 쉬고, 쉬는 손이 있으면 다음 패턴
	m_delayTimer -= fDT;
	if (m_delayTimer <= 0.f && StartRandomPattern())
		m_delayTimer = PATTERN_DELAY;
}

void BossManager::UpdatePatterns()
{
	for (BossPattern* pattern : m_running)
		pattern->Update();

	size_t removed = std::erase_if(m_running, [](BossPattern* pattern)
		{
			return !pattern->IsRunning();
		});
	if (removed > 0)
		m_delayTimer = PATTERN_DELAY;
}

bool BossManager::StartRandomPattern()
{
	MasterHand* hand = PickFreeHand();
	if (hand == nullptr)
		return false;

	vector<BossPattern*> candidates;
	for (int phase = 0; phase <= m_phase; ++phase) // 지난 페이즈 패턴도 계속 쓴다
	{
		for (auto& pattern : m_patterns[phase])
		{
			if (!pattern->IsRunning())
				candidates.push_back(pattern.get());
		}
	}

	BossPattern* icon = m_iconPatterns[m_phase].get();
	if (icon != nullptr && !IsIconPatternRunning())
		candidates.push_back(icon);
	if (candidates.empty())
		return false;

	BossPattern* pattern = PickByWeight(candidates);
	pattern->Start(hand);
	m_running.push_back(pattern);
	return true;
}

bool BossManager::IsHandFree(MasterHand* hand) const
{
	for (BossPattern* pattern : m_running)
	{
		if (pattern->GetHand() == hand)
			return false;
	}
	return true;
}

MasterHand* BossManager::PickFreeHand() const
{
	bool leftFree = IsHandFree(m_leftHand);
	bool rightFree = IsHandFree(m_rightHand);
	if (leftFree && rightFree)
		return (std::rand() % 2 == 0) ? m_leftHand : m_rightHand;
	if (leftFree)
		return m_leftHand;
	if (rightFree)
		return m_rightHand;
	return nullptr;
}

void BossManager::Release()
{
	m_running.clear();
	for (auto& patterns : m_patterns)
		patterns.clear();
	m_searchPattern.reset();
	for (auto& pattern : m_iconPatterns)
		pattern.reset();
	GET_SINGLE(MasterHandController)->Release(); // 지워질 손을 들고 있지 않게
	m_leftHand = nullptr;
	m_rightHand = nullptr;
	m_player = nullptr;
	m_scene = nullptr;
}

// 어느 손이 맞든 보스 체력은 하나 (체력바를 가진 오른손에 있다)
void BossManager::DamageBoss(int damage)
{
	if (m_rightHand == nullptr)
		return;
	m_rightHand->SetHp(m_rightHand->GetHp() - damage);
}


BossPattern* BossManager::PickByWeight(const vector<BossPattern*>& candidates) const
{
	int total = 0;
	for (BossPattern* pattern : candidates)
		total += pattern->GetWeight();

	int pick = std::rand() % total;
	for (BossPattern* pattern : candidates)
	{
		pick -= pattern->GetWeight();
		if (pick < 0)
			return pattern;
	}
	return candidates.back();
}

bool BossManager::IsIconPatternRunning() const
{
	for (auto& pattern : m_iconPatterns)
	{
		if (pattern != nullptr && pattern->IsRunning())
			return true;
	}
	return false;
}