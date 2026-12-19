#include "pch.h"
#include "DiscordBullet.h"
#include "Player.h"
#include "BoxCollider.h"
#include "ResourceManager.h"
#include "Texture.h"

DiscordBullet::DiscordBullet()
{
	AddComponent<BoxCollider>()->SetTrigger(true); // 기울어져 있으면 OBB로 맞는다
}

void DiscordBullet::Setup(int textureIndex, Vec2 pos, Vec2 velocity, float floorY)
{
	constexpr float SIZE_SCALE = 1.25f; // 캡처 원래 크기보다 얼마나 크게 쏠지

	m_tex = GET_SINGLE(ResourceManager)->GetTexture(L"Discord_Bullet_" + std::to_wstring(textureIndex));
	m_velocity = velocity;
	m_floorY = floorY;
	m_stuck = false;

	// 캡처 원래 크기에 화면 배율을 곱한다 (콜라이더 크기도 같이 정해진다)
	float scale = (float)::GetDpiForSystem() / DESKTOP_DPI * SIZE_SCALE;
	SetSize({ m_tex->GetWidth() * scale, m_tex->GetHeight() * scale });
	SetPos(pos);

	// 쏜 방향만큼 기울인다. 왼쪽으로 날아가면 글자가 뒤집히지 않게 180도 돌려 둔다
	Vec2 dir = velocity.Normalized();
	float deg = std::atan2(dir.y, dir.x) * (180.f / PI);
	if (deg > 90.f)
		deg -= 180.f;
	else if (deg < -90.f)
		deg += 180.f;
	SetAngle(deg);
}

void DiscordBullet::Update()
{
	if (m_stuck)
		return;
	Translate(m_velocity * fDT);

	// 앞쪽 끝이 바닥에 닿으면 박힌다
	Vec2 dir = m_velocity.Normalized();
	Vec2 tip = GetPos() + dir * (GetSize().x / 2.f);
	if (dir.y > 0.f && tip.y >= m_floorY)
	{
		Stick(tip, dir);
		return;
	}
	// 바닥에 닿기 전에 화면 밖으로 나가면 숨기기만 한다 (패턴이 주소를 들고 있어서 여기서 지우지 않는다)
	Vec2 pos = GetPos();
	Vec2 size = GetSize();
	if (pos.x < -size.x || pos.x > WINDOW_WIDTH + size.x || pos.y < -size.x)
		SetActive(false);
}

// 앞쪽 끝이 바닥 밑으로 조금만 들어간 자리에 멈춘다 (한 프레임에 많이 움직여서 지나친 만큼은 되돌린다)
void DiscordBullet::Stick(Vec2 tip, Vec2 dir)
{
	constexpr float BURY_RATIO = 0.1f; // 길이의 몇 %가 바닥 밑에 묻히는지

	m_stuck = true;
	float length = GetSize().x;
	Vec2 floorPoint = tip - dir * ((tip.y - m_floorY) / dir.y); // 날아온 선이 바닥과 만나는 점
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
	// 박힌 부분은 바닥 밑이라 바닥 위만 그린다 (SaveDC/RestoreDC로 잘라 그린 범위를 원래대로 돌린다)
	int saved = ::SaveDC(hdc);
	::IntersectClipRect(hdc, 0, 0, WINDOW_WIDTH, (int)m_floorY);
	Utils::DrawTextureRotated(hdc, m_tex, GetPos(), GetSize(), GetAngle());
	::RestoreDC(hdc, saved);
}

// 처음 닿은 순간 (빠르게 지나가면 Stay 없이 끝날 수 있어서 따로 받는다)
void DiscordBullet::OnCollisionEnter(Collider* other)
{
	HitPlayer(other);
}

// 날아가는 중에도, 박힌 뒤에도 닿아 있으면 데미지 (플레이어 무적 시간 동안은 안 들어간다)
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
