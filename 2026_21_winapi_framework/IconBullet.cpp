#include "pch.h"
#include "IconBullet.h"
#include "Player.h"
#include "CircleCollider.h"
#include "Texture.h"

IconBullet::IconBullet()
{
	AddComponent<CircleCollider>()->SetTrigger(true);
}

void IconBullet::Setup(Texture* tex, Vec2 pos, Vec2 velocity)
{
	m_tex = tex;
	m_velocity = velocity;
	SetSize({ (float)tex->GetWidth(), (float)tex->GetHeight() });
	SetPos(pos);
}

void IconBullet::Update()
{
	Translate(m_velocity * fDT);
	Vec2 pos = GetPos();
	Vec2 size = GetSize();
	if (pos.x < -size.x || pos.x > WINDOW_WIDTH + size.x || pos.y < -size.y || pos.y > WINDOW_HEIGHT + size.y)
		Destroy();
}

void IconBullet::Render(HDC hdc)
{
	Utils::DrawTexture(hdc, m_tex, GetPos(), GetSize());
}

void IconBullet::OnCollisionEnter(Collider* other)
{
	Player* player = dynamic_cast<Player*>(other->GetOwner());
	if (player)
		player->TakeDamage(DAMAGE);
}
