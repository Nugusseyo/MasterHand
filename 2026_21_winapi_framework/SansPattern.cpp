#include "pch.h"
#include "SansPattern.h"
#include "Scene.h"
#include "Object.h"
#include "Rigidbody.h"
#include "ResourceManager.h"
#include "COMManager.h"
#include "Bone.h"
#include "SoundManager.h"

void SansPattern::OnStart()
{
	ResourceManager* res = GET_SINGLE(ResourceManager);
	m_idleTex = res->GetTexture(L"Sans_Idle");
	m_attackTex = res->GetTexture(L"Sans_Attack");
	m_warnTex = res->GetTexture(L"Sans_BoneWarn");

	float w = (float)WINDOW_WIDTH;
	float h = (float)WINDOW_HEIGHT;
	const Vec2 edges[4] = { { 0.f, h / 2.f }, { 0.f, 0.f }, { w, h / 2.f }, { w, 0.f } };
	int spot = std::rand() % 4;
	m_edge = edges[spot];
	m_angle = SPOT_ANGLES[spot];
	m_headDir = Vec2{ 0.f, -1.f }.Rotated(DegToRad(m_angle));
	m_outTime = BONE_TIME + Bone::LIFE_TIME + END_DELAY;
	m_showWarn = false;
	UpdateSansPos();
	GET_SINGLE(SoundManager)->Play("Sans_Talk");
}

void SansPattern::OnUpdate()
{
	UpdateSansPos();
	if (IsMyTime(SLAM_TIME))
		Slam();
	if (IsMyTime(BONE_TIME))
		SpawnBones();
	if (m_time >= m_outTime + SLIDE_TIME)
		Finish();
}

void SansPattern::UpdateSansPos()
{
	float rate = 1.f;
	if (m_time < SLIDE_TIME)
		rate = m_time / SLIDE_TIME;
	else if (m_time > m_outTime)
		rate = 1.f - (m_time - m_outTime) / SLIDE_TIME;
	rate = std::clamp(rate, 0.f, 1.f);

	Vec2 hidden = m_edge - m_headDir * (HEAD_OFFSET + HIDE_MARGIN);
	Vec2 peek = m_edge + m_headDir * WAIST_OFFSET;
	m_sansPos = hidden + (peek - hidden) * rate;
}

void SansPattern::Slam()
{
	Rigidbody* rb = m_player->GetComponent<Rigidbody>();
	if (rb != nullptr)
		rb->SetVelocity({ rb->GetVelocity().x, SLAM_SPEED });

	float floorY = WINDOW_HEIGHT - GET_SINGLE(COMManager)->GetABMHeight();
	float half = BONE_AREA / 2.f;
	float x = std::clamp(m_player->GetPos().x, half, WINDOW_WIDTH - half);
	m_warnPos = { x, floorY - Bone::HEIGHT / 2.f };
	m_showWarn = true;
}

void SansPattern::SpawnBones()
{
	m_showWarn = false;
	float floorY = m_warnPos.y + Bone::HEIGHT / 2.f;
	float left = m_warnPos.x - BONE_AREA / 2.f;
	int count = (int)(BONE_AREA / Bone::WIDTH);
	for (int i = 0; i < count; ++i)
	{
		Bone* bone = m_scene->AddObject<Bone>(Layer::EnemyBullet);
		bone->SetFloor({ left + Bone::WIDTH * (i + 0.5f), floorY });
	}
}

void SansPattern::Render(HDC hdc)
{
	Texture* tex = m_idleTex;
	int frame = (int)(m_time / IDLE_FRAME_TIME) % 2;
	if (m_time >= ATTACK_TIME)
	{
		tex = m_attackTex;
		frame = std::min((int)((m_time - ATTACK_TIME) / ATTACK_FRAME_TIME), ATTACK_FRAME_COUNT - 1);
	}
	Utils::DrawTextureRotated(hdc, tex, m_sansPos, { SANS_SIZE, SANS_SIZE }, m_angle,
		{ FRAME_SIZE * frame, 0.f }, { FRAME_SIZE, FRAME_SIZE });

	if (m_showWarn)
		Utils::DrawTexture(hdc, m_warnTex, m_warnPos, { BONE_AREA, Bone::HEIGHT });
}
