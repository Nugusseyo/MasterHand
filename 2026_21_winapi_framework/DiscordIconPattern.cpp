#include "pch.h"
#include "DiscordIconPattern.h"
#include "MasterHand.h"
#include "Scene.h"
#include "ResourceManager.h"
#include "Texture.h"
#include "COMManager.h"
#include "Core.h"
#include "DiscordCard.h"
#include "DiscordBullet.h"
#include "SoundManager.h"

constexpr int COLUMN_COUNT = 2;         // 카드를 까는 칸 수 (대형 계산이 2칸 기준이다)
constexpr int SWAP_COUNT = 12;          // 대형을 바꾸는 횟수
constexpr float SHUFFLE_PAUSE = 0.06f;  // 대형을 바꾼 뒤 딱 멈춰 있는 시간 (군무처럼 박자를 끊는다)
constexpr float LOCK_TIME = 0.3f;       // 조준이 고정된 뒤 쏘기까지 (이때 피한다)
constexpr float SHOT_INTERVAL = 2.f;    // 한 발 쏘고 다음 발을 쏘기까지
constexpr float AFTER_SHOT_TIME = 0.5f; // 쏜 뒤 쉬는 시간 (나머지는 조준하는 시간)
constexpr float CHOOSE_TIME = 3.f;      // 카드를 고르는 제한 시간 (구글 검색 패턴과 같다)

void DiscordIconPattern::OnStart()
{
	StartGrab(L"Discord");
	m_picked = nullptr;
	m_lastFormation = -1;
	m_lastBullet = -1;
	m_step = Step::Grab;
}

void DiscordIconPattern::OnUpdate()
{
	constexpr float COVER_TIME = 0.6f; // 가리고 나서 섞기 전까지 잠깐 쉬는 시간
	constexpr int SHOT_COUNT = 4;      // 틀렸을 때 쏘는 횟수

	switch (m_step)
	{
	case Step::Grab:
		Grab();
		break;
	case Step::Show:
		if (Tick())
		{
			CoverCards();
			m_timer = COVER_TIME;
			m_step = Step::Cover;
		}
		break;
	case Step::Cover:
		if (Tick())
		{
			m_count = 0;
			StartShuffle();
			m_step = Step::Shuffle;
		}
		break;
	case Step::Shuffle:
		Shuffle();
		break;
	case Step::Choose:
		Choose();
		break;
	case Step::PickReveal:
		if (Tick())
			RevealAll();
		break;
	case Step::RevealAll:
		if (Tick())
			EndReveal();
		break;
	case Step::Aim:
		Aim();
		break;
	case Step::AfterShot:
		if (!Tick())
			break;
		if (m_count < SHOT_COUNT)
			StartAim();
		else
			Return();
		break;
	case Step::Return:
		if (m_hand->IsMoving())
			break;
		ClearBullets(); // 땅에 박힌 총알은 패턴이 끝날 때 사라진다
		Finish();
		break;
	}
}

bool DiscordIconPattern::Tick()
{
	m_timer -= fDT;
	return m_timer <= 0.f;
}

// 아이콘으로 가서 집어 오는 건 팀원의 컨트롤러가 하고, 다 집어 오면 카드를 깔고 정답을 알려준다
void DiscordIconPattern::Grab()
{
	constexpr float SHOW_TIME = 1.8f; // 정답을 알려주는 시간

	if (!UpdateGrab())
		return;
	SpawnCards();
	m_anchor = m_hand->GetPos();
	m_timer = SHOW_TIME;
	m_step = Step::Show;
}

