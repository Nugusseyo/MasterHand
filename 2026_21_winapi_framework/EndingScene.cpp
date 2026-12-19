#include "pch.h"
#include "EndingScene.h"
#include "SceneManager.h"
#include "GDISelector.h"
#include "Core.h"

void EndingScene::Init()
{
	RECT rt = GET_SINGLE(Core)->GetFakeClientRect();
	m_areaLT = { rt.left, rt.top };
	m_areaSize = { rt.right - rt.left, rt.bottom - rt.top };
	if (m_areaSize.x <= 0.f)
	{
		UINT dpi = ::GetDpiForSystem();
		m_areaSize = { ::MulDiv(FAKE_WIDTH, dpi, DESKTOP_DPI), ::MulDiv(FAKE_HEIGHT, dpi, DESKTOP_DPI) };
		m_areaLT = { (WINDOW_WIDTH - m_areaSize.x) / 2.f, (WINDOW_HEIGHT - m_areaSize.y) / 2.f };
	}
}

void EndingScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::ENTER))
		GET_SINGLE(SceneManager)->LoadScene(L"Draw");
}

void EndingScene::OnRender(HDC hdc)
{
	::PatBlt(hdc, (int)m_areaLT.x, (int)m_areaLT.y, (int)m_areaSize.x, (int)m_areaSize.y, WHITENESS);
	GDISelector font(hdc, FontType::TitleMenu);
	Utils::DrawTextColorBox(hdc, m_areaLT + m_areaSize / 2.f, m_areaSize, L"플레이 해주셔서 감사합니다.", TEXT_COLOR);
}
