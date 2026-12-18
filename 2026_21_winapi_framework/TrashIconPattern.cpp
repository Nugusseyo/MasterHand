#include "pch.h"
#include "TrashIconPattern.h"
#include "MasterHand.h"
#include "MasterHandController.h"
#include "SceneManager.h"
#include "TrashPaper.h"

constexpr int DROP_COUNT = 8;             // 한 번 지나갈 때 나누는 칸 수 (화면 너비에 맞춰 간격이 정해진다)
constexpr float HAND_SPEED = 900.f;       // 손이 옮겨 다니는 속도 (픽셀/초). 거리가 멀면 그만큼 오래 걸린다
constexpr float PASS_Y_RATIO = 0.1f;      // 순회하는 높이 (화면 높이 비율)
constexpr float SPRINKLE_Y_RATIO = 0.06f; // 흩뿌리는 구석 높이 (순회보다 더 높게)
constexpr float SHAKE_TIME = 0.25f;       // 칸마다 한 번 탁! 흔드는 시간 (가운데에서 쏟는다)

void TrashIconPattern::OnStart()
{
	MasterHandController* controller = GET_SINGLE(MasterHandController);
	controller->Init(m_hand);
	controller->HandMoveIcon(L"휴지통");

	// 자기 쪽 화면 끝에서 시작해서 반대쪽 화면 끝까지 간다 (손이 아니라 휴지통 위치 기준)
	m_dir = m_hand->IsRight() ? -1.f : 1.f;
	m_startX = (m_dir > 0.f) ? 0.f : (float)WINDOW_WIDTH;
	m_endX = (m_dir > 0.f) ? (float)WINDOW_WIDTH : 0.f;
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

// 아이콘으로 가서 집어 오는 건 팀원의 컨트롤러가 한다 (스팀과 같다)
void TrashIconPattern::Grab()
{
	MasterHandController* controller = GET_SINGLE(MasterHandController);
	controller->Update();
	if (!controller->IsPlaying())
		StartToStart();
}

// 시작 쪽 화면 끝으로 가면서 휴지통을 가는 쪽 아래로 기울인다
void TrashIconPattern::StartToStart()
{
	Vec2 target = { m_startX, WINDOW_HEIGHT * PASS_Y_RATIO };
	MoveIconTo(target, GetTravelTime(target));
	SetTilt(m_dir);
	m_step = Step::ToStart;
}

// back이면 돌아오면서 1차 위치 사이사이에 쏟는다
void TrashIconPattern::StartPass(bool back)
{
	m_back = back;
	m_dropIndex = 0;
	StartStepMove();
}

// 다음 쏟을 위치까지만 움직인다
void TrashIconPattern::StartStepMove()
{
	Vec2 target = { GetDropX(m_dropIndex), WINDOW_HEIGHT * PASS_Y_RATIO };
	MoveIconTo(target, GetTravelTime(target));
	m_step = Step::StepMove;
}

// 멈춘 자리에서 한 번 흔들기 시작
void TrashIconPattern::StartShake()
{
	m_timer = SHAKE_TIME;
	m_dropped = false;
	m_anchor = m_hand->GetPos();
	m_step = Step::Shake;
}

// 손을 아래로 탁! 한 번 내렸다 올리면서 휴지통을 더 기울인다. 가장 깊이 내려간 순간 한 개를 쏟는다
void TrashIconPattern::Shake()
{
	constexpr float DROP_SPEED = 60.f;   // 쏟을 때 처음 떨어지는 속도
	constexpr float DROP_SCALE = 1.f;    // 순회 종이는 원래 크기 (흩뿌리는 종이보다 크다)
	constexpr float DROP_DRAG = 0.f;     // 순회 종이는 공기저항 없이 묵직하게 떨어진다
	constexpr float SHAKE_DOWN = 20.f;   // 손이 아래로 내려가는 거리
	constexpr float SHAKE_ANGLE = 25.f;  // 휴지통을 더 기울이는 각도

	m_timer -= fDT;
	if (m_timer <= 0.f)
	{
		FinishShake();
		return;
	}
	// 0 → 1 → 0 으로 한 번만 (sin 반 바퀴)
	float progress = 1.f - m_timer / SHAKE_TIME;
	float wave = std::sin(progress * DegToRad(180.f));
	m_hand->SetPos(m_anchor + Vec2{ 0.f, wave * SHAKE_DOWN });
	m_hand->SetGrabAngle(m_tilt + wave * SHAKE_ANGLE * m_facing);

	if (!m_dropped && progress >= 0.5f)
	{
		DropPaper({ 0.f, DROP_SPEED }, DROP_SCALE, DROP_DRAG);
		m_dropped = true;
	}
}

// 흔들기가 끝나면 제자리로 돌리고, 다음 칸으로 가거나 순회를 끝낸다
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

// 1차: 칸 가운데 / 2차: 칸 경계 = 1차 위치 사이사이 (돌아오는 순서대로)
float TrashIconPattern::GetDropX(int index) const
{
	float ratio = m_back
		? (float)(DROP_COUNT - 1 - index) / DROP_COUNT
		: (index + 0.5f) / DROP_COUNT;
	return m_startX + (m_endX - m_startX) * ratio;
}

// 탁 치기 전에 구석 위로 팔을 뒤로 젖힌다 (휴지통도 덜 기울여서 힘을 모으는 자세, 플레이어가 볼 틈)
void TrashIconPattern::StartWindUp()
{
	constexpr float WINDUP_TIME = 0.6f;
	constexpr float WINDUP_BACK = 40.f;  // 바깥쪽으로 젖히는 거리
	constexpr float WINDUP_UP = 30.f;    // 위로 드는 거리
	constexpr float WINDUP_ANGLE = 40.f; // 덜 기울이는 각도

	Vec2 windUp = GetCornerPos() + Vec2{ -m_facing * WINDUP_BACK, -WINDUP_UP };
	MoveIconTo(windUp, WINDUP_TIME);
	m_hand->SetGrabAngle(m_tilt - WINDUP_ANGLE * m_facing);
	m_step = Step::WindUp;
}

// 한 번에 탁! 손을 앞아래로 휙 내리면서 작은 종이를 축하 종이가루처럼 터뜨린다
// (팀원 ConfettiManager처럼 아주 빠르게 쏘고 공기저항으로 금방 느려져서 팔랑팔랑 떨어진다)
void TrashIconPattern::StartFlick()
{
	constexpr int BURST_COUNT = 30;
	constexpr float MIN_REACH_RATIO = 0.03f;  // 뿌리는 쪽 화면 끝에서 종이가 날아갈 거리 (화면 너비 비율)
	constexpr float MAX_REACH_RATIO = 0.65f;  // 반대쪽에서 뿌려도 똑같이 65%까지
	constexpr float MIN_RISE_RATIO = -0.1f;   // 처음에 위아래로 퍼지는 거리 (화면 높이 비율, - 위쪽)
	constexpr float MAX_RISE_RATIO = 0.25f;
	constexpr float MIN_SCALE = 0.25f;      // 흩뿌리는 종이는 순회 종이보다 작고 크기도 섞는다
	constexpr float MAX_SCALE = 0.45f;
	constexpr float BURST_DRAG = 2.f;
	constexpr float FLICK_PUSH = 50.f;  // 앞으로 휙 내미는 거리
	constexpr float FLICK_DOWN = 30.f;  // 아래로 휙 내리는 거리
	constexpr float FLICK_MOVE_TIME = 0.08f;
	constexpr float FLICK_ANGLE = 25.f; // 탁 칠 때 더 기울이는 각도
	constexpr float FLICK_TIME = 0.5f;  // 탁 친 자세로 있는 시간

	// 공기저항이 d면 속도 v로 쏜 종이는 v / d만큼 가서 멈춘다 → 가고 싶은 거리 × d로 속도를 정한다
	// 거리를 고르게 뽑으니 한가운데로 몰리지 않고 구석부터 65%까지 고르게 퍼진다
	float edgeX = m_otherSide ? m_endX : m_startX;
	float fromEdge = std::abs(GetMouthPos().x - edgeX); // 입구가 이미 화면 끝에서 떨어져 있는 거리
	for (int i = 0; i < BURST_COUNT; ++i)
	{
		float reach = WINDOW_WIDTH * Utils::RandRange(MIN_REACH_RATIO, MAX_REACH_RATIO) - fromEdge;
		float rise = WINDOW_HEIGHT * Utils::RandRange(MIN_RISE_RATIO, MAX_RISE_RATIO);
		Vec2 velocity = Vec2{ std::max(reach, 0.f) * m_facing, rise } * BURST_DRAG;
		float scale = Utils::RandRange(MIN_SCALE, MAX_SCALE);
		DropPaper(velocity, scale, BURST_DRAG);
	}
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

// 반대쪽 위 구석으로 간다. 다른 이동과 같은 속도로 가니 화면을 건너는 동안 확 넘어가지 않는다
void TrashIconPattern::StartToOther()
{
	m_otherSide = true;
	Vec2 target = GetCornerPos();
	MoveIconTo(target, GetTravelTime(target));
	m_step = Step::ToOther;
}

// 도착하고 나서 손을 좌우 반전하고 휴지통을 화면 안쪽으로 기울인다
void TrashIconPattern::ArriveOther()
{
	// 반전하면 아이콘 잡는 위치가 반대쪽으로 바뀌니, 그만큼 손을 옮겨서 휴지통은 제자리에 있게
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
	m_hand->SetGrabIcon(nullptr); // 아이콘을 놓는다
	m_hand->SetAnim(HandAnim::Idle);
	m_hand->MoveHome(RETURN_TIME);
	m_step = Step::Return;
}

// 휴지통 아이콘이 iconPos에 오도록 손을 옮긴다
void TrashIconPattern::MoveIconTo(Vec2 iconPos, float duration)
{
	m_hand->MoveTo(iconPos - m_hand->GetGrabOffset(), duration);
}

// 아이콘이 iconPos까지 HAND_SPEED로 가는 데 걸리는 시간
float TrashIconPattern::GetTravelTime(Vec2 iconPos) const
{
	constexpr float MIN_TIME = 0.05f; // 거리가 0이어도 0으로 나누지 않게
	Vec2 iconNow = m_hand->GetPos() + m_hand->GetGrabOffset();
	return std::max(Vec2::Distance(iconNow, iconPos) / HAND_SPEED, MIN_TIME);
}

// facing +1: 입구가 오른쪽 아래, -1: 왼쪽 아래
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

// 지금 뿌리는 쪽 위 구석 (휴지통 아이콘 위치). 화면 끝에서 조금 안쪽이라 종이가 화면 안으로 나온다
// 반대쪽으로 가는 동안은 아직 기울기를 안 바꿔서 m_facing 대신 어느 쪽인지로 안쪽 방향을 정한다
Vec2 TrashIconPattern::GetCornerPos() const
{
	constexpr float CORNER_INSET = 60.f;
	float x = m_otherSide ? m_endX : m_startX;
	float inward = m_otherSide ? -m_dir : m_dir;
	return { x + inward * CORNER_INSET, WINDOW_HEIGHT * SPRINKLE_Y_RATIO };
}

// 기울어진 휴지통의 입구 위치 (아이콘 가운데에서 입구 방향으로 조금)
Vec2 TrashIconPattern::GetMouthPos() const
{
	constexpr float MOUTH_DIST = 24.f;
	Vec2 mouthDir = Vec2{ 0.f, -1.f }.Rotated(DegToRad(m_tilt));
	return m_hand->GetPos() + m_hand->GetGrabOffset() + mouthDir * MOUTH_DIST;
}
