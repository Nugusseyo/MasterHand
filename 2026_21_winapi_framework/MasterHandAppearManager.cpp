#include "pch.h"
#include "MasterHandAppearManager.h"
#include "Scene.h"
#include "MasterHand.h"
#include "Core.h"
#include "ResourceManager.h"
#include <dwmapi.h>
#pragma comment(lib, "dwmapi.lib")

void MasterHandAppearManager::Appear(Scene* scene)
{
	if (m_used || scene == nullptr || GET_SINGLE(Core)->GetFakeHwnd() == nullptr)
		return;
	m_used = true;
	m_fakeRect = GET_SINGLE(Core)->GetFakeClientRect();
	SetCloseRect();
	m_hand = scene->AddObject<MasterHand>(Layer::Enemy);
	m_time = 0.f;
	m_prevTime = 0.f;

	float top = (float)m_fakeRect.top;
	float bottom = (float)m_fakeRect.bottom - 30;
	float halfH = m_hand->GetSize().y * 0.5f;
	float idleY = top + (bottom - top) * 0.5f;
	m_topY = top + (bottom - top) * 0.35f;
	m_highY = top + halfH;
	m_floorY = bottom - halfH;
	m_targetY = idleY;
	m_velocity = 0.f;
	m_hand->SetPos({ (m_fakeRect.left + m_fakeRect.right) * 0.5f, idleY });
}

void MasterHandAppearManager::Start()
{
	if (m_hand == nullptr || m_playing || m_time > 0.f)
		return;
	m_playing = true;
	m_hand->SetFist(true);
	MoveHand(m_topY, 0.30f);
}

void MasterHandAppearManager::Abort()
{
	if (m_playing)
	{
		GET_SINGLE(Core)->SetBusyCursor(false);
		if (HWND fake = GET_SINGLE(Core)->GetFakeHwnd())
			::SetWindowTextW(fake, TITLE_NAME);
	}
	m_hand = nullptr;
	m_playing = false;
}

void MasterHandAppearManager::Update()
{
	if (!m_playing || m_hand == nullptr)
		return;

	m_prevTime = m_time;
	m_time += fDT;

	if (IsMyTime(0.30f)) MoveHand(m_floorY, 0.07f);
	if (IsMyTime(0.37f)) Hit(0.15f, 8.f);
	if (IsMyTime(0.62f)) MoveHand(m_topY, 0.30f);
	if (IsMyTime(0.92f)) MoveHand(m_floorY, 0.07f);
	if (IsMyTime(0.99f)) Hit(0.15f, 8.f);
	if (IsMyTime(1.24f)) MoveHand(m_highY, 0.50f);
	if (IsMyTime(1.74f)) MoveHand(m_floorY, 0.07f);
	if (IsMyTime(1.81f)) Hit(0.25f, 16.f);

	if (IsMyTime(2.30f))
	{
		wstring title = wstring(TITLE_NAME) + L" (응답 없음)";
		::SetWindowTextW(GET_SINGLE(Core)->GetFakeHwnd(), title.c_str());
	}
	if (IsMyTime(3.50f))
		GET_SINGLE(Core)->SetBusyCursor(true);

	if (IsMyTime(7.30f)) MoveHand(m_highY, 0.50f);
	if (IsMyTime(7.80f)) MoveHand(m_floorY + 50, 0.07f);

	if (IsMyTime(7.87f))
	{
		Hit(0.25f, 16.f);
		GET_SINGLE(Core)->DestroyFakeWindow();
		GET_SINGLE(Core)->SetBusyCursor(false);
		m_playing = false;
	}

	float remain = m_targetY - m_hand->GetPos().y;
	if (remain * m_velocity > 0.f)
		m_hand->Translate({ 0.f, m_velocity * fDT });
}

void MasterHandAppearManager::Render(HDC hdc)
{
	HWND fake = GET_SINGLE(Core)->GetFakeHwnd();
	if (!m_playing || m_time < 5.90f || fake == nullptr)
		return;

	bool active = ::GetForegroundWindow() == GET_SINGLE(Core)->GetHwnd();
	BrushType brushType = active ? BrushType::CloseActive : BrushType::CloseInactive;
	HBRUSH brush = GET_SINGLE(ResourceManager)->GetBrush(brushType);
	int radius = ::MulDiv(8, ::GetDpiForWindow(fake), 96);
	RECT rt = m_closeRect;

	RECT body = { rt.left, rt.top, rt.right - radius, rt.bottom };
	RECT side = { rt.right - radius, rt.top + radius, rt.right, rt.bottom };
	::FillRect(hdc, &body, brush);
	::FillRect(hdc, &side, brush);
	{
		GDISelector brushSel(hdc, brushType);
		GDISelector penSel(hdc, PenType::Hollow);
		::Ellipse(hdc, rt.right - radius * 2, rt.top, rt.right + 1, rt.top + radius * 2 + 1);
	}
	{
		GDISelector font(hdc, FontType::CaptionIcon);
		Vec2 pos = { (rt.left + rt.right) * 0.5f, (rt.top + rt.bottom) * 0.5f };
		Vec2 size = { rt.right - rt.left, rt.bottom - rt.top };
		Utils::DrawTextColorBox(hdc, pos, size, L"\uE8BB", RGB(255, 255, 255));
		//\uE8BB가 X모양 아이콘 글자다.
	}
}

void MasterHandAppearManager::SetCloseRect()
{
	m_closeRect = {};
	HWND fake = GET_SINGLE(Core)->GetFakeHwnd();
	RECT area = {};
	::DwmGetWindowAttribute(fake, DWMWA_CAPTION_BUTTON_BOUNDS, &area, sizeof(area));
	RECT wr = {};
	::GetWindowRect(fake, &wr);
	int width = ::MulDiv(46, ::GetDpiForWindow(fake), 96);
	m_closeRect = { wr.left + area.right - 1 - width, wr.top + area.top + 1,
		wr.left + area.right - 1, wr.top + area.bottom };
}

void MasterHandAppearManager::MoveHand(float targetY, float duration)
{
	m_targetY = targetY;
	m_velocity = (targetY - m_hand->GetPos().y) / duration;
}

void MasterHandAppearManager::Hit(float duration, float power)
{
	GET_SINGLE(Core)->ShakeScreen(duration, power);
}
