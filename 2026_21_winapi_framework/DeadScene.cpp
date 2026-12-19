#include "pch.h"
#include "DeadScene.h"
#include "SceneManager.h"
#include "ResourceManager.h"
#include "SoundManager.h"
#include "GDISelector.h"

void DeadScene::Init()
{
	GET_SINGLE(SoundManager)->StopBGM();
	GET_SINGLE(SoundManager)->StopAllSFX();
	m_bsodTex = GET_SINGLE(ResourceManager)->GetTexture(L"BSOD");
	m_time = 0.f;
}

void DeadScene::OnUpdate()
{
	m_time += fDT;
	if (GET_KEYDOWN(Key::ENTER))
		GET_SINGLE(SceneManager)->LoadScene(L"Game");
	if (GET_KEYDOWN(Key::ESC))
		::PostQuitMessage(0);
}

void DeadScene::OnRender(HDC hdc)
{
	Vec2 screen = { (float)WINDOW_WIDTH, (float)WINDOW_HEIGHT };
	Utils::DrawTexture(hdc, m_bsodTex, screen / 2.f, screen);
	if (m_time < GUIDE_DELAY)
		return;

	GDISelector font(hdc, FontType::Dead);
	float lineH = screen.y * LINE_GAP_RATIO;
	Vec2 lineSize = { screen.x, lineH };
	Vec2 pos = { screen.x / 2.f, screen.y * GUIDE_Y_RATIO };
	Utils::DrawTextColorBox(hdc, pos, lineSize, L"Enter를 눌러 재시작", GUIDE_COLOR);
	pos.y += lineH;
	Utils::DrawTextColorBox(hdc, pos, lineSize, L"ESC를 눌러 게임 종료", GUIDE_COLOR);
}