// 화면 가운데에 2줄로 깔고, 그중 한 장만 정답이다. 정답 카드는 초록 테두리로 두근거린다
void DiscordIconPattern::SpawnCards()
{
	constexpr float GAP = 24.f;              // 카드 사이 간격
	constexpr float CENTER_Y_RATIO = 0.55f;  // 카드 묶음의 가운데 높이 (화면 높이 비율)

	ResourceManager* res = GET_SINGLE(ResourceManager);
	Texture* correctTex = res->GetTexture(L"Discord_Correct");
	Texture* wrongTex = res->GetTexture(L"Discord_Wrong");

	int rowCount = CARD_COUNT / COLUMN_COUNT;
	Vec2 cell = { correctTex->GetWidth() + GAP, correctTex->GetHeight() + GAP };
	Vec2 center = { WINDOW_WIDTH * 0.5f, WINDOW_HEIGHT * CENTER_Y_RATIO };
	Vec2 first = center - Vec2{ cell.x * (COLUMN_COUNT - 1), cell.y * (rowCount - 1) } / 2.f;

	int correctIndex = std::rand() % CARD_COUNT;
	for (int i = 0; i < CARD_COUNT; ++i)
	{
		m_slots[i] = first + Vec2{ cell.x * (i % COLUMN_COUNT), cell.y * (i / COLUMN_COUNT) };
		bool correct = i == correctIndex;
		m_cards[i] = m_scene->AddObject<DiscordCard>(Layer::BackEffect);
		m_cards[i]->Setup(correct ? correctTex : wrongTex, correct, m_slots[i]);
		if (correct)
			m_cards[i]->SetMark(DiscordCard::Mark::Answer);
	}
}

void DiscordIconPattern::CoverCards()
{
	for (DiscordCard* card : m_cards)
	{
		card->SetCovered(true);
		card->SetMark(DiscordCard::Mark::None);
	}
}

// 8장이 한꺼번에 같은 박자로 대형을 바꾼다
void DiscordIconPattern::StartShuffle()
{
	constexpr float SLOW_MOVE_TIME = 0.32f; // 첫 대형 이동 시간
	constexpr float FAST_MOVE_TIME = 0.17f; // 마지막 대형 이동 시간

	// 이번 대형에서 i번 자리 카드가 갈 자리를 계산한다 (바로 전 대형은 빼고 고른다)
	Formation formation = (Formation)PickExceptLast((int)Formation::END, m_lastFormation);
	int dest[CARD_COUNT] = {};
	for (int i = 0; i < CARD_COUNT; ++i)
		dest[i] = GetDest(formation, i);

	// 모든 카드가 두 장씩 서로 자리를 바꾸면 가로질러 가는 대형이라, 앞/뒤로 나눠 지나가게 한다
	bool cross = true;
	for (int i = 0; i < CARD_COUNT; ++i)
		cross = cross && dest[dest[i]] == i;

	// 뒤로 갈수록 빨라진다
	float t = (float)m_count / (SWAP_COUNT - 1);
	m_moveTime = SLOW_MOVE_TIME + (FAST_MOVE_TIME - SLOW_MOVE_TIME) * t;

	DiscordCard* moved[CARD_COUNT] = {};
	for (int i = 0; i < CARD_COUNT; ++i)
	{
		int to = dest[i];
		int depth = 0;
		if (cross)
			depth = to > i ? 1 : -1; // 오른쪽/아래로 가는 카드가 앞으로 지나간다
		m_cards[i]->MoveTo(m_slots[to], m_moveTime, depth);
		moved[to] = m_cards[i];
	}
	for (int i = 0; i < CARD_COUNT; ++i)
		m_cards[i] = moved[i];
	m_timer = m_moveTime + SHUFFLE_PAUSE;
}

// 대형을 바꿀 때 slot 자리 카드가 갈 자리 (자리 번호 = 줄 × 2 + 칸, 위에서부터 [0 1] [2 3] [4 5] [6 7])
int DiscordIconPattern::GetDest(Formation formation, int slot)
{
	constexpr int BLOCK_ROWS = 2; // 위/아래로 나눈 묶음 하나의 줄 수

	int rowCount = CARD_COUNT / COLUMN_COUNT;
	int row = slot / COLUMN_COUNT;
	int col = slot % COLUMN_COUNT;
	switch (formation)
	{
	case Formation::RingCW:  // 바깥 테두리를 따라 시계 방향으로 한 칸
		return StepRing(row, col, rowCount, 1);
	case Formation::RingCCW: // 바깥 테두리를 따라 반시계 방향으로 한 칸
		return StepRing(row, col, rowCount, -1);
	case Formation::BlockCW:  // 위 4장은 시계, 아래 4장은 반시계로 돈다
	case Formation::BlockCCW: // 위 4장은 반시계, 아래 4장은 시계로 돈다
	{
		int block = row / BLOCK_ROWS;
		bool clockwise = (block == 0) == (formation == Formation::BlockCW);
		int local = StepRing(row % BLOCK_ROWS, col, BLOCK_ROWS, clockwise ? 1 : -1);
		return local + block * BLOCK_ROWS * COLUMN_COUNT;
	}
	case Formation::SwapColumn: // 모든 줄이 좌우를 바꾼다
		return row * COLUMN_COUNT + (COLUMN_COUNT - 1 - col);
	case Formation::SwapRow:    // 두 줄씩 위아래를 바꾼다 (짝수 줄은 아래로, 홀수 줄은 위로)
		return (row % 2 == 0 ? row + 1 : row - 1) * COLUMN_COUNT + col;
	}
	return slot;
}

