#include "pch.h"
#include "TitleScene.h"
#include "SceneManager.h"
#include "ResourceManager.h"
#include "Texture.h"
#include "GDISelector.h"
#include "Core.h"

void TitleScene::Init()
{
	m_time = 0.f;
	RECT rt = GET_SINGLE(Core)->GetFakeClientRect();
	m_areaLT = { rt.left, rt.top };
	m_areaSize = { rt.right - rt.left, rt.bottom - rt.top };
	if (m_areaSize.x <= 0.f)
	{
		UINT dpi = ::GetDpiForSystem();
		m_areaSize = { ::MulDiv(FAKE_WIDTH, dpi, DESKTOP_DPI), ::MulDiv(FAKE_HEIGHT, dpi, DESKTOP_DPI) };
		m_areaLT = { (WINDOW_WIDTH - m_areaSize.x) / 2.f, (WINDOW_HEIGHT - m_areaSize.y) / 2.f };
	}

	m_posterTex = GET_SINGLE(ResourceManager)->GetTexture(L"Title_Poster");
	if (m_posterTex == nullptr)
		return;
	Vec2 texSize = { m_posterTex->GetWidth(), m_posterTex->GetHeight() };
	float scale = std::min(m_areaSize.x * POSTER_W / texSize.x, m_areaSize.y * POSTER_H / texSize.y);
	m_posterSize = texSize * scale;
	m_posterPos = ToArea(POSTER_X, POSTER_Y);
}

void TitleScene::OnUpdate()
{
	m_time += fDT;
	if (GET_KEYDOWN(Key::ENTER))
		GET_SINGLE(SceneManager)->LoadScene(L"Game");
	if (GET_KEYDOWN(Key::ESC))
		::PostQuitMessage(0);
	if (GET_KEYDOWN(Key::D))
		GET_SINGLE(SceneManager)->LoadScene(L"Draw");
	if (GET_KEYDOWN(Key::F))
		GET_SINGLE(SceneManager)->LoadScene(L"MasterHandTest");
}

void TitleScene::OnRender(HDC hdc)
{
	::PatBlt(hdc, (int)m_areaLT.x, (int)m_areaLT.y, (int)m_areaSize.x, (int)m_areaSize.y, WHITENESS);
	Utils::DrawTexture(hdc, m_posterTex, m_posterPos, m_posterSize);
	DrawLogo(hdc);

	GDISelector font(hdc, FontType::TitleMenu);
	Utils::DrawTextColorBox(hdc, ToArea(START_X, START_Y), { m_areaSize.x * START_W, m_areaSize.y * START_H },
		L"Enter를 눌러 시작", MENU_COLOR);
	Utils::DrawTextColorBox(hdc, ToArea(EXIT_X, EXIT_Y), { m_areaSize.x * EXIT_W, m_areaSize.y * EXIT_H },
		L"ESC - 나가기", MENU_COLOR);
}

void TitleScene::DrawLogo(HDC hdc)
{
	constexpr int SIZE_STEPS = (int)FontType::TitleLogoLast - (int)FontType::TitleLogo;

	float phase = std::fmod(m_time, PULSE_TIME) / PULSE_TIME;
	float grow = 1.f - std::abs(phase * 2.f - 1.f);
	int step = (int)(grow * SIZE_STEPS + 0.5f);
	COLORREF color = RAINBOW[(int)(m_time / COLOR_INTERVAL) % RAINBOW_COUNT];

	GDISelector font(hdc, (FontType)((int)FontType::TitleLogo + step));
	Utils::DrawTextColorBox(hdc, ToArea(LOGO_X, LOGO_Y), { m_areaSize.x * LOGO_W, m_areaSize.y * LOGO_H },
		L"그려그려", color);
}

Vec2 TitleScene::ToArea(float x, float y) const
{
	return { m_areaLT.x + m_areaSize.x * x, m_areaLT.y + m_areaSize.y * y };
}
