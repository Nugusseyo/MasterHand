#include "pch.h"
#include "MasterHand.h"
#include "ResourceManager.h"
#include "SceneManager.h"
#include "HealthBar.h"
#include "Animator.h"
#include "MasterHandAsset.h"
#include "CircleCollider.h"

#include "Player.h"
#include "BossManager.h"
#include "Core.h"

MasterHand::MasterHand()
{
	m_animator = AddComponent<Animator>();
	AddComponent<CircleCollider>()->SetTrigger(true);
}

void MasterHand::SetAsset(MasterHandAsset* asset)
{
	if (asset == nullptr || m_asset != nullptr)
		return;
	m_asset = asset;

	const wstring& idleKey = m_asset->GetIdleKey();
	Texture* idle = GET_SINGLE(ResourceManager)->GetTexture(idleKey);
	if (idle)
	{
		int count = m_asset->GetIdleCount();
		Vec2 frame = { (float)idle->GetWidth() / count, (float)idle->GetHeight() };
		m_animator->AddAnimation(ANIM_NAMES[(int)HandAnim::Idle], idleKey, { 0, 0 }, frame, { frame.x, 0 }, count, m_asset->GetIdleFrameTime());
	}
	AddFrameAnim(HandAnim::Fist, m_asset->GetFistKey());
	AddFrameAnim(HandAnim::Grab, m_asset->GetGrabKey());
	AddFrameAnim(HandAnim::Swipe, m_asset->GetSwipeKey());
	AddFrameAnim(HandAnim::Hand, m_asset->GetHandKey());
	AddFrameAnim(HandAnim::Gun, m_asset->GetGunKey());

	Animation* grab = m_animator->FindAnimation(ANIM_NAMES[(int)HandAnim::Grab]);
	if (grab)
		m_grabSize = grab->GetFrameSize();
	SetAnim(HandAnim::Idle);

	if (m_asset->IsRight())
		CreateHealthBar();
}

void MasterHand::AddFrameAnim(HandAnim anim, const wstring& texKey)
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(texKey);
	if (tex == nullptr)
		return;
	Vec2 size = { (float)tex->GetWidth(), (float)tex->GetHeight() };
	m_animator->AddAnimation(ANIM_NAMES[(int)anim], texKey, { 0, 0 }, size, { 0, 0 }, 1, 1.f);
}

void MasterHand::CreateHealthBar()
{
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	if (scene == nullptr)
		return;
	m_healthBar = scene->AddObject<HealthBar>(Layer::UI);
	Vec2 barSize = { 560.f, 20.f };
	m_healthBar->SetSize(barSize);
	m_healthBar->SetPos({ WINDOW_WIDTH * 0.5f, barSize.y * 0.5f + 51.f });
	m_healthBar->SetName(L"MASTER HAND");
	m_healthBar->SetHp(m_hp, m_maxHp);
	m_healthBar->SetActive(false);
}

void MasterHand::Update()
{
	UpdateMove();

	if (m_healthBar)
		m_healthBar->SetInvincible(GET_SINGLE(BossManager)->IsInvincible());
	if (m_healthBar && GET_KEYDOWN(Key::L))
		m_healthBar->SetActive(!m_healthBar->IsActive());

	if (GET_KEYDOWN(Key::J))
		SetHp(m_hp - 10);
	if (GET_KEYDOWN(Key::H))
		SetHp(m_hp + 10);
}

void MasterHand::MoveTo(Vec2 target, float duration)
{
	m_from = GetPos();
	m_to = target;
	m_moveTime = 0.f;
	m_moveDuration = duration;
	m_moving = true;
}

void MasterHand::UpdateMove()
{
	if (!m_moving)
		return;
	m_moveTime += fDT;
	float t = std::min(m_moveTime / m_moveDuration, 1.f);
	SetPos(m_from + (m_to - m_from) * t);
	if (t >= 1.f)
		m_moving = false;
}

void MasterHand::ShowHealthBar()
{
	if (m_healthBar)
		m_healthBar->SetActive(true);
}

void MasterHand::SetHp(int hp)
{
	m_hp = std::clamp(hp, 0, m_maxHp);
	if (m_healthBar)
		m_healthBar->SetHp(m_hp, m_maxHp);
}

void MasterHand::Render(HDC hdc)
{
	if (m_grabIcon)
	{
		Vec2 iconSize = { (float)m_grabIcon->GetWidth(), (float)m_grabIcon->GetHeight() };
		Utils::DrawTextureRotated(hdc, m_grabIcon, GetPos() + GetGrabOffset(), iconSize, m_grabAngle);
	}
}

bool MasterHand::IsRight()
{
	return m_asset != nullptr && m_asset->IsRight();
}

Vec2 MasterHand::GetGrabOffset()
{
	if (m_asset == nullptr)
		return {};
	Vec2 ratio = m_asset->GetGrabRatio();
	Vec2 offset = { m_grabSize.x * ratio.x, m_grabSize.y * ratio.y };
	if (m_flip)
		offset.x = -offset.x; // 손이 반전되면 잡는 위치도 반대쪽
	return offset;
}

// 손 이미지를 좌우로 뒤집는다 (아이콘 잡는 위치는 GetGrabOffset에서 같이 뒤집힌다)
void MasterHand::SetFlip(bool flip)
{
	m_flip = flip;
	m_animator->SetFlipX(flip);
}

void MasterHand::SetAnim(HandAnim anim)
{
	if (m_animator == nullptr || anim == HandAnim::END)
		return;
	m_anim = anim;
	m_animator->Play(ANIM_NAMES[(int)anim]);
	SetSize(m_animator->GetFrameSize());
}

void MasterHand::OnCollisionEnter(Collider* other)
{
	HitPlayer(other);
}

void MasterHand::OnCollisionStay(Collider* other)
{
	HitPlayer(other);
}

// 공격 중일 때 플레이어에 닿으면 때린다
void MasterHand::HitPlayer(Collider* other)
{
	constexpr int DAMAGE = 1;

	if (!m_dangerous)
		return;
	Player* player = dynamic_cast<Player*>(other->GetOwner());
	if (player)
		player->TakeDamage(DAMAGE);
}

// 때린 쪽(플레이어 주먹)이 부른다
bool MasterHand::TakeDamage(int damage)
{
	if (!m_hittable || GET_SINGLE(BossManager)->IsInvincible())
		return false; // 딜 타이밍이 아니면 안 닳는다 (닳는 척 연출은 나중에)
	GET_SINGLE(BossManager)->DamageBoss(damage);
	GET_SINGLE(Core)->GlitchScreen(HIT_GLITCH_TIME);
	return true;
}