// 2칸짜리 띠를 한 바퀴 도는 순서에서 dir칸 옮긴 자리 (오른쪽 칸은 아래로, 왼쪽 칸은 위로 돌면 시계 방향)
int DiscordIconPattern::StepRing(int row, int col, int rowCount, int dir)
{
	int length = rowCount * COLUMN_COUNT; // 띠를 한 바퀴 도는 자리 수
	int order = (col == COLUMN_COUNT - 1) ? row : length - 1 - row;
	order = (order + dir + length) % length;
	if (order < rowCount)
		return order * COLUMN_COUNT + (COLUMN_COUNT - 1); // 오른쪽 칸
	return (length - 1 - order) * COLUMN_COUNT;           // 왼쪽 칸
}

// 대형이 바뀌는 박자에 맞춰 손이 지휘하듯 까딱인다
void DiscordIconPattern::Shuffle()
{
	constexpr float CONDUCT_DIP = 18.f;

	m_timer -= fDT;
	float progress = std::clamp(1.f - (m_timer - SHUFFLE_PAUSE) / m_moveTime, 0.f, 1.f);
	m_hand->SetPos(m_anchor + Vec2{ 0.f, std::sin(progress * PI) * CONDUCT_DIP });
	if (m_timer > 0.f)
		return;

	if (++m_count < SWAP_COUNT)
	{
		StartShuffle();
		return;
	}
	m_hand->SetPos(m_anchor);
	m_timer = CHOOSE_TIME;
	m_step = Step::Choose;
}

// 제한 시간(CHOOSE_TIME) 안에 마우스로 한 장을 클릭한다. 마우스를 올린 카드는 파란 테두리로 살짝 커진다
void DiscordIconPattern::Choose()
{
	constexpr float PICK_TIME = 0.7f; // 고른 카드만 먼저 보여주는 시간

	Vec2 mouse = Input::GetMousePos();
	DiscordCard* hovered = nullptr;
	for (DiscordCard* card : m_cards)
	{
		if (card->Contains(mouse))
		{
			hovered = card;
			break;
		}
	}
	for (DiscordCard* card : m_cards)
		card->SetMark(card == hovered ? DiscordCard::Mark::Hover : DiscordCard::Mark::None);

	if (Tick())
	{
		TimeOver();
		return;
	}
	if (hovered == nullptr || !GET_KEYDOWN(Key::LBUTTON))
		return;

	// 고른 카드를 먼저 뒤집어서 맞으면 초록으로 통통, 틀리면 빨강으로 부르르
	m_picked = hovered;
	m_picked->SetCovered(false);
	m_picked->SetMark(m_picked->IsCorrect() ? DiscordCard::Mark::Correct : DiscordCard::Mark::Wrong);
	GET_SINGLE(SoundManager)->Play(m_picked->IsCorrect() ? "Select_Correct" : "Select_Wrong");
	m_timer = PICK_TIME;
	m_step = Step::PickReveal;
}

// 나머지도 모두 공개한다. 틀렸으면 진짜 정답이 어디 있었는지 초록으로 알려준다
// 시간 안에 못 고르면 고른 카드 없이 바로 다 뒤집는다 (정답이 아니니 틀린 것과 똑같이 총을 쏜다)
void DiscordIconPattern::TimeOver()
{
	m_picked = nullptr;
	for (DiscordCard* card : m_cards)
		card->SetMark(DiscordCard::Mark::None);
	RevealAll();
}

void DiscordIconPattern::RevealAll()
{
	constexpr float REVEAL_TIME = 1.3f;

	for (DiscordCard* card : m_cards)
	{
		card->SetCovered(false);
		if (card != m_picked && card->IsCorrect())
			card->SetMark(DiscordCard::Mark::Answer);
	}
	m_timer = REVEAL_TIME;
	m_step = Step::RevealAll;
}

