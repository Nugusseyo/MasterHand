#include "pch.h"
#include "BowserPattern.h"
#include "Scene.h"
#include "Bowser.h"
#include "Fireball.h"
#include "COMManager.h"
#include "Core.h"

void BowserPattern::OnStart()
{
	float w = (float)WINDOW_WIDTH;
	float floorY = WINDOW_HEIGHT - GET_SINGLE(COMManager)->GetABMHeight();
	float size = std::min(w / 2.f, floorY);
	m_side = (std::rand() % 2 == 0) ? 1.f : -1.f;

	float edgeX = m_side > 0.f ? w : 0.f;
	float y = floorY - size / 2.f;
	m_peekPos = { edgeX + m_side * (size / 2.f - size * PEEK_RATIO), y };
	m_landPos = { edgeX - m_side * size / 2.f, y };
	m_outPos = { edgeX + m_side * (size / 2.f + OUT_MARGIN), y };
	m_wallHalf = size * WALL_RATIO;

	m_bowser = m_scene->AddObject<Bowser>(Layer::Default);
	m_bowser->Setup(size, m_side < 0.f);
	m_bowser->SetPos(m_peekPos);
	m_fireTimer = 0.f;
	m_landed = false;
}

void BowserPattern::OnUpdate()
{
	UpdateBowserPos();
	PushPlayer();
	UpdateFire();
	if (m_time >= LEAVE_TIME + JUMP_TIME)
	{
		m_bowser->Destroy();
		m_bowser = nullptr;
		Finish();
	}
}

void BowserPattern::UpdateBowserPos()
{
	if (m_time < WAIT_TIME)
		m_bowser->SetPos(m_peekPos);
	else if (m_time < FIRE_TIME)
		m_bowser->SetPos(Jump(m_peekPos, m_landPos, (m_time - WAIT_TIME) / JUMP_TIME));
	else if (m_time < LEAVE_TIME)
	{
		m_bowser->SetPos(m_landPos);
		if (!m_landed)
		{
			m_landed = true;
			GET_SINGLE(Core)->ShakeScreen(SHAKE_TIME, SHAKE_POWER);
		}
	}
	else
		m_bowser->SetPos(Jump(m_landPos, m_outPos, (m_time - LEAVE_TIME) / JUMP_TIME));
}

void BowserPattern::PushPlayer()
{
	float wallX = m_bowser->GetPos().x - m_side * m_wallHalf;
	float playerHalf = m_player->GetSize().x / 2.f;
	Vec2 pos = m_player->GetPos();
	if (m_side > 0.f)
		pos.x = std::min(pos.x, wallX - playerHalf);
	else
		pos.x = std::max(pos.x, wallX + playerHalf);
	m_player->SetPos(pos);
}

Vec2 BowserPattern::Jump(Vec2 from, Vec2 to, float rate) const
{
	rate = std::clamp(rate, 0.f, 1.f);
	Vec2 pos = from + (to - from) * rate;
	pos.y -= JUMP_HEIGHT * 4.f * rate * (1.f - rate);
	return pos;
}

void BowserPattern::UpdateFire()
{
	if (m_time < FIRE_TIME || m_time >= LEAVE_TIME)
		return;
	m_fireTimer -= fDT;
	if (m_fireTimer > 0.f)
		return;
	SpawnFire();
	float rate = (m_time - FIRE_TIME) / FIRE_DURATION;
	m_fireTimer += START_INTERVAL + (END_INTERVAL - START_INTERVAL) * rate;
}

void BowserPattern::SpawnFire()
{
	float half = WINDOW_WIDTH / 2.f;
	float left = m_side > 0.f ? 0.f : half;
	float range = half - Fireball::THICK;
	float x = left + Fireball::THICK / 2.f + range * (std::rand() / (float)RAND_MAX);
	Fireball* fire = m_scene->AddObject<Fireball>(Layer::EnemyBullet);
	fire->SetPos({ x, -Fireball::LENGTH / 2.f });
}
