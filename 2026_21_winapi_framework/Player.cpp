#include "pch.h"
#include "Player.h"
#include "SceneManager.h"
#include "Scene.h"
#include "Bullet.h"
#include "ResourceManager.h"
#include "Texture.h"
#include "BoxCollider.h"
#include "Animator.h"
#include "Rigidbody.h"
Player::Player()
{
	m_rb = AddComponent<Rigidbody>();
	m_rb->SetUseGravity(true);
	m_rb->SetAirDrag(0.1f);
	m_tex = GET_SINGLE(ResourceManager)->GetTexture(L"Player_walk");
	//if (m_tex != nullptr)
	//	SetSize({ m_tex->GetWidth(), m_tex->GetHeight() });
	AddComponent<BoxCollider>();
	m_animator = AddComponent<Animator>();
	m_animator->AddAnimation(L"Walk", L"Player_walk", { 0,0 }, { 32,32 }, { 32,0 }, 6, 0.2f);
	m_animator->AddAnimation(L"Idle", L"Player_walk", { 0,0 }, { 32,32 }, { 32,0 }, 1, 0.2f);
	m_animator->Play(L"Walk");
	SetSize(m_animator->GetFrameSize());
	// size
}
//void Player::Render(HDC hdc)
//{
//	//Utils::DrawTextureAlpha(hdc, m_tex, GetPos(), GetSize(), 128);
///*	RECT r = Utils::MakeRect(GetPos(), GetSize());
//	BLENDFUNCTION bf = { AC_SRC_OVER, 0, 128, 0 };
//	::AlphaBlend(hdc, r.left, r.top, r.right - r.left, r.bottom - r.top,
//		m_tex->GetTextureDC(), 0, 0, m_tex->GetWidth(), m_tex->GetHeight(), bf);
//	
//	*/
//	//Utils::DrawTextureRotated(hdc, m_tex, GetPos(), GetSize(), m_angle);
//	//float rad = DegToRad(m_angle);
//	//Vec2 halfSize = GetSize() / 2.f;
//	//Vec2 lt = GetPos() + Vec2{-halfSize.x, -halfSize.y}.Rotated(rad);
//	//Vec2 rt = GetPos() + Vec2{halfSize.x, -halfSize.y}.Rotated(rad);
//	//Vec2 lb = GetPos() + Vec2{-halfSize.x, halfSize.y}.Rotated(rad);
//	//POINT pts[3] = { {(LONG)lt.x, (LONG)lt.y}, {(LONG)rt.x, (LONG)rt.y},{(LONG)lb.x, (LONG)lb.y} };
//
//	//::PlgBlt(hdc, pts,
//	//	m_tex->GetTextureDC(), 0, 0, m_tex->GetWidth(), m_tex->GetHeight(),
//	//	m_tex->GetMask(), 0, 0);
//
//	//Utils::DrawTexture(hdc, m_tex, GetPos(), GetSize());
//
//	// 비용 차이
//	// plgblt >>>> trans >> stertch >> bit
//	
//	//Utils::DrawEllipse(hdc, GetPos(), GetSize());
//	//RECT rt = Utils::MakeRect(GetPos(), GetSize());
//	//::BitBlt(hdc, rt.left, rt.top, m_tex->GetWidth(), m_tex->GetHeight(),
//	//	m_tex->GetTextureDC(), 0, 0, SRCCOPY);
//	//::TransparentBlt(hdc, rt.left, rt.top, m_tex->GetWidth(), m_tex->GetHeight(),
//	//	m_tex->GetTextureDC(), 0, 0, m_tex->GetWidth(), m_tex->GetHeight()
//	//,RGB(255,0,255));
//	//::TransparentBlt(hdc, rt.left, rt.top, rt.right - rt.left, rt.bottom - rt.top,
//	//	m_tex->GetTextureDC(), 0, 0, m_tex->GetWidth(), m_tex->GetHeight()
//	//	, RGB(255, 0, 255));
//	///::BitBlt();
//	//int width = rt.right - rt.left;
//	//int height = rt.bottom - rt.top;
//	//::StretchBlt(hdc, rt.left, rt.top, width, height,
//	//	m_tex->GetTextureDC(), 0, 0, m_tex->GetWidth(), m_tex->GetHeight()
//	//	,SRCCOPY);
//
//}

