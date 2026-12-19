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

constexpr int COLUMN_COUNT = 2;
constexpr int SWAP_COUNT = 12;
constexpr float SHUFFLE_PAUSE = 0.06f;
constexpr float LOCK_TIME = 0.3f;
constexpr float SHOT_INTERVAL = 2.f;
constexpr float AFTER_SHOT_TIME = 0.5f;
constexpr float CHOOSE_TIME = 3.f;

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
	constexpr float COVER_TIME = 0.6f;
	constexpr int SHOT_COUNT = 4;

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
		ClearBullets();
		Finish();
		break;
	}
}

bool DiscordIconPattern::Tick()
{
	m_timer -= fDT;
	return m_timer <= 0.f;
}

void DiscordIconPattern::Grab()
{
	constexpr float SHOW_TIME = 1.8f;

	if (!UpdateGrab())
		return;
	SpawnCards();
	m_anchor = m_hand->GetPos();
	m_timer = SHOW_TIME;
	m_step = Step::Show;
}

void DiscordIconPattern::SpawnCards()
{
	constexpr float GAP = 24.f;
	constexpr float CENTER_Y_RATIO = 0.55f;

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

void DiscordIconPattern::StartShuffle()
{
	constexpr float SLOW_MOVE_TIME = 0.3f;
	constexpr float FAST_MOVE_TIME = 0.2f;

	Formation formation = (Formation)PickExceptLast((int)Formation::END, m_lastFormation);
	int dest[CARD_COUNT] = {};
	for (int i = 0; i < CARD_COUNT; ++i)
		dest[i] = GetDest(formation, i);

	bool cross = true;
	for (int i = 0; i < CARD_COUNT; ++i)
		cross = cross && dest[dest[i]] == i;

	float t = (float)m_count / (SWAP_COUNT - 1);
	m_moveTime = SLOW_MOVE_TIME + (FAST_MOVE_TIME - SLOW_MOVE_TIME) * t;

	DiscordCard* moved[CARD_COUNT] = {};
	for (int i = 0; i < CARD_COUNT; ++i)
	{
		int to = dest[i];
		int depth = 0;
		if (cross)
			depth = to > i ? 1 : -1;
		m_cards[i]->MoveTo(m_slots[to], m_moveTime, depth);
		moved[to] = m_cards[i];
	}
	for (int i = 0; i < CARD_COUNT; ++i)
		m_cards[i] = moved[i];
	m_timer = m_moveTime + SHUFFLE_PAUSE;
}

int DiscordIconPattern::GetDest(Formation formation, int slot)
{
	constexpr int BLOCK_ROWS = 2;

	int rowCount = CARD_COUNT / COLUMN_COUNT;
	int row = slot / COLUMN_COUNT;
	int col = slot % COLUMN_COUNT;
	switch (formation)
	{
	case Formation::RingCW:
		return StepRing(row, col, rowCount, 1);
	case Formation::RingCCW:
		return StepRing(row, col, rowCount, -1);
	case Formation::BlockCW:
	case Formation::BlockCCW:
	{
		int block = row / BLOCK_ROWS;
		bool clockwise = (block == 0) == (formation == Formation::BlockCW);
		int local = StepRing(row % BLOCK_ROWS, col, BLOCK_ROWS, clockwise ? 1 : -1);
		return local + block * BLOCK_ROWS * COLUMN_COUNT;
	}
	case Formation::SwapColumn:
		return row * COLUMN_COUNT + (COLUMN_COUNT - 1 - col);
	case Formation::SwapRow:
		return (row % 2 == 0 ? row + 1 : row - 1) * COLUMN_COUNT + col;
	}
	return slot;
}

int DiscordIconPattern::StepRing(int row, int col, int rowCount, int dir)
{
	int length = rowCount * COLUMN_COUNT;
	int order = (col == COLUMN_COUNT - 1) ? row : length - 1 - row;
	order = (order + dir + length) % length;
	if (order < rowCount)
		return order * COLUMN_COUNT + (COLUMN_COUNT - 1);
	return (length - 1 - order) * COLUMN_COUNT;
}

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

void DiscordIconPattern::Choose()
{
	constexpr float PICK_TIME = 0.7f;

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

	m_picked = hovered;
	m_picked->SetCovered(false);
	m_picked->SetMark(m_picked->IsCorrect() ? DiscordCard::Mark::Correct : DiscordCard::Mark::Wrong);
	GET_SINGLE(SoundManager)->Play(m_picked->IsCorrect() ? "Select_Correct" : "Select_Wrong");
	m_timer = PICK_TIME;
	m_step = Step::PickReveal;
}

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
	m_hand->SetGrabIcon(nullptr);
	m_hand->SetAnim(HandAnim::Gun);
	m_aimPos = m_hand->GetPos();
	m_count = 0;
	StartAim();
}

