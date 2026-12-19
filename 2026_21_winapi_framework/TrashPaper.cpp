#include "pch.h"
#include "TrashPaper.h"
#include "Player.h"
#include "CircleCollider.h"
#include "ResourceManager.h"
#include "Texture.h"

TrashPaper::TrashPaper()
{
	AddComponent<CircleCollider>()->SetTrigger(true);
}

void TrashPaper::Setup(Vec2 pos, Vec2 velocity, float scale, float drag)
{
	int index = std::rand() % TEXTURE_COUNT;
	m_tex = GET_SINGLE(ResourceManager)->GetTexture(L"TrashPaper_" + std::to_wstring(index));
	m_velocity = velocity;
	m_drag = drag;
	SetSize(Vec2{ (float)m_tex->GetWidth(), (float)m_tex->GetHeight() } * scale);
	SetPos(pos);
	SetAngle(Utils::RandRange(0.f, 360.f));
}

void TrashPaper::Update()
{
	constexpr float GRAVITY = 600.f;
	constexpr float SPIN_SPEED = 180.f;

	m_velocity.y += GRAVITY * fDT;
	m_velocity -= m_velocity * (m_drag * fDT);
	Translate(m_velocity * fDT);
	SetAngle(std::fmod(GetAngle() + SPIN_SPEED * fDT, 360.f));

	Vec2 pos = GetPos();
	Vec2 half = GetSize() / 2.f;
	if (pos.y + half.y >= WINDOW_HEIGHT || pos.x < -half.x || pos.x > WINDOW_WIDTH + half.x)
		Destroy();
}

void TrashPaper::Render(HDC hdc)
{
	Utils::DrawTextureRotated(hdc, m_tex, GetPos(), GetSize(), GetAngle());
}

void TrashPaper::OnCollisionEnter(Collider* other)
{
	Player* player = dynamic_cast<Player*>(other->GetOwner());
	if (player == nullptr)
		return;
	player->TakeDamage(DAMAGE);
	Destroy();
}
