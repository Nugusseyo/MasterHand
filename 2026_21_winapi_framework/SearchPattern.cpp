#include "pch.h"
#include "SearchPattern.h"
#include "Scene.h"
#include "BouncyBall.h"
#include "DinoObstacle.h"
#include "MasterHand.h"
#include "ResourceManager.h"
#include "COMManager.h"
#include "Texture.h"
#include "GDISelector.h"
#include "SoundManager.h"

SearchPattern::SearchPattern()
{
	m_barTex = GET_SINGLE(ResourceManager)->GetTexture(L"Google_SearchBar");
	int count = (int)GET_SINGLE(COMManager)->GetIconData().size();
	for (int i = 0; i < count; ++i)
	{
		if (!IsIconCovered(i))
			m_candidates.push_back(i);
	}
}

void SearchPattern::OnStart()
{
	m_floorY = WINDOW_HEIGHT - GET_SINGLE(COMManager)->GetABMHeight();
	m_step = Step::Typing;
	m_stepTime = 0.f;
	m_typedCount = 0;
	m_ball = nullptr;
	m_success = false;
	m_spawnTimer = 0.f;
	PickIcon();
	GET_SINGLE(SoundManager)->Play("Chrome_Typing");
}

void SearchPattern::PickIcon()
{
	if (m_candidates.empty())
	{
		int index = std::rand() % COMManager::FALLBACK_ICON_COUNT;
		m_name = COMManager::FALLBACK_KEYWORDS[index];
		m_iconTex = GET_SINGLE(ResourceManager)->GetTexture(COMManager::FALLBACK_ICONS[index]);
		m_iconIndex = -1;
		return;
	}
	m_iconIndex = m_candidates[std::rand() % (int)m_candidates.size()];
	m_name = GET_SINGLE(COMManager)->GetIconData()[m_iconIndex].name;
	m_iconTex = GET_SINGLE(ResourceManager)->GetTexture(L"Icon_" + std::to_wstring(m_iconIndex));
}

void SearchPattern::OnUpdate()
{
	m_stepTime += fDT;
	switch (m_step)
	{
	case Step::Typing:
		UpdateTyping();
		break;
	case Step::Choose:
		UpdateChoose();
		break;
	case Step::Throw:
		UpdateThrow();
		break;
	}
}

void SearchPattern::UpdateTyping()
{
	int nameLength = (int)m_name.length();
	m_typedCount = std::min((int)(m_stepTime / TYPE_INTERVAL), nameLength);
	if (m_stepTime < nameLength * TYPE_INTERVAL + RESULT_DELAY)
		return;
	m_step = Step::Choose;
	m_stepTime = 0.f;
}

void SearchPattern::UpdateChoose()
{
	if (m_iconIndex < 0)
	{
		Throw(false);
		return;
	}
	if (GET_KEYDOWN(Key::LBUTTON) && IsMouseOnDesktopIcon())
	{
		Throw(true);
		return;
	}
	if (m_stepTime >= CLICK_TIME)
		Throw(false);
}

bool SearchPattern::IsMouseOnDesktopIcon() const
{
	IconData& icon = GET_SINGLE(COMManager)->GetIconData()[m_iconIndex];
	Vec2 mouse = Input::GetMousePos();
	float w = (float)m_iconTex->GetWidth();
	float h = (float)m_iconTex->GetHeight();
	float left = icon.point.x - w * CLICK_MARGIN_RATIO;
	float top = icon.point.y - h * CLICK_MARGIN_RATIO;
	float right = icon.point.x + w * (1.f + CLICK_MARGIN_RATIO);
	float bottom = icon.point.y + h * (1.f + CLICK_MARGIN_RATIO);
	return mouse.x >= left && mouse.x < right
		&& mouse.y >= top && mouse.y < bottom;
}

bool SearchPattern::IsIconCovered(int index) const
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Icon_" + std::to_wstring(index));
	if (tex == nullptr)
		return true;
	IconData& icon = GET_SINGLE(COMManager)->GetIconData()[index];
	RECT iconRect = { icon.point.x, icon.point.y, icon.point.x + tex->GetWidth(), icon.point.y + tex->GetHeight() };

	Vec2 barPos = { WINDOW_WIDTH / 2.f, WINDOW_HEIGHT * BAR_Y_RATIO };
	Vec2 barHalf = { m_barTex->GetWidth() / 2.f, m_barTex->GetHeight() / 2.f };
	RECT barRect = { (LONG)(barPos.x - barHalf.x), (LONG)(barPos.y - barHalf.y), (LONG)(barPos.x + barHalf.x), (LONG)(barPos.y + barHalf.y) };

	Vec2 hintPos = GetIconPos();
	float hintHalfW = std::max(ICON_SIZE, TIMER_W) / 2.f;
	float hintBottom = hintPos.y + ICON_SIZE / 2.f + TIMER_GAP + TIMER_H;
	RECT hintRect = { (LONG)(hintPos.x - hintHalfW), (LONG)(hintPos.y - ICON_SIZE / 2.f), (LONG)(hintPos.x + hintHalfW), (LONG)hintBottom };

	RECT overlap;
	return ::IntersectRect(&overlap, &iconRect, &barRect) || ::IntersectRect(&overlap, &iconRect, &hintRect);
}

