#include "pch.h"
#include "TrashIconPattern.h"
#include "MasterHand.h"
#include "SceneManager.h"
#include "TrashPaper.h"
#include "SoundManager.h"

constexpr int DROP_COUNT = 8;
constexpr float HAND_SPEED = 900.f;
constexpr float PASS_Y_RATIO = 0.1f;
constexpr float SPRINKLE_Y_RATIO = 0.06f;
constexpr float SHAKE_TIME = 0.25f;

void TrashIconPattern::OnStart()
{
	StartGrab(L"휴지통");

	m_dir = m_hand->IsRight() ? -1.f : 1.f;
	m_startX = (m_dir > 0.f) ? 0.f : (float)WINDOW_WIDTH;
	m_endX = WINDOW_WIDTH - m_startX;
	m_otherSide = false;
	m_step = Step::Grab;
}

void TrashIconPattern::OnUpdate()
{
	switch (m_step)
	{
	case Step::Grab:
		Grab();
		break;
	case Step::ToStart:
		if (!m_hand->IsMoving())
			StartPass(false);
		break;
	case Step::StepMove:
		if (!m_hand->IsMoving())
			StartShake();
		break;
	case Step::Shake:
		Shake();
		break;
	case Step::WindUp:
		if (!m_hand->IsMoving())
			StartFlick();
		break;
	case Step::Flick:
		Flick();
		break;
	case Step::ToOther:
		if (!m_hand->IsMoving())
			ArriveOther();
		break;
	case Step::Return:
		if (!m_hand->IsMoving())
			Finish();
		break;
	}
}

void TrashIconPattern::Grab()
{
	if (UpdateGrab())
		StartToStart();
}

void TrashIconPattern::StartToStart()
{
	Vec2 target = { m_startX, WINDOW_HEIGHT * PASS_Y_RATIO };
	MoveIconTo(target, GetTravelTime(target));
	SetTilt(m_dir);
	m_step = Step::ToStart;
}

void TrashIconPattern::StartPass(bool back)
{
	m_back = back;
	m_dropIndex = 0;
	StartStepMove();
}

void TrashIconPattern::StartStepMove()
{
	Vec2 target = { GetDropX(m_dropIndex), WINDOW_HEIGHT * PASS_Y_RATIO };
	MoveIconTo(target, GetTravelTime(target));
	m_step = Step::StepMove;
}

void TrashIconPattern::StartShake()
{
	m_timer = SHAKE_TIME;
	m_dropped = false;
	m_anchor = m_hand->GetPos();
	m_step = Step::Shake;
}

void TrashIconPattern::Shake()
{
	constexpr float DROP_SPEED = 60.f;
	constexpr float DROP_SCALE = 1.f;
	constexpr float DROP_DRAG = 0.f;
	constexpr float SHAKE_DOWN = 20.f;
	constexpr float SHAKE_ANGLE = 25.f;

	m_timer -= fDT;
	if (m_timer <= 0.f)
	{
		FinishShake();
		return;
	}
	float progress = 1.f - m_timer / SHAKE_TIME;
	float wave = std::sin(progress * PI);
	m_hand->SetPos(m_anchor + Vec2{ 0.f, wave * SHAKE_DOWN });
	m_hand->SetGrabAngle(m_tilt + wave * SHAKE_ANGLE * m_facing);

	if (!m_dropped && progress >= 0.5f)
	{
		DropPaper({ 0.f, DROP_SPEED }, DROP_SCALE, DROP_DRAG);
		GET_SINGLE(SoundManager)->Play("Trash_Paper");
		m_dropped = true;
	}
}

void TrashIconPattern::FinishShake()
{
	m_hand->SetPos(m_anchor);
	m_hand->SetGrabAngle(m_tilt);
	++m_dropIndex;

	int count = m_back ? DROP_COUNT - 1 : DROP_COUNT;
	if (m_dropIndex < count)
		StartStepMove();
	else if (!m_back)
		StartPass(true);
	else
		StartWindUp();
}

float TrashIconPattern::GetDropX(int index) const
{
	float ratio = m_back
		? (float)(DROP_COUNT - 1 - index) / DROP_COUNT
		: (index + 0.5f) / DROP_COUNT;
	return m_startX + (m_endX - m_startX) * ratio;
}

void TrashIconPattern::StartWindUp()
{
	constexpr float WINDUP_TIME = 0.6f;
	constexpr float WINDUP_BACK = 40.f;
	constexpr float WINDUP_UP = 30.f;
	constexpr float WINDUP_ANGLE = 40.f;

	Vec2 windUp = GetCornerPos() + Vec2{ -m_facing * WINDUP_BACK, -WINDUP_UP };
	MoveIconTo(windUp, WINDUP_TIME);
	m_hand->SetGrabAngle(m_tilt - WINDUP_ANGLE * m_facing);
	m_step = Step::WindUp;
}

