#include "pch.h"
#include "MasterHandAppearManager.h"
#include "Scene.h"
#include "MasterHand.h"
#include "MasterHandController.h"
#include "Core.h"
#include "ResourceManager.h"
#include <dwmapi.h>
#pragma comment(lib, "dwmapi.lib")

void MasterHandAppearManager::Init(Scene* scene, const MasterHandAsset* asset)
{
	if (m_used || scene == nullptr || GET_SINGLE(Core)->GetFakeHwnd() == nullptr)
		return;
	m_used = true;
	m_fakeRect = GET_SINGLE(Core)->GetFakeClientRect();
	SetCloseBarRect();
	m_hand = scene->AddObject<MasterHand>(Layer::Enemy);
	m_hand->SetAsset(asset);
	GET_SINGLE(MasterHandController)->Init(m_hand);
	m_time = 0.f;
	m_prevTime = 0.f;

	float top = m_fakeRect.top;
	float bottom = m_fakeRect.bottom - 30;
	float halfHeight = m_hand->GetSize().y * 0.5f;
	float defaultY = top + (bottom - top) * 0.5f;
	m_topY = top + (bottom - top) * 0.33f;
	m_highY = top + halfHeight;
	m_floorY = bottom - halfHeight;
	m_centerX = (m_fakeRect.left + m_fakeRect.right) * 0.5f;
	m_target = { m_centerX, defaultY };
	m_velocity = {};
	m_hand->SetPos({ m_centerX, defaultY });
}

void MasterHandAppearManager::Start()
{
	if (m_hand == nullptr || m_playing || m_time > 0.f)
		return;
	m_playing = true;
	m_hand->SetAnim(HandAnim::Fist);
	MoveHand({ m_centerX, m_topY }, 0.30f);
}

void MasterHandAppearManager::Release()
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

	if (IsMyTime(0.3f)) MoveHand({ m_centerX, m_floorY }, 0.07f);
	if (IsMyTime(0.35f)) GET_SINGLE(Core)->ShakeScreen(0.15f, 8.f);
	
	if (IsMyTime(0.6f)) MoveHand({ m_centerX, m_topY }, 0.30f);
	if (IsMyTime(0.9f)) MoveHand({ m_centerX, m_floorY }, 0.07f);
	if (IsMyTime(0.95f)) GET_SINGLE(Core)->ShakeScreen(0.15f, 8.f);

	if (IsMyTime(1.25f)) MoveHand({ m_centerX, m_highY }, 0.50f);
	if (IsMyTime(1.75f)) MoveHand({ m_centerX, m_floorY }, 0.07f);
	if (IsMyTime(1.80f)) GET_SINGLE(Core)->ShakeScreen(0.25f, 16.f);

	if (IsMyTime(2.30f))
	{
		wstring title = wstring(TITLE_NAME) + L" (응답 없음)";
		::SetWindowTextW(GET_SINGLE(Core)->GetFakeHwnd(), title.c_str());
		GET_SINGLE(Core)->SetBusyCursor(true);
	}

	
	if (IsMyTime(5.00f)) {
		m_hand->SetAnim(HandAnim::Idle);
		MoveHand({ m_centerX - 30, m_topY - 50 }, 0.80f);
	}
	if (IsMyTime(5.80f)) MoveHand({ m_centerX + 30, m_topY - 50 }, 0.80f);
	if (IsMyTime(6.60f)) MoveHand({ m_centerX - 30, m_topY + 50 }, 0.80f);
	if (IsMyTime(7.40f)) MoveHand({ m_centerX + 30, m_topY + 50 }, 0.80f);

	if (IsMyTime(9.50f)) m_hand->SetAnim(HandAnim::Fist);
	if (IsMyTime(9.70f)) MoveHand({ m_centerX, m_highY }, 0.50f);
	if (IsMyTime(10.30f)) MoveHand({ m_centerX, m_floorY + 50 }, 0.07f);

	if (IsMyTime(10.40f))
	{
		GET_SINGLE(Core)->ShakeScreen(0.25f, 16.f);
		GET_SINGLE(Core)->DestroyFakeWindow();
		GET_SINGLE(Core)->SetBusyCursor(false);
		m_playing = false;
	}

	Vec2 target = m_target - m_hand->GetPos();
	if (target.Dot(m_velocity) > 0.f)
		m_hand->Translate(m_velocity * fDT);
}

void MasterHandAppearManager::Render(HDC hdc)
{
	HWND fake = GET_SINGLE(Core)->GetFakeHwnd();
	if (!m_playing || m_time < 7.10f || fake == nullptr)
		return;

	HBRUSH brush = GET_SINGLE(ResourceManager)->GetBrush(BrushType::CloseBtn);
	int radius = ::MulDiv(8, ::GetDpiForSystem(), DESKTOP_DPI);
	RECT rt = m_closeRect;

	RECT body = { rt.left, rt.top, rt.right - radius, rt.bottom };
	RECT side = { rt.right - radius, rt.top + radius, rt.right, rt.bottom };
	::FillRect(hdc, &body, brush);
	::FillRect(hdc, &side, brush);
	{
		GDISelector brushSel(hdc, BrushType::CloseBtn);
		GDISelector penSel(hdc, PenType::Hollow);
		::Ellipse(hdc, rt.right - radius * 2, rt.top, rt.right + 1, rt.top + radius * 2 + 1);
	}
	{
		GDISelector font(hdc, FontType::CaptionName);
		Vec2 pos = { (rt.left + rt.right) * 0.5f, (rt.top + rt.bottom) * 0.5f };
		Vec2 size = { rt.right - rt.left, rt.bottom - rt.top };
		Utils::DrawTextColorBox(hdc, pos, size, L"\uE8BB", RGB(255, 255, 255));
		//\uE8BB가 X모양 아이콘 글자다.
	}
}

void MasterHandAppearManager::SetCloseBarRect()
{
	m_closeRect = {};
	HWND fake = GET_SINGLE(Core)->GetFakeHwnd();
	RECT area = {};
	::DwmGetWindowAttribute(fake, DWMWA_CAPTION_BUTTON_BOUNDS, &area, sizeof(area));
	RECT wr = {};
	::GetWindowRect(fake, &wr);
	int width = ::MulDiv(46, ::GetDpiForSystem(), DESKTOP_DPI);
	m_closeRect = { wr.left + area.right - 1 - width, wr.top + area.top + 1,
		wr.left + area.right - 1, wr.top + area.bottom };
}

void MasterHandAppearManager::MoveHand(Vec2 target, float duration)
{
	m_target = target;
	m_velocity = (target - m_hand->GetPos()) / duration;
}
