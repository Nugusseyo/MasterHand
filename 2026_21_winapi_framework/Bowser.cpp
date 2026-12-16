#include "pch.h"
#include "Bowser.h"
#include "Animator.h"

Bowser::Bowser()
{
	m_animator = AddComponent<Animator>();
	m_animator->AddAnimation(L"Idle", L"Bowser", { 0,0 }, { 512,512 }, { 512,0 }, 4, FRAME_TIME);
	m_animator->Play(L"Idle");
}

void Bowser::Setup(float size, bool flip)
{
	SetSize({ size, size });
	m_animator->SetFlipX(flip);
}
