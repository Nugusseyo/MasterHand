#include "pch.h"
#include "DiscordBullet.h"
#include "Player.h"
#include "BoxCollider.h"
#include "ResourceManager.h"
#include "Texture.h"

DiscordBullet::DiscordBullet()
{
	AddComponent<BoxCollider>()->SetTrigger(true);
}

void DiscordBullet::Setup(int textureIndex, Vec2 pos, Vec2 velocity, float floorY)
{
	constexpr float SIZE_SCALE = 1.25f;

	m_tex = GET_SINGLE(ResourceManager)->GetTexture(L"Discord_Bullet_" + std::to_wstring(textureIndex));
	m_velocity = velocity;
	m_floorY = floorY;
	m_stuck = false;

	float scale = (float)::GetDpiForSystem() / DESKTOP_DPI * SIZE_SCALE;
	SetSize({ m_tex->GetWidth() * scale, m_tex->GetHeight() * scale });
	SetPos(pos);

	Vec2 dir = (velocity.x < 0.f) ? -velocity : velocity;
	SetAngle(RadToDeg(dir.Angle()));
}

void DiscordBullet::Update()
{
	if (m_stuck)
		return;
	Translate(m_velocity * fDT);

	Vec2 dir = m_velocity.Normalized();
	Vec2 tip = GetPos() + dir * (GetSize().x / 2.f);
	if (dir.y > 0.f && tip.y >= m_floorY)
	{
		Stick(tip, dir);
		return;
	}
	Vec2 pos = GetPos();
	Vec2 size = GetSize();
	if (pos.x < -size.x || pos.x > WINDOW_WIDTH + size.x || pos.y < -size.x)
		SetActive(false);
}

void DiscordBullet::Stick(Vec2 tip, Vec2 dir)
{
	constexpr float BURY_RATIO = 0.1f;

	m_stuck = true;
	float length = GetSize().x;
	Vec2 floorPoint = tip - dir * ((tip.y - m_floorY) / dir.y);
	Vec2 newTip = floorPoint + dir * (length * BURY_RATIO);
	SetPos(newTip - dir * (length / 2.f));
}

void DiscordBullet::Render(HDC hdc)
{
	if (!m_stuck)
	{
		Utils::DrawTextureRotated(hdc, m_tex, GetPos(), GetSize(), GetAngle());
		return;
	}
	int saved = ::SaveDC(hdc);
	::IntersectClipRect(hdc, 0, 0, WINDOW_WIDTH, (int)m_floorY);
	Utils::DrawTextureRotated(hdc, m_tex, GetPos(), GetSize(), GetAngle());
	::RestoreDC(hdc, saved);
}

void DiscordBullet::OnCollisionEnter(Collider* other)
{
	HitPlayer(other);
}

void DiscordBullet::OnCollisionStay(Collider* other)
{
	HitPlayer(other);
}

void DiscordBullet::HitPlayer(Collider* other)
{
	Player* player = dynamic_cast<Player*>(other->GetOwner());
	if (player == nullptr)
		return;
	player->TakeDamage(DAMAGE);
}