void DiscordIconPattern::EndReveal()
{
	bool correct = m_picked != nullptr && m_picked->IsCorrect();
	ClearCards();
	if (correct)
	{
		Return();
		return;
	}
	// 아이콘을 놓고 그 자리에서 총 모양 손이 된다
	m_hand->SetGrabIcon(nullptr);
	m_hand->SetAnim(HandAnim::Gun);
	m_aimPos = m_hand->GetPos();
	m_count = 0;
	StartAim();
}

void DiscordIconPattern::StartAim()
{
	m_timer = SHOT_INTERVAL - AFTER_SHOT_TIME; // 플레이어를 따라 조준하는 시간 (마지막 LOCK_TIME은 고정)
	m_step = Step::Aim;
}

// 제자리에서 플레이어를 따라 조준하다가 마지막 LOCK_TIME 동안은 방향을 고정한다 (조준선이 깜빡이면 피할 때)
void DiscordIconPattern::Aim()
{
	if (m_timer > LOCK_TIME)
	{
		FacePlayer();
		m_aimDir = (m_player->GetPos() - GetMuzzlePos()).Normalized();
	}
	if (Tick())
		Fire();
}

// 총 손이 플레이어를 바라보게 한다. 플레이어가 있는 쪽으로 좌우를 맞추고(엄지가 늘 위), 남은 각도만큼 기울인다
// 왼손 총은 원래 오른쪽, 오른손 총은 원래 왼쪽을 가리킨다
void DiscordIconPattern::FacePlayer()
{
	constexpr float DEAD_ZONE = 30.f; // 플레이어가 바로 아래에 있을 때 손이 매 프레임 뒤집히지 않게

	Vec2 toPlayer = m_player->GetPos() - m_hand->GetPos();
	if (std::abs(toPlayer.x) > DEAD_ZONE)
		m_facing = toPlayer.x > 0.f ? 1.f : -1.f;
	float baseFacing = m_hand->IsRight() ? -1.f : 1.f;
	m_hand->SetFlip(m_facing != baseFacing);

	// 오른쪽을 볼 때는 0도, 왼쪽을 볼 때는 180도를 기준으로 플레이어까지 남은 각도
	float deg = std::atan2(toPlayer.y, toPlayer.x) * (180.f / PI);
	if (m_facing < 0.f)
		deg -= 180.f;
	if (deg < -180.f)
		deg += 360.f;
	m_hand->SetAngle(deg);
}

// 탕! 총알을 쏘고 반동으로 손이 살짝 뒤로 튀었다가 제자리로 돌아온다
void DiscordIconPattern::Fire()
{
	constexpr float BULLET_SPEED = 5000.f;
	constexpr float RECOIL = 25.f;
	constexpr float RECOIL_TIME = 0.12f;
	constexpr float SHAKE_TIME = 0.12f;
	constexpr float SHAKE_POWER = 6.f;

	DiscordBullet* bullet = m_scene->AddObject<DiscordBullet>(Layer::EnemyBullet);
	int texture = PickExceptLast(DiscordBullet::TEXTURE_COUNT, m_lastBullet); // 바로 전에 쏜 메시지는 빼고 고른다
	bullet->Setup(texture, GetMuzzlePos(), m_aimDir * BULLET_SPEED, GetFloorY());
	m_bullets.push_back(bullet);

	m_hand->SetPos(m_aimPos - m_aimDir * RECOIL);
	m_hand->MoveTo(m_aimPos, RECOIL_TIME);
	GET_SINGLE(Core)->ShakeScreen(SHAKE_TIME, SHAKE_POWER);

	++m_count;
	m_timer = AFTER_SHOT_TIME;
	m_step = Step::AfterShot;
}

// 총 손 이미지에서 검지 끝 위치 (이미지 크기 비율). 손이 기운 만큼 같이 돌린다
Vec2 DiscordIconPattern::GetMuzzlePos() const
{
	constexpr float MUZZLE_X_RATIO = 0.36f;
	constexpr float MUZZLE_Y_RATIO = -0.08f;

	Vec2 size = m_hand->GetSize();
	Vec2 offset = { size.x * MUZZLE_X_RATIO * m_facing, size.y * MUZZLE_Y_RATIO };
	return m_hand->GetPos() + offset.Rotated(DegToRad(m_hand->GetAngle()));
}

