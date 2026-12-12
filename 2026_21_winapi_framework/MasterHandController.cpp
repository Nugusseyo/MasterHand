#include "pch.h"
#include "MasterHandController.h"
#include "MasterHand.h"
#include "COMManager.h"
#include "ResourceManager.h"

namespace
{
	constexpr float REACH_TIME = 2.f;
	constexpr float CARRY_TIME = 1.8f;
	constexpr float GRAB_WAIT = 2.f;
}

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
	vector<IconData>& icons = GET_SINGLE(COMManager)->GetIconData();
	for (size_t i = 0; i < icons.size(); ++i)
	{
		if (_wcsicmp(icons[i].name.c_str(), iconName.c_str()) != 0)
			continue;
		m_iconTex = GET_SINGLE(ResourceManager)->GetTexture(L"Icon_" + std::to_wstring(i));
		Vec2 iconCenter = { icons[i].point.x + m_iconTex->GetWidth() * 0.5f, icons[i].point.y + m_iconTex->GetHeight() * 0.5f };
		m_carrying = false;
		m_hand->SetAnim(HandAnim::Idle);
		m_hand->SetGrabIcon(nullptr);
		StartMove(iconCenter - m_hand->GetGrabOffset(), REACH_TIME);
		return;
	}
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
