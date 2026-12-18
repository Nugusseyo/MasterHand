#include "pch.h"
#include "Core.h"
#include "SceneManager.h"
#include "ResourceManager.h"
#include "CollisionManager.h"
#include "SoundManager.h"
#include "COMManager.h"
#include "AlarmManager.h"
void Core::MainUpdate()
{
	Time::Update();
	Input::Update();
	// 게임 로직
	GET_SINGLE(SceneManager)->Update();
	UpdateShake(); //셰이크
	UpdateGlitch();
	// 물리: 쌓인 시간만큼 1/60초씩(흔한 물리들이 기본값 60)
	m_physicsAccum += fDT;                            
	while (m_physicsAccum >= FIXED_DT)
	{
		// 힘 -> 속도 -> 위치 (이걸 적분한다고 한다)
		GET_SINGLE(SceneManager)->FixedUpdate(FIXED_DT);
		// 겹침 -> 밀어내기(Resolve) -> Enter/Stay/Exit
		GET_SINGLE(CollisionManager)->Update();            
		m_physicsAccum -= FIXED_DT;
	}
	// 지연이벤트 처리
	GET_SINGLE(SceneManager)->Flush();
	// 위에서 요청한 Sound요청 밑에서 받아주기
	GET_SINGLE(SoundManager)->Update();
}
bool Core::Init(HWND hWnd)
{
	//float f;
	//int* a = (int*)&f;

	// 각종 매니저라던가
	// 세팅값
	// input
	// delta time
	m_hWnd = hWnd;
	m_hDC = ::GetDC(m_hWnd);
	::SetStretchBltMode(m_hDC, COLORONCOLOR);

	Time::Init();
	std::srand((unsigned)time(nullptr));
	GET_SINGLE(AlarmManager)->Init(m_hWnd);
	GET_SINGLE(COMManager)->Init();
	GET_SINGLE(ResourceManager)->Init();
	GET_SINGLE(SoundManager)->Init();
	GET_SINGLE(SceneManager)->Init();
	CreateBackBuffer();
	return true;
}
void Core::CleanUp()
{
	//m_gameScene.Release();
	GET_SINGLE(SceneManager)->Release();
	GET_SINGLE(SoundManager)->Release();
	GET_SINGLE(ResourceManager)->Release();
	ReleaseBackBuffer();
	::ReleaseDC(m_hSubWnd, m_hSubDC);
	::ReleaseDC(m_hWnd, m_hDC);
	GET_SINGLE(COMManager)->Release();
	GET_SINGLE(AlarmManager)->Release();
}


void Core::ReleaseBackBuffer()
{
	::DeleteDC(m_hAlphaDC);
	::DeleteObject(m_hAlphaBit);

	::DeleteDC(m_hTempDC);
	::DeleteObject(m_hTempBit);

	::DeleteDC(m_hBackDC);
	::DeleteObject(m_hBackBit);
}
void Core::CreateBackBuffer()
{
	m_hBackBit = ::CreateCompatibleBitmap(m_hDC, WINDOW_WIDTH, WINDOW_HEIGHT);
	m_hBackDC = ::CreateCompatibleDC(m_hDC);
	::SelectObject(m_hBackDC, m_hBackBit);

	m_hTempBit = ::CreateCompatibleBitmap(m_hDC, WINDOW_WIDTH, WINDOW_HEIGHT);
	m_hTempDC = ::CreateCompatibleDC(m_hDC);
	m_hOldTempBit = (HBITMAP)::SelectObject(m_hTempDC, m_hTempBit);

	m_hAlphaBit = ::CreateCompatibleBitmap(m_hDC, 1, 1);
	m_hAlphaDC = ::CreateCompatibleDC(m_hDC);
	m_hOldAlphaBit = (HBITMAP)::SelectObject(m_hAlphaDC, m_hAlphaBit);


	//// 멀티 윈도우 버전
	//m_hBackBit = ::CreateCompatibleBitmap(m_hDC, WINDOW_WIDTH + MAIN_OFFSET, WINDOW_HEIGHT);
	//m_hBackDC = ::CreateCompatibleDC(m_hDC);
	//::SelectObject(m_hBackDC, m_hBackBit);
	//::SetViewportOrgEx(m_hBackDC, MAIN_OFFSET, 0, nullptr);
}

void Core::MainRender()
{
	//::SetWindowPos();
	//::MoveWindow();
	{
		GDISelector magentaBrush(m_hBackDC, BrushType::Pink);
		::PatBlt(m_hBackDC, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, PATCOPY); // 값 채울때
	}
	::SetViewportOrgEx(m_hBackDC, m_shakeOffset.x, m_shakeOffset.y, nullptr);
	GET_SINGLE(SceneManager)->Render(m_hBackDC);
	::SetViewportOrgEx(m_hBackDC, 0, 0, nullptr);
	RenderGlitch();
	//::BitBlt(m_hDC, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, m_hBackDC, 0, 0, SRCCOPY);
	::StretchBlt(m_hDC, 0, 0, WINDOW_WIDTH * SCALE, WINDOW_HEIGHT * SCALE,
				m_hBackDC, 0, 0, WINDOW_WIDTH,WINDOW_HEIGHT, SRCCOPY);
	
	//::PatBlt(m_hBackDC, -MAIN_OFFSET, 0, WINDOW_WIDTH + MAIN_OFFSET, WINDOW_HEIGHT, WHITENESS); // 값 채울때
	//GET_SINGLE(SceneManager)->Render(m_hBackDC);
	//::BitBlt(m_hDC, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, m_hBackDC, 0, 0, SRCCOPY);
	//::BitBlt(m_hSubDC , 0, 0, SUB_WIDTH, WINDOW_HEIGHT, m_hBackDC, -MAIN_OFFSET, 0, SRCCOPY);

	//::Patblt(); // 색칠할때
	//::Bitblt(); // 그냥 옮길때
	//::TransparentBlt(); // 색 뺄떄 + 누끼
	//::StretchBlt(); // 확대 축소, 반전(flip)
	//::PlgBlt(); // 회전 + 마스크
	//::AlphaBlend(); // 알파값 조절할때
}






