#include "pch.h"
#include "MasterHand.h"
#include "ResourceManager.h"
#include "SceneManager.h"
#include "HealthBar.h"

MasterHand::MasterHand()
{
	m_handTex = GET_SINGLE(ResourceManager)->GetTexture(L"MasterHand_Hand");
	m_fistTex = GET_SINGLE(ResourceManager)->GetTexture(L"MasterHand_Fist");
	if (m_handTex)
		SetSize({ m_handTex->GetWidth(), m_handTex->GetHeight() });

	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	if (scene == nullptr)
		return;
	m_healthBar = scene->AddObject<HealthBar>(Layer::UI);
	Vec2 barSize = { 560.f, 20.f };
	m_healthBar->SetSize(barSize);
	m_healthBar->SetPos({ WINDOW_WIDTH * 0.5f, barSize.y * 0.5f + 51.f });
	m_healthBar->SetName(L"MASTER HAND");
	m_healthBar->SetHp(m_hp, m_maxHp);
	m_healthBar->SetActive(false);
}

void MasterHand::Update()
{
	if (m_healthBar && GET_KEYDOWN(Key::L))
		m_healthBar->SetActive(!m_healthBar->IsActive());

	if (GET_KEYDOWN(Key::J))
		SetHp(m_hp - 10);
	if (GET_KEYDOWN(Key::H))
		SetHp(m_hp + 10);
}

void MasterHand::SetHp(int hp)
{
	m_hp = std::clamp(hp, 0, m_maxHp);
	if (m_healthBar)
		m_healthBar->SetHp(m_hp, m_maxHp);
}

void MasterHand::Render(HDC hdc)
{
	Utils::DrawTexture(hdc, 
		m_fist 
		? m_fistTex 
		: m_handTex
		, GetPos(), GetSize());
}
