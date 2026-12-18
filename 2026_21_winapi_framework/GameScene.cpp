#include "pch.h"
#include "GameScene.h"
#include "Player.h"
#include "SceneManager.h"
#include "Enemy.h"
#include "Formation.h"
#include "CollisionManager.h"
#include "BossManager.h"
#include "Core.h"
#include "AlarmManager.h"
#include "AlarmStorage.h"
#include "SteamPatternManager.h"
#include "ResourceManager.h"

// 템플릿 메서드
void GameScene::OnUpdate()
{
	Time::SetScale(GET_KEY(Key::V) ? 0.5f : 1.f);
	// 게임씬만의 update
	if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Title");
	if (GET_KEYDOWN(Key::F))
		GET_SINGLE(SceneManager)->LoadScene(L"MasterHandTest");
	if (GET_KEYDOWN(Key::G))
		GET_SINGLE(Core)->GlitchScreen(GLITCH_TIME);
	if (GET_KEYDOWN(Key::NUM0))
		GET_SINGLE(SteamPatternManager)->ToggleTest();
	if (GET_KEYDOWN(Key::NUM3))
		GET_SINGLE(BossManager)->StartSearchPattern();
	if (GET_KEYDOWN(Key::NUM4))
		GET_SINGLE(SteamPatternManager)->Execute(SteamPatternType::Spiral);
	if (GET_KEYDOWN(Key::NUM6))
		GET_SINGLE(SteamPatternManager)->Execute(SteamPatternType::Geometry);
	if (GET_KEYDOWN(Key::NUM7))
		GET_SINGLE(SteamPatternManager)->Execute(SteamPatternType::Bowser);
	if (GET_KEYDOWN(Key::NUM8))
		GET_SINGLE(SteamPatternManager)->Execute(SteamPatternType::AmongUs);
	if (GET_KEYDOWN(Key::NUM9))
		GET_SINGLE(SteamPatternManager)->Execute(SteamPatternType::Sans);

	constexpr int DEBUG_BOSS_DAMAGE = 100;
	if (GET_KEYDOWN(Key::K))
		GET_SINGLE(BossManager)->DamageBoss(DEBUG_BOSS_DAMAGE);

	GET_SINGLE(BossManager)->Update();
	GET_SINGLE(SteamPatternManager)->Update();
}
void GameScene::OnRender(HDC hdc)
{
	// 게임씬만의 render
	GET_SINGLE(BossManager)->Render(hdc);
	GET_SINGLE(SteamPatternManager)->Render(hdc);
	RenderCrack(hdc);
}

void GameScene::Init()
{
	auto* cm = GET_SINGLE(CollisionManager);
	cm->SetLayerCollision(Layer::PlayerBullet,Layer::Enemy,true);
	cm->SetLayerCollision(Layer::Player,Layer::Enemy,true);
	cm->SetLayerCollision(Layer::Player,Layer::EnemyBullet,true);
	cm->SetLayerCollision(Layer::Player,Layer::BackGround,true);
	cm->SetLayerCollision(Layer::PlayerAttack, Layer::Enemy, true);

	//Object* formation = AddObject<Formation>(Layer::Default);
	//formation->SetPos({ WINDOW_WIDTH / 2, 75.f });

	//for (int i = 0; i < 5; ++i)
	//{
	//	//Object* enemy = new Object;
	//	Enemy* enemy = AddObject<Enemy>(Layer::Enemy);
	//	//enemy->SetPos({200 + i *200, 200});
	//	enemy->SetSize({25,25});
	//	if (i == 2)
	//	{
	//		enemy->Scale(1.5f);
	//		enemy->SetZOrder(1);
	//	}
	//	enemy->SetFormation(formation, {(i - 2) *20, 0});
	//	//AddObject(enemy, Layer::Enemy);
	//}
	//Object* player = new Player;
	Player* player = AddObject<Player>(Layer::Player);
	player->SetPos({ WINDOW_WIDTH / 2, WINDOW_HEIGHT / 3 * 2});
	GET_SINGLE(BossManager)->Init(this, player);
	GET_SINGLE(SteamPatternManager)->Init(this, player);
	m_player = player;
	//player->SetSize({ 50,50 });
	//player->SetScene(this);

	//AddObject<Player>(Layer::Player);

	//AddObject(player, Layer::Player);

	//AddObject<int>(Layer::Default);
	GET_SINGLE(AlarmManager)->ToastAlarm(Tutorial.title, Tutorial.message);
}

void GameScene::OnRelease()
{
	GET_SINGLE(BossManager)->Release();
	GET_SINGLE(SteamPatternManager)->Release();
	m_player = nullptr;
}

void GameScene::RenderCrack(HDC hdc)
{
	constexpr int CRACK_COUNT = 4;

	if (m_player == nullptr)
		return;
	int level = std::min(m_player->GetLostHp(), CRACK_COUNT);
	if (level <= 0)
		return;
	Texture* crack = GET_SINGLE(ResourceManager)->GetTexture(L"ScreenCrack_" + std::to_wstring(level));
	if (crack)
		Utils::DrawTexture(hdc, crack, { WINDOW_WIDTH * 0.5f, WINDOW_HEIGHT * 0.5f }, { (float)WINDOW_WIDTH, (float)WINDOW_HEIGHT });
}