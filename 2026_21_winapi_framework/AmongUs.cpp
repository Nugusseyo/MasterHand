#include "pch.h"
#include "AmongUs.h"
#include "Player.h"
#include "Animator.h"
#include "BoxCollider.h"

AmongUs::AmongUs()
{
	SetSize({ SIZE, SIZE });
	BoxCollider* collider = AddComponent<BoxCollider>(Vec2{ 64.f, 88.f });
	collider->SetOffset({ 0.f, 5.f });
	collider->SetTrigger(true);

	m_animator = AddComponent<Animator>();
	m_animator->AddAnimation(L"Run", L"Among_Run", { 0,0 }, { 512,512 }, { 512,0 }, 3, RUN_FRAME_TIME);
	m_animator->AddAnimation(L"Kill", L"Among_Kill", { 0,0 }, { 512,512 }, { 512,0 }, 3, KILL_FRAME_TIME, false);
	m_animator->SetFlipX(true);
	m_animator->Play(L"Run");
}

void AmongUs::Update()
{
	if (m_killing)
	{
		if (!m_animator->IsFinished())
			return;
		m_killing = false;
		m_animator->Play(L"Run");
	}
	Translate({ -RUN_SPEED * fDT, 0.f });
}

void AmongUs::OnCollisionEnter(Collider* other)
{
	Player* player = dynamic_cast<Player*>(other->GetOwner());
	if (player == nullptr)
		return;
	player->TakeDamage(DAMAGE);
	m_killing = true;
	m_animator->Play(L"Kill");
}
