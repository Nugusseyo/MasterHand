#include "pch.h"
#include "GeometryPattern.h"
#include "Scene.h"
#include "GeometryCube.h"
#include "COMManager.h"
#include "SoundManager.h"

void GeometryPattern::OnStart()
{
	float floorY = WINDOW_HEIGHT - GET_SINGLE(COMManager)->GetABMHeight();
	float bowserSize = std::min(WINDOW_WIDTH / 2.f, floorY);
	m_cube = m_scene->AddObject<GeometryCube>(Layer::EnemyBullet);
	m_cube->Setup(bowserSize * SIZE_RATIO, floorY);
	GET_SINGLE(SoundManager)->Play("GD_Intro");
}

void GeometryPattern::OnUpdate()
{
	if (m_cube->GetPos().x - m_cube->GetSize().x / 2.f <= WINDOW_WIDTH)
		return;
	m_cube->Destroy();
	m_cube = nullptr;
	Finish();
}
