#include "pch.h"
#include "BossManager.h"
#include "Scene.h"
#include "MasterHand.h"
#include "ResourceManager.h"

void BossManager::Init(Scene* scene)
{
	if (scene == nullptr)
		return;
	ResourceManager* res = GET_SINGLE(ResourceManager);
	m_leftAsset = MasterHandAsset(false, res->GetTexture(L"MasterHand_IdleL"), 3, 0.2f,
		res->GetTexture(L"MasterHand_FistL"), res->GetTexture(L"MasterHand_GrabL"),
		res->GetTexture(L"MasterHand_SwipeL"), res->GetTexture(L"MasterHand_Hand"), { 0.066f, 0.242f });
	m_rightAsset = MasterHandAsset(true, res->GetTexture(L"MasterHand_IdleR"), 3, 0.2f,
		res->GetTexture(L"MasterHand_FistR"), res->GetTexture(L"MasterHand_GrabR"),
		res->GetTexture(L"MasterHand_SwipeR"), res->GetTexture(L"MasterHand_Hand"), { 0.105f, 0.262f });

	m_leftHome = { WINDOW_WIDTH * 0.35f, WINDOW_HEIGHT * 0.25f };
	m_rightHome = { WINDOW_WIDTH * 0.65f, WINDOW_HEIGHT * 0.25f };
	m_leftHand = CreateHand(scene, &m_leftAsset, m_leftHome);
	m_rightHand = CreateHand(scene, &m_rightAsset, m_rightHome);
	m_rightHand->ShowHealthBar(); // 체력바는 오른손이 갖고 있다
}

MasterHand* BossManager::CreateHand(Scene* scene, MasterHandAsset* asset, Vec2 home)
{
	MasterHand* hand = scene->AddObject<MasterHand>(Layer::Enemy);
	hand->SetAsset(asset);
	hand->SetPos(home);
	return hand;
}

void BossManager::Update()
{
	if (m_leftHand == nullptr || m_rightHand == nullptr)
		return;
	// 이동 확인용. 패턴을 만들면 지운다
	if (GET_KEYDOWN(Key::NUM1))
		m_leftHand->MoveTo({ m_leftHome.x, WINDOW_HEIGHT * 0.7f }, 0.5f);
	if (GET_KEYDOWN(Key::NUM2))
		m_rightHand->MoveTo({ m_rightHome.x, WINDOW_HEIGHT * 0.7f }, 0.5f);
	if (GET_KEYDOWN(Key::NUM3))
	{
		m_leftHand->MoveTo(m_leftHome, 0.5f);
		m_rightHand->MoveTo(m_rightHome, 0.5f);
	}
}

void BossManager::Release()
{
	m_leftHand = nullptr;
	m_rightHand = nullptr;
}