void Core::GameLoop()
{
	MainUpdate();
	//
	MainRender();	
}

void Core::DestroyFakeWindow()
{
	HWND fake = m_hFakeWnd;
	m_hFakeWnd = nullptr;
	if (fake)
		::DestroyWindow(fake);
}

RECT Core::GetFakeClientRect()
{
	RECT rt = {};
	if (m_hFakeWnd)
	{
		::GetClientRect(m_hFakeWnd, &rt);
		::MapWindowPoints(m_hFakeWnd, nullptr, (POINT*)&rt, 2);
	}
	return rt;
}

void Core::ShakeScreen(float duration, float power)
{
	if (m_shakeTime <= 0.f && m_hFakeWnd)
	{
		RECT rt = {};
		::GetWindowRect(m_hFakeWnd, &rt);
		m_fakeOrigin = { rt.left, rt.top };
	}
	m_shakeTime = duration;
	m_shakePower = power;
}

void Core::UpdateShake()
{
	if (m_shakeTime <= 0.f)
		return;

	m_shakeTime -= Time::GetUnscaledDT();
	if (m_shakeTime > 0.f)
	{
		int power = (int)m_shakePower;
		m_shakeOffset.x = std::rand() % (power * 2 + 1) - power;
		m_shakeOffset.y = std::rand() % (power * 2 + 1) - power;
	}
	else
	{
		m_shakeOffset = {};
	}

	if (m_hFakeWnd)
		::SetWindowPos(m_hFakeWnd, nullptr,
			m_fakeOrigin.x + m_shakeOffset.x, m_fakeOrigin.y + m_shakeOffset.y, 0, 0,
			SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

void Core::GlitchScreen(float duration)
{
	m_glitchTime = duration;
	m_glitchTimer = 0.f;
	m_glitchOn = false;
}

void Core::UpdateGlitch()
{
	if (m_glitchTime <= 0.f)
		return;

	float dt = Time::GetUnscaledDT();
	m_glitchTime -= dt;
	m_glitchTimer -= dt;
	if (m_glitchTimer > 0.f)
		return;

	m_glitchOn = !m_glitchOn;
	if (m_glitchOn)
	{
		m_glitchTimer = GLITCH_BURST_TIME;
		MakeGlitchBars();
	}
	else
	{
		float rate = std::rand() / (float)RAND_MAX;
		m_glitchTimer = GLITCH_PAUSE_MIN + (GLITCH_PAUSE_MAX - GLITCH_PAUSE_MIN) * rate;
	}
}

void Core::MakeGlitchBars()
{
	m_glitchBars.clear();
	int clusterCount = 1 + std::rand() % GLITCH_MAX_CLUSTER;
	for (int c = 0; c < clusterCount; ++c)
	{
		int centerX = std::rand() % WINDOW_WIDTH;
		int centerY = std::rand() % WINDOW_HEIGHT;
		int barCount = GLITCH_MIN_BAR + std::rand() % (GLITCH_MAX_BAR - GLITCH_MIN_BAR + 1);
		for (int i = 0; i < barCount; ++i)
		{
			int x = centerX + std::rand() % (GLITCH_SPREAD_X * 2 + 1) - GLITCH_SPREAD_X;
			int y = centerY + std::rand() % (GLITCH_SPREAD_Y * 2 + 1) - GLITCH_SPREAD_Y;
			int w = GLITCH_MIN_W + std::rand() % (GLITCH_MAX_W - GLITCH_MIN_W + 1);
			int h = GLITCH_MIN_H + std::rand() % (GLITCH_MAX_H - GLITCH_MIN_H + 1);
			BrushType core = GLITCH_CORE_BRUSHES[std::rand() % std::size(GLITCH_CORE_BRUSHES)];
			m_glitchBars.push_back({ { x, y, x + w, y + h }, core });
		}
	}
}

void Core::RenderGlitch()
{
	if (m_glitchTime <= 0.f || !m_glitchOn)
		return;

	for (const GlitchBar& bar : m_glitchBars)
	{
		int x = bar.rect.left;
		int y = bar.rect.top;
		int w = bar.rect.right - bar.rect.left;
		int h = bar.rect.bottom - bar.rect.top;
		{
			GDISelector red(m_hBackDC, BrushType::GlitchRed);
			::PatBlt(m_hBackDC, x - GLITCH_SPLIT, y, w, h, PATCOPY);
		}
		{
			GDISelector cyan(m_hBackDC, BrushType::GlitchCyan);
			::PatBlt(m_hBackDC, x + GLITCH_SPLIT, y, w, h, PATCOPY);
		}
		GDISelector core(m_hBackDC, bar.core);
		::PatBlt(m_hBackDC, x, y, w, h, PATCOPY);
	}
}

void Core::SetBusyCursor(bool busy)
{
	HCURSOR cursor = ::LoadCursor(nullptr, 
		busy 
		? IDC_WAIT 
		: IDC_ARROW);
	::SetClassLongPtr(m_hWnd, GCLP_HCURSOR, (LONG_PTR)cursor);
	::SetCursor(cursor);
}
