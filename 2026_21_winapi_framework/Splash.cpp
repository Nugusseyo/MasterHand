#include "pch.h"
#include "Splash.h"
#include "Animator.h"
Splash::Splash()
{
	m_anim = AddComponent<Animator>();
	Animation* ani =m_anim->AddAnimation(L"SplashEffect",L"Player_splash",{0,0},{70,96},{70,0},10,0.05f);
	ani->SetEndEvent([this]() { Destroy(); });
	m_anim->Play(L"SplashEffect");
	SetSize(m_anim->GetFrameSize());
}

void Splash::Update()
{
	//if (m_anim->IsFinished())
	//	Destroy();
}
