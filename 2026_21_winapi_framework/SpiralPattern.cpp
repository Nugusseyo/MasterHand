#include "pch.h"
#include "SpiralPattern.h"
#include "Scene.h"
#include "IconBullet.h"
#include "MasterHand.h"
#include "BossManager.h"
#include "ResourceManager.h"
#include "COMManager.h"

void SpiralPattern::OnStart()
{
	m_hand = PickIdleHand();
	m_fireTimer = 0.f;
	m_angle = 0.f;
	m_iconIndex = 0;
}

void SpiralPattern::OnUpdate()
{
	if (m_time >= DURATION)
	{
		Finish();
		return;
	}
	m_fireTimer -= fDT;
	if (m_fireTimer > 0.f)
		return;
	m_fireTimer += FIRE_INTERVAL;
	Fire();
}

void SpiralPattern::Fire()
{
	if (!IsIdle(m_hand))
		m_hand = PickIdleHand();
	if (m_hand == nullptr)
		return;
	int iconCount = (int)GET_SINGLE(COMManager)->GetIconData().size();
	bool useFallback = iconCount == 0;
	if (useFallback)
		iconCount = COMManager::FALLBACK_ICON_COUNT;
	for (int i = 0; i < ARM_COUNT; ++i)
	{
		wstring key = useFallback ? COMManager::FALLBACK_ICONS[m_iconIndex] : L"Icon_" + std::to_wstring(m_iconIndex);
		Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(key);
		m_iconIndex = (m_iconIndex + 1) % iconCount;
		Vec2 dir = Vec2{ 1.f, 0.f }.Rotated(DegToRad(m_angle + 360.f / ARM_COUNT * i));
		IconBullet* bullet = m_scene->AddObject<IconBullet>(Layer::EnemyBullet);
		bullet->Setup(tex, m_hand->GetPos(), dir * BULLET_SPEED);
	}
	m_angle = std::fmod(m_angle + TURN_ANGLE, 360.f);
}

MasterHand* SpiralPattern::PickIdleHand()
{
	MasterHand* left = GET_SINGLE(BossManager)->GetLeftHand();
	MasterHand* right = GET_SINGLE(BossManager)->GetRightHand();
	bool leftIdle = IsIdle(left);
	bool rightIdle = IsIdle(right);
	if (leftIdle && rightIdle)
		return std::rand() % 2 == 0 ? left : right;
	if (leftIdle)
		return left;
	if (rightIdle)
		return right;
	return nullptr;
}

bool SpiralPattern::IsIdle(MasterHand* hand)
{
	return hand != nullptr && hand->GetAnim() == HandAnim::Idle;
}
