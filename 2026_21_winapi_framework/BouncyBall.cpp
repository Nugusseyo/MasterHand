#include "pch.h"
#include "BouncyBall.h"
#include "Player.h"
#include "CircleCollider.h"
#include "ResourceManager.h"
#include "Core.h"

BouncyBall::BouncyBall()
{
	m_tex = GET_SINGLE(ResourceManager)->GetTexture(L"FallbackIcon_Chrome");
	AddComponent<CircleCollider>()->SetTrigger(true);
}

void BouncyBall::Setup(Vec2 pos, Vec2 dir, float floorY)
{
	SetSize({ SIZE, SIZE });
	SetPos(pos);
	m_velocity = dir * SPEED;
	m_floorY = floorY;
}

void BouncyBall::Update()
{
	Translate(m_velocity * fDT);
	SetAngle(std::fmod(GetAngle() + SPIN_SPEED * fDT, 360.f));
	if (m_bounceCount < MAX_BOUNCE)
		Bounce();
}

void BouncyBall::Bounce()
{
	float half = SIZE / 2.f;
	Vec2 pos = GetPos();
	bool hit = false;
	if (pos.x - half < 0.f && m_velocity.x < 0.f)
	{
		pos.x = half;
		m_velocity.x = -m_velocity.x;
		hit = true;
	}
	else if (pos.x + half > WINDOW_WIDTH && m_velocity.x > 0.f)
	{
		pos.x = WINDOW_WIDTH - half;
		m_velocity.x = -m_velocity.x;
		hit = true;
	}
	if (pos.y - half < 0.f && m_velocity.y < 0.f)
	{
		pos.y = half;
		m_velocity.y = -m_velocity.y;
		hit = true;
	}
	else if (pos.y + half > m_floorY && m_velocity.y > 0.f)
	{
		pos.y = m_floorY - half;
		m_velocity.y = -m_velocity.y;
		hit = true;
	}
	if (!hit)
		return;
	SetPos(pos);
	++m_bounceCount;
	GET_SINGLE(Core)->ShakeScreen(SHAKE_TIME, SHAKE_POWER);
}

bool BouncyBall::IsGone() const
{
	if (m_bounceCount < MAX_BOUNCE)
		return false;
	float half = SIZE / 2.f;
	Vec2 pos = GetPos();
	return pos.x < -half || pos.x > WINDOW_WIDTH + half || pos.y < -half || pos.y > WINDOW_HEIGHT + half;
}

void BouncyBall::Render(HDC hdc)
{
	Utils::DrawTextureRotated(hdc, m_tex, GetPos(), GetSize(), GetAngle());
}

void BouncyBall::OnCollisionEnter(Collider* other)
{
	Player* player = dynamic_cast<Player*>(other->GetOwner());
	if (player)
		player->TakeDamage(DAMAGE);
}
