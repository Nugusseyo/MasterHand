#include "pch.h"
#include "Fireball.h"
#include "Player.h"
#include "BoxCollider.h"
#include "ResourceManager.h"

Fireball::Fireball()
{
	m_tex = GET_SINGLE(ResourceManager)->GetTexture(L"Bowser_Fire");
	SetSize({ THICK, LENGTH });
	BoxCollider* collider = AddComponent<BoxCollider>(Vec2{ THICK * 0.8f, LENGTH * 0.85f });
	collider->SetTrigger(true);
}

void Fireball::Update()
{
	m_timer += fDT;
	Translate({ 0.f, FALL_SPEED * fDT });
	if (GetPos().y - LENGTH / 2.f > WINDOW_HEIGHT)
		Destroy();
}

void Fireball::Render(HDC hdc)
{
	int frame = (int)(m_timer / FRAME_TIME) % 2;
	Utils::DrawTextureRotated(hdc, m_tex, GetPos(), { LENGTH, THICK }, ANGLE,
		{ FRAME_W * frame, 0.f }, { FRAME_W, FRAME_H });
}

void Fireball::OnCollisionEnter(Collider* other)
{
	Player* player = dynamic_cast<Player*>(other->GetOwner());
	if (player)
		player->TakeDamage(DAMAGE);
}
