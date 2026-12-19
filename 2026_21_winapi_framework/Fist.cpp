#include "pch.h"
#include "Fist.h"
#include "CircleCollider.h"
#include "MasterHand.h"
Fist::Fist()
{
	// 밀어내지 않기 Trigger
	AddComponent<CircleCollider>()->SetTrigger(true);
}

void Fist::SetOwner(Object* owner, Vec2 dir)
{
	m_owner = owner;
	m_dir = dir;
	SetPos(owner->GetPos());
}

void Fist::SetPunch(float range, float time)
{
	m_range = range;
	m_time = time;
}

void Fist::OnCollisionEnter(Collider* other)
{
	constexpr int DAMAGE = 20;
	constexpr float HIT_STOP_TIME = .1f;

	MasterHand* hand = dynamic_cast<MasterHand*>(other->GetOwner());
	if (hand && hand->TakeDamage(DAMAGE))
		Time::HitStop(HIT_STOP_TIME);
}

void Fist::Update()
{
	m_timer += fDT;
	if (m_timer >= m_time)
	{
		Destroy();
		return;
	}
	float t = m_timer / m_time;
	float reach = std::sin(t * PI) * m_range;
	SetPos(m_owner->GetPos() + m_dir * reach);
}

void Fist::Render(HDC hdc)
{
	Utils::DrawEllipse(hdc, GetPos(), GetSize());
}