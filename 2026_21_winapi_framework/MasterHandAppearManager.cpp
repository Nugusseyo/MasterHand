#include "pch.h"
#include "MasterHandAppearManager.h"
#include "Scene.h"
#include "MasterHand.h"
#include "MasterHandController.h"
#include "ConfettiManager.h"
#include "ClapManager.h"
#include "SoundManager.h"
#include "Core.h"
#include "ResourceManager.h"
#include "AlarmManager.h"
#include "AlarmStorage.h"
#include <dwmapi.h>
#pragma comment(lib, "dwmapi.lib")

void MasterHandAppearManager::Init(Scene* scene, MasterHandAsset* asset)
{
	if (m_used || scene == nullptr || GET_SINGLE(Core)->GetFakeHwnd() == nullptr)
		return;
	m_used = true;
	m_fakeRect = GET_SINGLE(Core)->GetFakeClientRect();
	SetCloseBarRect();
	m_hand = scene->AddObject<MasterHand>(Layer::Enemy);
	m_hand->SetAsset(asset);
	m_hand->SetActive(false);
	GET_SINGLE(MasterHandController)->Init(m_hand);
	m_time = 0.f;
	m_prevTime = 0.f;
	m_revealed = false;
	m_target = {};
	m_velocity = {};
}

void MasterHandAppearManager::Start()
{
	if (m_hand == nullptr || m_playing || m_time > 0.f)
		return;
	m_playing = true;
	GET_SINGLE(ConfettiManager)->Fire();
	GET_SINGLE(ConfettiManager)->ShowCongrats();
	GET_SINGLE(ClapManager)->PlayFrenzy();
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

	if (IsMyTime(CONFETTI_GAP) || IsMyTime(CONFETTI_GAP * 2.f))
		GET_SINGLE(ConfettiManager)->Fire();

	if (IsMyTime(HANG_TIME))
	{
		wstring title = wstring(TITLE_NAME) + L" (응답 없음)";
		::SetWindowTextW(GET_SINGLE(Core)->GetFakeHwnd(), title.c_str());
		GET_SINGLE(Core)->SetBusyCursor(true);
		GET_SINGLE(ClapManager)->SetStutter(true);
		GET_SINGLE(SoundManager)->Stop("Yay");
	}
	if (IsMyTime(FREEZE_TIME))
		GET_SINGLE(ClapManager)->Freeze();
	if (IsMyTime(TOAST_TIME))
		GET_SINGLE(AlarmManager)->ToastAlarm(AccountStolen.title, AccountStolen.message);
	if (IsMyTime(FINAL_CLAP_TIME))
		GET_SINGLE(ClapManager)->FinalClap();

	if (!m_revealed && m_time >= FINAL_CLAP_TIME && !GET_SINGLE(ClapManager)->IsPlaying())
		Reveal();
	if (m_revealed && IsMyTime(m_revealTime + RISE_TIME))
	{
		m_hand->SetPos(m_target);
		m_playing = false;
		return;
	}

	Vec2 target = m_target - m_hand->GetPos();
	if (target.Dot(m_velocity) > 0.f)
		m_hand->Translate(m_velocity * fDT);
}

void MasterHandAppearManager::Reveal()
{
	m_revealed = true;
	m_revealTime = m_time;
	GET_SINGLE(Core)->DestroyFakeWindow();
	GET_SINGLE(Core)->SetBusyCursor(false);

	Vec2 center = { (m_fakeRect.left + m_fakeRect.right) * 0.5f, (m_fakeRect.top + m_fakeRect.bottom) * 0.5f };
	m_hand->SetPos(center);
	m_hand->SetAnim(HandAnim::Idle);
	m_hand->SetActive(true);
	m_hand->ShowHealthBar();
	MoveHand({ center.x, WINDOW_HEIGHT * 0.2f }, RISE_TIME);
}

void MasterHandAppearManager::Render(HDC hdc)
{
	HWND fake = GET_SINGLE(Core)->GetFakeHwnd();
	if (!m_playing || m_time < FREEZE_TIME || fake == nullptr)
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
