#include "pch.h"
#include "Player.h"
#include "SceneManager.h"
#include "Scene.h"
#include "Fist.h"
#include "ResourceManager.h"
#include "Texture.h"
#include "CircleCollider.h"
#include "Animator.h"
#include "Rigidbody.h"
#include "COMManager.h"
#include "SoundManager.h"



Player::Player()
{
	m_rb = AddComponent<Rigidbody>();
	m_rb->SetUseGravity(true);
	m_rb->SetAirDrag(0.1f);
	m_tex = GET_SINGLE(ResourceManager)->GetTexture(L"Player_side");
	//if (m_tex != nullptr)
	//	SetSize({ m_tex->GetWidth(), m_tex->GetHeight() });
	AddComponent<CircleCollider>();
	m_animator = AddComponent<Animator>();
	m_animator->AddAnimation(L"Idle", L"Player_side", { 0,0 }, { 52,68 }, { 52,0 }, 2, 0.4f);
	m_animator->AddAnimation(L"Walk", L"Player_side", { 0,68 }, { 52,68 }, { 52,0 }, 4, 0.12f);
	m_animator->AddAnimation(L"Run", L"Player_side", { 0,136 }, { 52,68 }, { 52,0 }, 4, 0.06f);
	m_animator->AddAnimation(L"Hit", L"Player_side", { 0,204 }, { 52,68 }, { 52,0 }, 4, 0.1f, false);
	m_animator->Play(L"Idle");
	SetSize(m_animator->GetFrameSize());
	// size
}

void Player::Update()
{
	UpdateHealth();

	bool onGround = StandOnScreenBottom() || m_rb->IsGrounded();
	if (onGround)
		m_canDash = true;

	// 대쉬 중이면 이동, 점프 막고 대쉬만
	if (m_dashTimer > 0.f)
	{
		UpdateDash();
		return;
	}
	float dirX = Move();
	Jump(onGround);
	StartDash(dirX);
	Punch();
	UpdateAnimation(dirX);

}

float Player::Move()
{
	constexpr float MOVE_SPEED = 350.f;
	float dirX = 0.f;
	if (GET_KEY(m_keyLeft)) dirX -= 1.f;
	if (GET_KEY(m_keyRight)) dirX += 1.f;

	Vec2 pos = GetPos();
	pos.x += dirX * MOVE_SPEED * fDT;

	float halfX = GetSize().x / 2.f;
	pos.x = std::clamp(pos.x, halfX, WINDOW_WIDTH - halfX);
	SetPos(pos);
	return dirX;
}

void Player::Jump(bool onGround)
{
	constexpr float JUMP_POWER = 600.f;
	if (GET_KEYDOWN(m_keyJump) && onGround)
		m_rb->AddImpulse({ 0.f, -JUMP_POWER * m_rb->GetMass() });
}

void Player::StartDash(float dirX)
{
	constexpr float DASH_TIME = 0.15f;
	constexpr float DASH_COOLDOWN = 0.5f;
	if (m_dashCooldown > 0.f)
		m_dashCooldown -= fDT;
	if (!GET_KEYDOWN(m_keyDash) || m_dashCooldown > 0.f || !m_canDash)
		return;

	if (dirX != 0.f)
		m_dashDir = dirX;
	else
		m_dashDir = m_animator->GetFlipX() ? -1.f : 1.f;

	m_dashTimer = DASH_TIME;
	m_dashCooldown = DASH_COOLDOWN;
	m_canDash = false;
	m_animator->Play(L"Run");
	m_animator->SetFlipX(m_dashDir < 0.f);

	m_rb->SetUseGravity(false);
	m_rb->SetVelocity({ 0.f, 0.f });
}

void Player::UpdateDash()
{
	constexpr float DASH_SPEED = 1150.f;
	Vec2 pos = GetPos();
	pos.x += m_dashDir * DASH_SPEED * fDT;

	// 밖으로 못나가게 clamp
	float halfX = GetSize().x / 2.f;
	pos.x = std::clamp(pos.x, halfX, WINDOW_WIDTH - halfX);
	SetPos(pos);

	m_dashTimer -= fDT;
	if (m_dashTimer <= 0.f)
		m_rb->SetUseGravity(true);
}

void Player::UpdateAnimation(float dirX)
{
	if (dirX < 0.f) m_animator->SetFlipX(true);
	if (dirX > 0.f) m_animator->SetFlipX(false);
	if (m_animator->GetCurrent() == m_animator->FindAnimation(L"Hit") && !m_animator->IsFinished())
		return;
	m_animator->Play(dirX != 0.f ? L"Walk" : L"Idle");
}

