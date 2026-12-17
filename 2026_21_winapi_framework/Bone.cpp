#include "pch.h"
#include "Bone.h"
#include "Player.h"
#include "BoxCollider.h"
#include "ResourceManager.h"

Bone::Bone()
{
	m_tex = GET_SINGLE(ResourceManager)->GetTexture(L"Sans_Bone");
	AddComponent<BoxCollider>()->SetTrigger(true);
}

void Bone::SetFloor(Vec2 floor)
{
	m_floor = floor;
	SetPos(floor);
	SetSize({ WIDTH, 0.f });
}

void Bone::Update()
{
	m_timer += fDT;
	if (m_timer >= LIFE_TIME)
	{
		Destroy();
		return;
	}
	float rate = 1.f;
	if (m_timer < RISE_TIME)
		rate = m_timer / RISE_TIME;
	else if (m_timer > RISE_TIME + HOLD_TIME)
		rate = (LIFE_TIME - m_timer) / FALL_TIME;
	float height = HEIGHT * rate;
	SetSize({ WIDTH, height });
	SetPos({ m_floor.x, m_floor.y - height / 2.f });
}

void Bone::Render(HDC hdc)
{
	if (GetSize().y > 0.f)
		Utils::DrawTexture(hdc, m_tex, GetPos(), GetSize());
}

void Bone::OnCollisionEnter(Collider* other)
{
	Player* player = dynamic_cast<Player*>(other->GetOwner());
	if (player)
		player->TakeDamage(DAMAGE);
}
