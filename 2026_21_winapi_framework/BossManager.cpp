#include "pch.h"
#include "BossManager.h"
#include "Scene.h"
#include "SceneManager.h"
#include "MasterHand.h"
#include "SlamPattern.h"
#include "ClapManager.h"
#include "SweepPattern.h"
#include "SearchPattern.h"
#include "SteamIconPattern.h"
#include "TrashIconPattern.h"
#include "ChromeIconPattern.h"
#include "DiscordIconPattern.h"
#include "SteamPatternManager.h"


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
	m_invincibleTimer = 0.f;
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
	AddPattern<SlamPattern>(0, 5);
	AddPattern<SweepPattern>(0, 3);
	AddIconPattern<TrashIconPattern>(0, 4);
	AddIconPattern<ChromeIconPattern>(1, 4);
	AddIconPattern<DiscordIconPattern>(2, 4);
	AddIconPattern<SteamIconPattern>(3, 4);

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

// 체력이 줄어든 만큼 페이즈가 올라간다. 페이즈가 오르면 잠깐 무적이 된다 (4분의 1씩 깎일 때마다)
void BossManager::UpdatePhase()
{
	constexpr float INVINCIBLE_TIME = 5.f;

	if (m_invincibleTimer > 0.f)
		m_invincibleTimer -= fDT;

	float lost = 1.f - (float)m_rightHand->GetHp() / m_rightHand->GetMaxHp();
	int phase = std::min((int)(lost * PHASE_COUNT), PHASE_COUNT - 1);
	if (phase > m_phase)
		m_invincibleTimer = INVINCIBLE_TIME;
	m_phase = phase;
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

	if (m_phase == PHASE_COUNT - 1)
		KeepSpiral();

	// 잠깐 쉬고, 쉬는 손이 있으면 다음 패턴
	m_delayTimer -= fDT;
	if (m_delayTimer <= 0.f && StartRandomPattern())
		m_delayTimer = PATTERN_DELAY;
}

// 마지막 페이즈에서는 소용돌이를 계속 켜 둔다 (이미 나오고 있으면 Execute가 무시한다)
// 소용돌이는 받은 손에서 쏘니까 스팀을 든 손이 있으면 그 손, 아직 없으면 오른손을 넘긴다
void BossManager::KeepSpiral()
{
	IconPattern* steam = m_iconPatterns[PHASE_COUNT - 1].get();
	MasterHand* hand = (steam != nullptr && steam->IsRunning()) ? steam->GetHand() : m_rightHand;
	GET_SINGLE(SteamPatternManager)->Execute(SteamPatternType::Spiral, hand);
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
	constexpr float NORMAL_CHANCE = 0.5f; // 일반 패턴(Slam, Sweep)이 나올 확률. 페이즈가 올라가 아이콘 패턴이 늘어도 그대로

	MasterHand* hand = PickFreeHand();
	if (hand == nullptr)
		return false;

	vector<BossPattern*> normals;
	vector<BossPattern*> icons;
	for (int phase = 0; phase <= m_phase; ++phase) // 지난 페이즈 패턴도 계속 쓴다
	{
		for (auto& pattern : m_patterns[phase])
		{
			if (!pattern->IsRunning())
				normals.push_back(pattern.get());
		}
		IconPattern* icon = m_iconPatterns[phase].get();
		if (icon != nullptr && CanStartIcon(icon))
			icons.push_back(icon);
	}
	if (normals.empty() && icons.empty())
		return false;

	// 일반이냐 아이콘이냐를 먼저 정하고, 그 안에서 몫대로 뽑는다 (한쪽이 비어 있으면 다른 쪽)
	bool pickNormal = icons.empty() || (!normals.empty() && Utils::RandRange(0.f, 1.f) < NORMAL_CHANCE);
	BossPattern* pattern = PickByWeight(pickNormal ? normals : icons);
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
	m_leftHand = nullptr;
	m_rightHand = nullptr;
	m_player = nullptr;
	m_scene = nullptr;
}

// 어느 손이 맞든 보스 체력은 하나 (체력바를 가진 오른손에 있다)
void BossManager::DamageBoss(int damage)
{
	if (m_rightHand == nullptr || IsInvincible())
		return;
	m_rightHand->SetHp(m_rightHand->GetHp() - damage);
}


BossPattern* BossManager::PickByWeight(const vector<BossPattern*>& candidates) const
{
	int total = 0;
	for (BossPattern* pattern : candidates)
		total += GetPickWeight(pattern);

	int pick = std::rand() % total;
	for (BossPattern* pattern : candidates)
	{
		pick -= GetPickWeight(pattern);
		if (pick < 0)
			return pattern;
	}
	return candidates.back();
}

// 뽑을 때 쓰는 몫: 아이콘 패턴은 지난 페이즈 것일수록 1씩 덜 나오고(최소 1), 나머지는 등록한 몫 그대로
// (지금 페이즈 아이콘 패턴이 등록한 몫 그대로라 가장 자주 나온다)
int BossManager::GetPickWeight(BossPattern* pattern) const
{
	for (int phase = 0; phase < m_phase; ++phase)
	{
		if (m_iconPatterns[phase].get() != pattern)
			continue;
		int age = m_phase - phase; // 몇 페이즈 전 아이콘 패턴인지
		return std::max(pattern->GetWeight() - age, 1);
	}
	return pattern->GetWeight();
}

// 두 손이 서로 다른 아이콘 패턴을 같이 할 수 있다
// 단, 화면 가운데를 크게 쓰는 패턴끼리(크롬 검색창, 디코 카드)는 겹치니까 같이 안 나온다
bool BossManager::CanStartIcon(IconPattern* icon) const
{
	if (icon->IsRunning())
		return false;
	if (!icon->UsesScreenCenter())
		return true;
	for (auto& other : m_iconPatterns)
	{
		if (other != nullptr && other->IsRunning() && other->UsesScreenCenter())
			return false;
	}
	return true;
}