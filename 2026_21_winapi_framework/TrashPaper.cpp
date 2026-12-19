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
	// 모양 4가지 중 하나를 골라서 매번 다른 쓰레기처럼 보이게
	int index = std::rand() % TEXTURE_COUNT;
	m_tex = GET_SINGLE(ResourceManager)->GetTexture(L"TrashPaper_" + std::to_wstring(index));
	m_velocity = velocity;
	m_drag = drag;
	SetSize(Vec2{ (float)m_tex->GetWidth(), (float)m_tex->GetHeight() } * scale); // 콜라이더 반지름도 같이 바뀐다
	SetPos(pos);
	SetAngle(Utils::RandRange(0.f, 360.f));
}

void TrashPaper::Update()
{
	constexpr float GRAVITY = 600.f;
	constexpr float SPIN_SPEED = 180.f; // 떨어지면서 도는 속도 (도/초)

	m_velocity.y += GRAVITY * fDT;
	m_velocity -= m_velocity * (m_drag * fDT); // 팀원 ConfettiManager와 같은 공기저항
	Translate(m_velocity * fDT);
	SetAngle(std::fmod(GetAngle() + SPIN_SPEED * fDT, 360.f));

	// 화면 맨 아래에 닿거나 화면 옆으로 나가면 바로 사라진다 (작업 표시줄 앞을 지나 끝까지 떨어진다)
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
	Destroy(); // 맞은 종이는 없어진다
}
