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
	/*if (GET_KEY(Key::LEFT))
		Translate({ -100.f * fDT, 0 });
	if (GET_KEY(Key::RIGHT))
		Translate({ 100.f * fDT, 0 });
	if (GET_KEY(Key::UP))
		Translate({ 0,-100.f * fDT });
	if (GET_KEY(Key::DOWN))
		Translate({ 0,100.f * fDT });*/
	StandOnScreenBottom();
	Vec2 dir = {};
	if (GET_KEY(Key::LEFT))  dir.x -= 1.f;
	if (GET_KEY(Key::RIGHT)) dir.x += 1.f;
	//if (GET_KEY(Key::UP))    dir.y -= 1.f;
	if (GET_KEYDOWN(Key::UP))
		m_rb->AddImpulse({ 0.f, -400.f * m_rb->GetMass() });
	//if (GET_KEY(Key::DOWN))  dir.y += 1.f;
	if (GET_KEY(Key::Q)) Rotate(-90.f * fDT);
	if (GET_KEYDOWN(Key::E)) Rotate(90.f);
	Vec2 pos = GetPos() + dir.Normalized() * 100.f * fDT;
	Vec2 half = GetSize() / 2.f;
	pos.x = std::clamp(pos.x, half.x, WINDOW_WIDTH - half.x);
	pos.y = std::clamp(pos.y, half.y, WINDOW_HEIGHT - half.y);

	SetPos(pos);
	bool isMove = GET_KEY(Key::LEFT) || GET_KEY(Key::RIGHT) || GET_KEY(Key::UP) || GET_KEY(Key::DOWN);
	m_animator->Play(isMove ? L"Walk" : L"Idle");
	if (GET_KEY(Key::LEFT)) m_animator->SetFlipX(true);
	if (GET_KEY(Key::RIGHT))m_animator->SetFlipX(false);
	//if (isMove)
	//{
	//	m_animator->Play(L"Walk");
	//}
	//else
	//	m_animator->Play(L"Idle");
	
	// 밖으로 못나가게 clamp



	constexpr float FIRE_INTERVAL = 0.1f;
	if (m_fireTimer > 0.f)
		m_fireTimer -= fDT;
	//if (GET_KEY(Key::SPACE) && m_fireTimer <= 0.f)
	if (GET_KEY(Key::SPACE))
	{
		Fire();
		m_fireTimer += FIRE_INTERVAL;
	}

	if (GET_KEYDOWN(Key::Z))
		Scale(0.5f);
	// 1초에 2배씩 커지게 해주세요.
	if (GET_KEY(Key::X))
		Scale(std::pow(2.f, fDT));
		// x^60 = 2;
		// 

	//if (GET_KEYDOWN(Key::SPACE))
	//	GET_SINGLE(SceneManager)->LoadScene(L"Title");
	//Vec2 pos = GetPos();
	//if (GET_KEY(Key::LEFT))
	//	Translate();
	////	pos.x -= 100.f * fDT;
	//if(GET_KEY(Key::RIGHT))
	//	pos.x += 100.f * fDT;
	//SetPos(pos);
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



void Player::Fire()
{
	// scene.AddObject();
	// 1. 씬매니저 통해서 하기
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	Bullet* bullet = scene->AddObject<Bullet>(Layer::PlayerBullet);
	bullet->SetSize({10.f, 20.f});
	bullet->SetPos(GetPos() - Vec2{0.f, GetSize().y / 2});
	//bullet->SetVelocity({0.f, -500.f});
	static float angle = 0.f;
	bullet->SetVelocity(Vec2::FromAngle(DegToRad(angle))* 200.f);
	angle += 10.f;
	
	//// 2. 씬을 주입시키는거야
	//m_scene->addobject();

	//// 3. 층을 나누는거야.

	//// 4. 오브젝

	//// 5. IObjectSpawner
}