void SearchPattern::Throw(bool success)
{
	GET_SINGLE(SoundManager)->Play(success ? "Select_Correct" : "Select_Wrong");
	m_success = success;
	m_step = Step::Throw;
	m_stepTime = 0.f;
	m_spawnTimer = 0.f;

	Vec2 from = m_hand->GetPos();
	Vec2 dir = (m_player->GetPos() - from).Normalized();
	if (dir.LengthSquared() == 0.f)
		dir = { 0.f, 1.f };
	m_ball = m_scene->AddObject<BouncyBall>(Layer::EnemyBullet);
	m_ball->Setup(from, dir, m_floorY);
}

void SearchPattern::UpdateThrow()
{
	if (m_ball->IsGone())
	{
		m_ball->Destroy();
		m_ball = nullptr;
		Finish();
		return;
	}
	if (m_success)
		return;
	m_spawnTimer -= fDT;
	if (m_spawnTimer > 0.f)
		return;
	m_spawnTimer = Utils::RandRange(SPAWN_MIN, SPAWN_MAX);
	SpawnObstacle();
}

void SearchPattern::SpawnObstacle()
{
	DinoType type = (DinoType)(std::rand() % (int)DinoType::END);
	DinoObstacle* obstacle = m_scene->AddObject<DinoObstacle>(Layer::EnemyBullet);
	obstacle->Setup(type, m_floorY, m_player->GetSize().y);
}

Vec2 SearchPattern::GetIconPos() const
{
	float barBottom = WINDOW_HEIGHT * BAR_Y_RATIO + m_barTex->GetHeight() / 2.f;
	return { WINDOW_WIDTH / 2.f, barBottom + ICON_GAP + ICON_SIZE / 2.f };
}

void SearchPattern::Render(HDC hdc)
{
	if (m_step == Step::Throw)
		return;
	Vec2 barSize = { (float)m_barTex->GetWidth(), (float)m_barTex->GetHeight() };
	Vec2 barPos = { WINDOW_WIDTH / 2.f, WINDOW_HEIGHT * BAR_Y_RATIO };
	Utils::DrawTexture(hdc, m_barTex, barPos, barSize);

	float barLeft = barPos.x - barSize.x / 2.f;
	if (m_typedCount > 0 || m_step == Step::Choose)
	{
		GDISelector brush(hdc, BrushType::SearchWhite);
		GDISelector pen(hdc, PenType::Hollow);
		Vec2 coverSize = { COVER_RIGHT - COVER_LEFT, barSize.y - COVER_MARGIN * 2.f };
		Utils::DrawRect(hdc, { barLeft + (COVER_LEFT + COVER_RIGHT) / 2.f, barPos.y }, coverSize);
	}
	{
		GDISelector font(hdc, FontType::Search);
		Vec2 textSize = { COVER_RIGHT - TEXT_LEFT, barSize.y };
		Utils::DrawTextColorBox(hdc, { barLeft + TEXT_LEFT + textSize.x / 2.f, barPos.y }, textSize,
			m_name.substr(0, m_typedCount), RGB(32, 33, 36), DT_LEFT | DT_VCENTER | DT_SINGLELINE);
	}
	if (m_step != Step::Choose)
		return;

	Vec2 iconPos = GetIconPos();
	Utils::DrawTexture(hdc, m_iconTex, iconPos, { ICON_SIZE, ICON_SIZE });
	float remain = std::max(0.f, 1.f - m_stepTime / CLICK_TIME);
	GDISelector brush(hdc, BrushType::SearchTimer);
	GDISelector pen(hdc, PenType::Hollow);
	float timerY = iconPos.y + ICON_SIZE / 2.f + TIMER_GAP;
	Utils::DrawRect(hdc, { iconPos.x, timerY }, { TIMER_W * remain, TIMER_H });
}