void TrashIconPattern::StartFlick()
{
	constexpr int BURST_COUNT = 20;
	constexpr float MIN_REACH_RATIO = 0.03f;
	constexpr float MAX_REACH_RATIO = 0.65f;
	constexpr float MIN_RISE_RATIO = -0.1f;
	constexpr float MAX_RISE_RATIO = 0.25f;
	constexpr float MIN_SCALE = 0.25f;
	constexpr float MAX_SCALE = 0.45f;
	constexpr float BURST_DRAG = 2.f;
	constexpr float FLICK_PUSH = 50.f;
	constexpr float FLICK_DOWN = 30.f;
	constexpr float FLICK_MOVE_TIME = 0.08f;
	constexpr float FLICK_ANGLE = 25.f;
	constexpr float FLICK_TIME = 0.5f;

	float edgeX = m_otherSide ? m_endX : m_startX;
	float fromEdge = std::abs(GetMouthPos().x - edgeX);
	for (int i = 0; i < BURST_COUNT; ++i)
	{
		float reach = WINDOW_WIDTH * Utils::RandRange(MIN_REACH_RATIO, MAX_REACH_RATIO) - fromEdge;
		float rise = WINDOW_HEIGHT * Utils::RandRange(MIN_RISE_RATIO, MAX_RISE_RATIO);
		Vec2 velocity = Vec2{ std::max(reach, 0.f) * m_facing, rise } * BURST_DRAG;
		float scale = Utils::RandRange(MIN_SCALE, MAX_SCALE);
		DropPaper(velocity, scale, BURST_DRAG);
	}
	GET_SINGLE(SoundManager)->Play("Trash_Paper");
	MoveIconTo(GetCornerPos() + Vec2{ m_facing * FLICK_PUSH, FLICK_DOWN }, FLICK_MOVE_TIME);
	m_hand->SetGrabAngle(m_tilt + FLICK_ANGLE * m_facing);
	m_timer = FLICK_TIME;
	m_step = Step::Flick;
}

void TrashIconPattern::Flick()
{
	m_timer -= fDT;
	if (m_timer > 0.f)
		return;
	if (m_otherSide)
		Return();
	else
		StartToOther();
}

void TrashIconPattern::StartToOther()
{
	m_otherSide = true;
	Vec2 target = GetCornerPos();
	MoveIconTo(target, GetTravelTime(target));
	m_step = Step::ToOther;
}

void TrashIconPattern::ArriveOther()
{
	Vec2 before = m_hand->GetGrabOffset();
	m_hand->SetFlip(true);
	m_hand->SetPos(m_hand->GetPos() + before - m_hand->GetGrabOffset());
	SetTilt(-m_dir);
	StartWindUp();
}

void TrashIconPattern::Return()
{
	constexpr float RETURN_TIME = 0.8f;
	m_hand->SetFlip(false);
	m_hand->SetGrabAngle(0.f);
	m_hand->SetGrabIcon(nullptr);
	m_hand->SetAnim(HandAnim::Idle);
	m_hand->MoveHome(RETURN_TIME);
	m_step = Step::Return;
}

void TrashIconPattern::MoveIconTo(Vec2 iconPos, float duration)
{
	m_hand->MoveTo(iconPos - m_hand->GetGrabOffset(), duration);
}

float TrashIconPattern::GetTravelTime(Vec2 iconPos) const
{
	constexpr float MIN_TIME = 0.05f;
	Vec2 iconNow = m_hand->GetPos() + m_hand->GetGrabOffset();
	return std::max(Vec2::Distance(iconNow, iconPos) / HAND_SPEED, MIN_TIME);
}

void TrashIconPattern::SetTilt(float facing)
{
	constexpr float TILT_ANGLE = 135.f;
	m_facing = facing;
	m_tilt = TILT_ANGLE * facing;
	m_hand->SetGrabAngle(m_tilt);
}

void TrashIconPattern::DropPaper(Vec2 velocity, float scale, float drag)
{
	TrashPaper* paper = GET_SINGLE(SceneManager)->GetCurScene()->AddObject<TrashPaper>(Layer::EnemyBullet);
	paper->Setup(GetMouthPos(), velocity, scale, drag);
}

Vec2 TrashIconPattern::GetCornerPos() const
{
	constexpr float CORNER_INSET = 60.f;
	float x = m_otherSide ? m_endX : m_startX;
	float inward = m_otherSide ? -m_dir : m_dir;
	return { x + inward * CORNER_INSET, WINDOW_HEIGHT * SPRINKLE_Y_RATIO };
}

Vec2 TrashIconPattern::GetMouthPos() const
{
	constexpr float MOUTH_DIST = 24.f;
	Vec2 mouthDir = Vec2{ 0.f, -1.f }.Rotated(DegToRad(m_tilt));
	return m_hand->GetPos() + m_hand->GetGrabOffset() + mouthDir * MOUTH_DIST;
}
