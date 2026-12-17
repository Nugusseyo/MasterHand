#include "pch.h"
#include "GeometryCube.h"
#include "Player.h"
#include "BoxCollider.h"
#include "ResourceManager.h"
#include "Core.h"

GeometryCube::GeometryCube()
{
	m_tex = GET_SINGLE(ResourceManager)->GetTexture(L"Geometry");
	AddComponent<BoxCollider>()->SetTrigger(true);
}

void GeometryCube::Setup(float size, float floorY)
{
	SetSize({ size, size });
	m_floorY = floorY;
	SetPos({ -size / 2.f, floorY - size / 2.f });
}

void GeometryCube::Update()
{
	m_timer += fDT;
	int jumpCount = (int)(m_timer / AIR_TIME);
	if (jumpCount > m_jumpCount)
	{
		m_jumpCount = jumpCount;
		GET_SINGLE(Core)->ShakeScreen(SHAKE_TIME, SHAKE_POWER);
	}
	float rate = (m_timer - jumpCount * AIR_TIME) / AIR_TIME;
	float height = JUMP_HEIGHT * 4.f * rate * (1.f - rate);
	SetPos({ GetPos().x + MOVE_SPEED * fDT, m_floorY - GetSize().y / 2.f - height });
	SetAngle(std::fmod((jumpCount + rate) * SPIN_ANGLE, 360.f));
}

void GeometryCube::Render(HDC hdc)
{
	Utils::DrawTextureRotated(hdc, m_tex, GetPos(), GetSize(), GetAngle());
}

void GeometryCube::OnCollisionEnter(Collider* other)
{
	Player* player = dynamic_cast<Player*>(other->GetOwner());
	if (player)
		player->TakeDamage(DAMAGE);
}