// 플레이어가 서는 바닥 (작업 표시줄 위)
float DiscordIconPattern::GetFloorY() const
{
	return WINDOW_HEIGHT - GET_SINGLE(COMManager)->GetABMHeight();
}

// 조준선: 총구에서 총알이 박힐 바닥까지 점선을 긋는다. 고정되면 빨갛게 깜빡인다
void DiscordIconPattern::Render(HDC hdc)
{
	constexpr float DOT_GAP = 22.f;
	constexpr float DOT_SIZE = 6.f;
	constexpr float BLINK_SPEED = 20.f;
	constexpr BYTE AIM_ALPHA = 140;

	if (m_step == Step::Choose)
	{
		RenderChooseTimer(hdc);
		return;
	}
	if (m_step != Step::Aim)
		return;

	bool locked = m_timer <= LOCK_TIME;
	if (locked && std::sin(m_timer * BLINK_SPEED) < 0.f)
		return; // 깜빡일 때 꺼지는 순간
	COLORREF color = locked ? RGB(255, 40, 40) : RGB(255, 150, 150);
	BYTE alpha = locked ? 255 : AIM_ALPHA;

	if (m_aimDir.LengthSquared() < 0.5f)
		return; // 방향이 없으면 점이 한 자리에서 끝없이 찍힌다

	// 화면 밖으로 나가거나 바닥에 닿으면 멈춘다 (위로 겨눠도 끝난다)
	float floorY = GetFloorY();
	Vec2 dot = GetMuzzlePos();
	while (dot.y < floorY && dot.y > 0.f && dot.x > 0.f && dot.x < WINDOW_WIDTH)
	{
		Utils::DrawAlpha(hdc, dot, { DOT_SIZE, DOT_SIZE }, color, alpha);
		dot += m_aimDir * DOT_GAP;
	}
}

// 카드는 씬이 지우고, 여기서는 들고 있던 주소만 비운다
void DiscordIconPattern::ClearCards()
{
	for (DiscordCard*& card : m_cards)
	{
		card->Destroy();
		card = nullptr;
	}
	m_picked = nullptr;
}

void DiscordIconPattern::ClearBullets()
{
	for (DiscordBullet* bullet : m_bullets)
		bullet->Destroy();
	m_bullets.clear();
}

void DiscordIconPattern::Return()
{
	constexpr float RETURN_TIME = 0.8f;
	m_hand->SetGrabIcon(nullptr); // 아이콘을 놓는다
	m_hand->SetFlip(false);
	m_hand->SetAngle(0.f); // 총 쏠 때 기울인 손을 바로 세운다
	m_hand->SetAnim(HandAnim::Idle);
	m_hand->MoveHome(RETURN_TIME);
	m_step = Step::Return;
}

// 0 ~ count-1 중에서 하나를 고르는데, 바로 전에 고른 것(last)은 뺀다
int DiscordIconPattern::PickExceptLast(int count, int& last)
{
	int index = std::rand() % count;
	if (last >= 0)
	{
		index = std::rand() % (count - 1);
		if (index >= last)
			++index;
	}
	last = index;
	return index;
}

// 고르는 동안 카드 아래에 남은 시간 막대 (구글 검색 패턴처럼 양쪽에서 줄어든다)
void DiscordIconPattern::RenderChooseTimer(HDC hdc)
{
	constexpr float BAR_GAP = 20.f;  // 카드 아래 여백
	constexpr float BAR_H = 6.f;
	constexpr COLORREF BAR_COLOR = RGB(88, 101, 242); // 디스코드 색
	constexpr BYTE BAR_ALPHA = 255;

	if (m_cards[0] == nullptr)
		return;
	Vec2 cardSize = m_cards[0]->GetSize();
	float width = m_slots[COLUMN_COUNT - 1].x - m_slots[0].x + cardSize.x; // 카드 묶음 너비
	float y = m_slots[CARD_COUNT - 1].y + cardSize.y / 2.f + BAR_GAP;
	float remain = std::clamp(m_timer / CHOOSE_TIME, 0.f, 1.f);
	Utils::DrawAlpha(hdc, { WINDOW_WIDTH * 0.5f, y }, { width * remain, BAR_H }, BAR_COLOR, BAR_ALPHA);
}
