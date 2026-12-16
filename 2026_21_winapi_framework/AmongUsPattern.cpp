#include "pch.h"
#include "AmongUsPattern.h"
#include "Scene.h"
#include "AmongUs.h"
#include "COMManager.h"

void AmongUsPattern::OnStart()
{
	float floorY = WINDOW_HEIGHT - GET_SINGLE(COMManager)->GetABMHeight();
	m_among = m_scene->AddObject<AmongUs>(Layer::EnemyBullet);
	m_among->SetPos({ WINDOW_WIDTH + AmongUs::SIZE / 2.f, floorY - AmongUs::FOOT });
}

void AmongUsPattern::OnUpdate()
{
	if (m_among->GetPos().x > -AmongUs::SIZE / 2.f)
		return;
	m_among->Destroy();
	m_among = nullptr;
	Finish();
}
