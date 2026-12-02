#include "pch.h"
#include "Enemy.h"
#include "BoxCollider.h"
#include "SceneManager.h"
#include "Scene.h"
#include "Splash.h"
#include "Rigidbody.h"
Enemy::Enemy()
{
	AddComponent<BoxCollider>();
	m_rb = AddComponent<Rigidbody>();
}

void Enemy::Update()
{
	if (m_dying)
	{
		// 바닥에 누워 1초 지나면, 또는 화면 아래로 빠지면 지우기
		if (m_rb->IsGrounded())
			m_lifeTimer -= fDT;
		if (m_lifeTimer <= 0.f || GetPos().y - GetSize().y / 2.f > WINDOW_HEIGHT)
			Destroy();
		return;                       // 날아가는 동안은 대열도 사격도 없다
	}

	if (m_formation != nullptr)
		m_slot = m_formation->GetPos() + m_offset;   // SetPos 대신 목표만 갱신
	//Translate({ m_dir * 100.f * fDT, 0.f });
	//float half = GetSize().x / 2;
	//if (GetPos().x + half > WINDOW_WIDTH ||
	//	GetPos().x - half < 0.f)
	//	m_dir = -m_dir;
}

void Enemy::Render(HDC hdc)
{
	Utils::DrawRect(hdc, GetPos(), GetSize());
}

void Enemy::SetFormation(Object* formation, Vec2 offset)
{
	m_formation = formation;
	m_offset = offset;
	SetPos(formation->GetPos() + offset);
}

void Enemy::OnCollisionEnter(Collider* other)
{
	Vec2 dir = (GetPos() - other->GetOwner()->GetPos()).Normalized();
	m_knock = dir * 300.f;
	if (--m_hp > 0)
		//return;
		m_rb->AddImpulse(dir * 300.f);
	else
		Die(dir);
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	Splash* effect = scene->AddObject<Splash>(Layer::Effect);
	effect->SetPos(GetPos());
}

void Enemy::Die(Vec2 dir)
{
	// 죽었을 때
	m_dying = true;
	m_rb->SetAirDrag(0.f); // 공중이라 저항 없이
	m_rb->SetUseGravity(true); // 이제 떨어지게
	m_rb->SetBounce(0.3f); // 바닥에 닿으면 살짝 튀게
	m_rb->SetFriction(4.f); //바닥에서 미끄러지다가 멈추게 마찰력
	m_rb->SetVelocity({ dir.x * 100.f, -300.f }); // 옆으로 조금 + 위로 툭 -> 포물선(무게 상관없이 같게)

}
void Enemy::FixedUpdate(float dt)
{
	if (m_dying || m_formation == nullptr)
		return;                       // 죽었으면 고무줄 끄기
	constexpr float SPRING = 60.f;    // 고무줄 세기: 자리에서 1px 벗어날 때마다 미는 힘
	// 자리에서 벗어난 만큼 고무줄로 당긴다. 힘은 한 스텝만 유효하니 스텝마다 넣는다
	m_rb->AddForce((m_slot - GetPos()) * SPRING);
}