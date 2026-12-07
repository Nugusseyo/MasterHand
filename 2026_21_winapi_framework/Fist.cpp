#include "pch.h"
#include "Fist.h"
#include "CircleCollider.h"
Fist::Fist()
{
	// 밀어내기 하지 않고 알림만 받기
	AddComponent<CircleCollider>()->SetTrigger(true);
}

void Fist::SetOwner(Object* owner, Vec2 dir)
{
	m_owner = owner;
	m_dir = dir;
	SetPos(owner->GetPos());
}

void Fist::Update()
{
	constexpr float PUNCH_TIME = 0.2f;
	constexpr float PUNCH_RANGE = 20.f;
	m_timer += fDT;
	if (m_timer >= PUNCH_TIME)
	{
		Destroy();
		return;
	}
	float t = m_timer / PUNCH_TIME;
	float reach = std::sin(t * PI) * PUNCH_RANGE;
	SetPos(m_owner->GetPos() + m_dir * reach);
}

void Fist::Render(HDC hdc)
{
	Utils::DrawEllipse(hdc, GetPos(), GetSize());
}