void Player::Update()
{
	bool onGround = StandOnScreenBottom() || m_rb->IsGrounded();
	if (onGround)
		m_canDash = true; // 공중에서는 대쉬 한번만

	// 대쉬 중이면 이동/점프 막고 대쉬만
	if (m_dashTimer > 0.f)
	{
		UpdateDash();
		return;
	}
	float dirX = Move();
	Jump(onGround);
	StartDash(dirX);
	UpdateAnimation(dirX);
}

// 좌우 이동
float Player::Move()
{
	constexpr float MOVE_SPEED = 300.f;
	float dirX = 0.f;
	if (GET_KEY(m_keyLeft)) dirX -= 1.f;
	if (GET_KEY(m_keyRight)) dirX += 1.f;

	Vec2 pos = GetPos();
	pos.x += dirX * MOVE_SPEED * fDT;
	// 밖으로 못나가게 clamp를 해준다
	float halfX = GetSize().x / 2.f;
	pos.x = std::clamp(pos.x, halfX, WINDOW_WIDTH - halfX);
	SetPos(pos);
	return dirX;
}

void Player::Jump(bool onGround)
{
	constexpr float JUMP_POWER = 500.f;
	if (GET_KEYDOWN(m_keyJump) && onGround)
		m_rb->AddImpulse({ 0.f, -JUMP_POWER * m_rb->GetMass() });
}

void Player::StartDash(float dirX)
{
	constexpr float DASH_TIME = 0.15f;
	constexpr float DASH_COOLDOWN = 0.5f;
	if (m_dashCooldown > 0.f)
		m_dashCooldown -= fDT;
	if (!GET_KEYDOWN(m_keyDash) || m_dashCooldown > 0.f || !m_canDash)
		return;

	if (dirX != 0.f)
		m_dashDir = dirX;
	else
		m_dashDir = m_animator->GetFlipX() ? -1.f : 1.f;

	m_dashTimer = DASH_TIME;
	m_dashCooldown = DASH_COOLDOWN;
	m_canDash = false;

	m_rb->SetUseGravity(false);
	m_rb->SetVelocity({ 0.f, 0.f });
}

void Player::UpdateDash()
{
	constexpr float DASH_SPEED = 900.f;
	Vec2 pos = GetPos();
	pos.x += m_dashDir * DASH_SPEED * fDT;

	// 밖으로 못나가게 clamp
	float halfX = GetSize().x / 2.f;
	pos.x = std::clamp(pos.x, halfX, WINDOW_WIDTH - halfX);
	SetPos(pos);

	m_dashTimer -= fDT;
	if (m_dashTimer <= 0.f)
		m_rb->SetUseGravity(true);
}

// 움직이면 Walk, 멈추면 Idle.
void Player::UpdateAnimation(float dirX)
{
	m_animator->Play(dirX != 0.f ? L"Walk" : L"Idle");
	if (dirX < 0.f) m_animator->SetFlipX(true);
	if (dirX > 0.f) m_animator->SetFlipX(false);
}

// 화면 아래로 내려갔으면 올려놓고 떨어지던 속도를 지운다
bool Player::StandOnScreenBottom()
{
	Vec2 pos = GetPos();
	Vec2 half = GetSize() / 2.f;
	pos.x = std::clamp(pos.x, half.x, WINDOW_WIDTH - half.x);

	float floorY = WINDOW_HEIGHT - half.y;
	bool onGround = pos.y >= floorY;
	if (onGround)
	{
		pos.y = floorY;
		Vec2 v = m_rb->GetVelocity();
		if (v.y > 0.f)
			m_rb->SetVelocity({ v.x, 0.f });
	}
	SetPos(pos);
	return onGround;
}

// 주먹으로 교체 예정
void Player::Fire()
{
	// scene.AddObject();
	// 1. 씬매니저 통해서 하기
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	Bullet* bullet = scene->AddObject<Bullet>(Layer::PlayerBullet);
	bullet->SetSize({ 10.f, 20.f });
	bullet->SetPos(GetPos() - Vec2{ 0.f, GetSize().y / 2 });
	//bullet->SetVelocity({0.f, -500.f});
	static float angle = 0.f;
	bullet->SetVelocity(Vec2::FromAngle(DegToRad(angle)) * 200.f);
	angle += 10.f;

	//// 2. 씬을 주입시키는거야
	//m_scene->addobject();

	//// 3. 층을 나누는거야.

	//// 4. 오브젝

	//// 5. IObjectSpawner
}