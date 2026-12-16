#include "pch.h"
#include "MasterHandController.h"
#include "MasterHand.h"
#include "COMManager.h"
#include "ResourceManager.h"

void MasterHandController::Init(MasterHand* hand)
{
	m_hand = hand;
	m_iconTex = nullptr;
	m_playing = false;
	m_carrying = false;
}

void MasterHandController::Release()
{
	m_hand = nullptr;
	m_iconTex = nullptr;
	m_playing = false;
	m_carrying = false;
}

void MasterHandController::HandMoveIcon(const wstring& iconName)
{
	if (m_hand == nullptr)
		return;
	COMManager* com = GET_SINGLE(COMManager);
	m_carrying = false;
	m_hand->SetAnim(HandAnim::Idle);
	m_hand->SetGrabIcon(nullptr);
	int index = com->FindIcon(iconName);
	if (index < 0)
	{
		m_iconTex = GET_SINGLE(ResourceManager)->GetTexture(com->GetFallbackIcon(iconName));
		Grab();
		return;
	}
	IconData& icon = com->GetIconData()[index];
	m_iconTex = GET_SINGLE(ResourceManager)->GetTexture(L"Icon_" + std::to_wstring(index));
	Vec2 iconCenter = { icon.point.x + m_iconTex->GetWidth() * 0.5f, icon.point.y + m_iconTex->GetHeight() * 0.5f };
	StartMove(iconCenter - m_hand->GetGrabOffset(), REACH_TIME);
}

void MasterHandController::Update()
{
	if (!m_playing || m_hand == nullptr)
		return;
	m_time += fDT;
	if (m_time < m_delay)
		return;
	float t = std::min((m_time - m_delay) / m_duration, 1.f);
	m_hand->SetPos(m_from + (m_to - m_from) * t);
	if (t < 1.f)
		return;

	if (m_carrying)
	{
		m_playing = false;
		return;
	}
	Grab();
}

void MasterHandController::Grab()
{
	m_carrying = true;
	m_hand->SetAnim(HandAnim::Grab);
	m_hand->SetGrabIcon(m_iconTex);
	StartMove({ WINDOW_WIDTH * 0.5f, WINDOW_HEIGHT * 0.2f }, CARRY_TIME, GRAB_WAIT);
}

void MasterHandController::StartMove(Vec2 target, float duration, float delay)
{
	m_from = m_hand->GetPos();
	m_to = target;
	m_time = 0.f;
	m_duration = duration;
	m_delay = delay;
	m_playing = true;
}