// 화면 아래로 내려갔으면 올려놓고 떨어지던 속도를 지운다
bool Player::StandOnScreenBottom()
{
	Vec2 pos = GetPos();
	Vec2 half = GetSize() / 2.f;
	pos.x = std::clamp(pos.x, half.x, WINDOW_WIDTH - half.x);

	float floorY = WINDOW_HEIGHT - half.y - 
		GET_SINGLE(COMManager)->GetABMHeight();
	bool onGround = pos.y >= floorY;
	if (onGround)
	{
		pos.y = floorY;
		Vec2 v = m_rb->GetVelocity();
		if (v.y > 0.f)
			m_rb->SetVelocity({ v.x, 0.f });
	}
	SetPos(pos);
	return onGround;
}

void Player::Punch()
{
	constexpr float PUNCH_COOLDOWN = 0.1f; // 펀치 사이 최소 간격
	constexpr float COMBO_WINDOW = 0.25f; // 이 안에 누르면 다음 펀치
	constexpr float FINISH_COOLDOWN = 0.5f;
	constexpr size_t COMBO_COUNT = 2;  // 몇 번까지 이어서 치나
	constexpr float BASE_RANGE = 50.f; // 첫 펀치가 뻗는 거리
	constexpr float RANGE_STEP = 30.f; // 이어서 칠 때마다 늘어나는 거리
	constexpr float BASE_TIME = 0.12f; // 첫 펀치가 뻗었다 돌아오는 시간
	constexpr float TIME_STEP = 0.06f;
	constexpr float BASE_SIZE = 12.f;  // 첫 주먹 크기
	constexpr float SIZE_STEP = 4.f;

	if (m_punchCooldown > 0.f)
		m_punchCooldown -= fDT;
	if (m_comboTimer > 0.f)
	{
		m_comboTimer -= fDT;
		if (m_comboTimer <= 0.f)
			m_comboStep = 0;
	}
	if (!GET_KEYDOWN(m_keyAttack) || m_punchCooldown > 0.f)
		return;

	// 콤보가 이어질수록 주먹이 더 멀리, 더 크게, 조금 더 오래 나간다
	float step = (float)m_comboStep;
	float range = BASE_RANGE + RANGE_STEP * step;
	float time = BASE_TIME + TIME_STEP * step;
	float size = BASE_SIZE + SIZE_STEP * step;
	Vec2 dir = { m_animator->GetFlipX() ? -1.f : 1.f, 0.f }; // 바라보는 쪽으로

	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	Fist* fist = scene->AddObject<Fist>(Layer::PlayerAttack);
	fist->SetSize({ size, size });
	fist->SetOwner(this, dir);
	fist->SetPunch(range, time);
	GET_SINGLE(SoundManager)->Play("Player_Punch");

	++m_comboStep;
	if (m_comboStep >= COMBO_COUNT)
	{
		m_comboStep = 0;
		m_comboTimer = 0.f;
		m_punchCooldown = FINISH_COOLDOWN;
	}
	else
	{	
		m_comboTimer = COMBO_WINDOW;
		m_punchCooldown = PUNCH_COOLDOWN;
	}

}
// 맞은 뒤 잠깐 무적, 한동안 안 맞으면 조금씩 회복
void Player::UpdateHealth()
{
	constexpr float REGEN_INTERVAL = 1.f; // 회복이 시작된 뒤 1칸씩 차는 간격 (미정)

	if (m_invincibleTimer > 0.f)
		m_invincibleTimer -= fDT;

	if (m_hp <= 0 || m_hp >= MAX_HP)
		return;
	m_regenTimer -= fDT;
	if (m_regenTimer <= 0.f)
	{
		++m_hp;
		m_regenTimer = REGEN_INTERVAL;
	}
}

void Player::TakeDamage(int damage)
{
	constexpr float INVINCIBLE_TIME = .5f;
	constexpr float REGEN_DELAY = 8.f; // 맞은 뒤 회복이 시작될 때까지

	if (m_invincibleTimer > 0.f || m_hp <= 0)
		return;

	m_hp = std::max(m_hp - damage, 0);
	m_invincibleTimer = INVINCIBLE_TIME;
	m_regenTimer = REGEN_DELAY;
	m_animator->Play(L"Hit");
	GET_SINGLE(SoundManager)->Play("Player_Hurt");
	if (m_hp <= 0)
		GET_SINGLE(SceneManager)->LoadScene(L"Dead");
}