void DiscordIconPattern::StartAim()
{
	m_timer = SHOT_INTERVAL - AFTER_SHOT_TIME;
	m_step = Step::Aim;
}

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

void DiscordIconPattern::FacePlayer()
{
	constexpr float DEAD_ZONE = 30.f;

	Vec2 toPlayer = m_player->GetPos() - m_hand->GetPos();
	if (std::abs(toPlayer.x) > DEAD_ZONE)
		m_facing = toPlayer.x > 0.f ? 1.f : -1.f;
	float baseFacing = m_hand->IsRight() ? -1.f : 1.f;
	m_hand->SetFlip(m_facing != baseFacing);

	Vec2 aim = (m_facing < 0.f) ? -toPlayer : toPlayer;
	m_hand->SetAngle(RadToDeg(aim.Angle()));
}

void DiscordIconPattern::Fire()
{
	constexpr float BULLET_SPEED = 3000.f;
	constexpr float RECOIL = 25.f;
	constexpr float RECOIL_TIME = 0.12f;
	constexpr float SHAKE_TIME = 0.12f;
	constexpr float SHAKE_POWER = 6.f;

	DiscordBullet* bullet = m_scene->AddObject<DiscordBullet>(Layer::EnemyBullet);
	int texture = PickExceptLast(DiscordBullet::TEXTURE_COUNT, m_lastBullet);
	bullet->Setup(texture, GetMuzzlePos(), m_aimDir * BULLET_SPEED, GET_SINGLE(COMManager)->GetFloorY());
	m_bullets.push_back(bullet);

	m_hand->SetPos(m_aimPos - m_aimDir * RECOIL);
	m_hand->MoveTo(m_aimPos, RECOIL_TIME);
	GET_SINGLE(Core)->ShakeScreen(SHAKE_TIME, SHAKE_POWER);

	++m_count;
	m_timer = AFTER_SHOT_TIME;
	m_step = Step::AfterShot;
}

Vec2 DiscordIconPattern::GetMuzzlePos() const
{
	constexpr float MUZZLE_X_RATIO = 0.36f;
	constexpr float MUZZLE_Y_RATIO = -0.08f;

	Vec2 size = m_hand->GetSize();
	Vec2 offset = { size.x * MUZZLE_X_RATIO * m_facing, size.y * MUZZLE_Y_RATIO };
	return m_hand->GetPos() + offset.Rotated(DegToRad(m_hand->GetAngle()));
}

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
		return;
	COLORREF color = locked ? RGB(255, 40, 40) : RGB(255, 150, 150);
	BYTE alpha = locked ? 255 : AIM_ALPHA;

	if (m_aimDir.LengthSquared() < 0.5f)
		return;

	float floorY = GET_SINGLE(COMManager)->GetFloorY();
	Vec2 dot = GetMuzzlePos();
	while (dot.y < floorY && dot.y > 0.f && dot.x > 0.f && dot.x < WINDOW_WIDTH)
	{
		Utils::DrawAlpha(hdc, dot, { DOT_SIZE, DOT_SIZE }, color, alpha);
		dot += m_aimDir * DOT_GAP;
	}
}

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
	m_hand->SetGrabIcon(nullptr);
	m_hand->SetFlip(false);
	m_hand->SetAngle(0.f);
	m_hand->SetAnim(HandAnim::Idle);
	m_hand->MoveHome(RETURN_TIME);
	m_step = Step::Return;
}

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

void DiscordIconPattern::RenderChooseTimer(HDC hdc)
{
	constexpr float BAR_GAP = 20.f;
	constexpr float BAR_H = 6.f;
	constexpr COLORREF BAR_COLOR = RGB(88, 101, 242);
	constexpr BYTE BAR_ALPHA = 255;

	if (m_cards[0] == nullptr)
		return;
	Vec2 cardSize = m_cards[0]->GetSize();
	float width = m_slots[COLUMN_COUNT - 1].x - m_slots[0].x + cardSize.x;
	float y = m_slots[CARD_COUNT - 1].y + cardSize.y / 2.f + BAR_GAP;
	float remain = std::clamp(m_timer / CHOOSE_TIME, 0.f, 1.f);
	Utils::DrawAlpha(hdc, { WINDOW_WIDTH * 0.5f, y }, { width * remain, BAR_H }, BAR_COLOR, BAR_ALPHA);
}
