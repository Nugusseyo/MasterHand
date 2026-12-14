#include "pch.h"
#include "MasterHandTestScene.h"
#include "SceneManager.h"
#include "MasterHandAppearManager.h"
#include "ResourceManager.h"
#include "COMManager.h"
#include "AlarmManager.h"
#include "MasterHandController.h"
#include "MasterHand.h"
#include "ConfettiManager.h"
#include "ClapManager.h"

void MasterHandTestScene::Init()
{
	m_iconIndex = -1;
	m_crackLevel = 0;
	m_highlight = false;
	ResourceManager* res = GET_SINGLE(ResourceManager);
	m_rightAsset = MasterHandAsset(true, res->GetTexture(L"MasterHand_IdleR"), 3, 0.2f,
		res->GetTexture(L"MasterHand_FistR"), res->GetTexture(L"MasterHand_GrabR"),
		res->GetTexture(L"MasterHand_SwipeR"), res->GetTexture(L"MasterHand_Hand"), { 0.105f, 0.262f });
	m_leftAsset = MasterHandAsset(false, res->GetTexture(L"MasterHand_IdleL"), 3, 0.2f,
		res->GetTexture(L"MasterHand_FistL"), res->GetTexture(L"MasterHand_GrabL"),
		res->GetTexture(L"MasterHand_SwipeL"), res->GetTexture(L"MasterHand_Hand"), { 0.066f, 0.242f });

	GET_SINGLE(MasterHandAppearManager)->Init(this, &m_rightAsset);
	m_leftHand = AddObject<MasterHand>(Layer::Enemy);
	m_leftHand->SetAsset(&m_leftAsset);
	m_leftHand->SetPos({ WINDOW_WIDTH * 0.35f, WINDOW_HEIGHT * 0.2f });
}

void MasterHandTestScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Title");
	if (GET_KEYDOWN(Key::SPACE))
		GET_SINGLE(MasterHandAppearManager)->Start();
	if (GET_KEYDOWN(Key::I))
	{
		int count = (int)GET_SINGLE(COMManager)->GetIconData().size();
		if (count > 0)
		{
			m_iconIndex = (m_iconIndex + 1) % count;
			m_highlight = false;
		}
	}
	if (GET_KEYDOWN(Key::K) && m_iconIndex >= 0)
		m_highlight = true;
	GET_SINGLE(MasterHandAppearManager)->Update();

	if (GET_KEYDOWN(Key::N))
		GET_SINGLE(MasterHandController)->HandMoveIcon(L"discord");
	GET_SINGLE(MasterHandController)->Update();

	static Key animKeys[] = { Key::NUM1, Key::NUM2, Key::NUM3, Key::NUM4, Key::NUM5 };
	MasterHand* rightHand = GET_SINGLE(MasterHandAppearManager)->GetHand();
	for (int i = 0; i < (int)HandAnim::END; ++i)
	{
		if (!GET_KEYDOWN(animKeys[i]))
			continue;
		if (rightHand)
			rightHand->SetAnim((HandAnim)i);
		if (m_leftHand)
			m_leftHand->SetAnim((HandAnim)i);
	}

	if (GET_KEYDOWN(Key::C))
	{
		GET_SINGLE(ConfettiManager)->Fire();
		GET_SINGLE(ConfettiManager)->ShowCongrats();
	}
	if (GET_KEYDOWN(Key::V))
		GET_SINGLE(ClapManager)->Play();
	if (GET_KEYDOWN(Key::T))
		m_crackLevel = std::max(0, m_crackLevel - 1);
	if (GET_KEYDOWN(Key::Y))
		m_crackLevel = std::min(CRACK_COUNT, m_crackLevel + 1);
	GET_SINGLE(ConfettiManager)->Update();
	GET_SINGLE(ClapManager)->Update();

	//Alarm Test Area. 검사 내용 포함 x 부분
	if (GET_KEYDOWN(Key::M))
		GET_SINGLE(AlarmManager)->ToastAlarm(L"Master Hand", L"사용자의 계정이 탈취되었습니다.");
}

void MasterHandTestScene::OnRender(HDC hdc)
{
	GET_SINGLE(MasterHandAppearManager)->Render(hdc);
	GET_SINGLE(ClapManager)->Render(hdc);
	GET_SINGLE(ConfettiManager)->Render(hdc);

	if (m_crackLevel > 0)
	{
		Texture* crack = GET_SINGLE(ResourceManager)->GetTexture(L"ScreenCrack_" + std::to_wstring(m_crackLevel));
		if (crack)
			Utils::DrawTexture(hdc, crack, { WINDOW_WIDTH * 0.5f, WINDOW_HEIGHT * 0.5f }, { (float)WINDOW_WIDTH, (float)WINDOW_HEIGHT });
	}

	if (m_iconIndex < 0)
		return;
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Icon_" + std::to_wstring(m_iconIndex));
	if (tex == nullptr)
		return;

	IconData& icon = GET_SINGLE(COMManager)->GetIconData()[m_iconIndex];
	Vec2 size = { (float)tex->GetWidth(), (float)tex->GetHeight() };
	Vec2 pos = { icon.point.x + size.x * 0.5f, icon.point.y + size.y * 0.5f };
	Utils::DrawTexture(hdc, tex, pos, size);

	if (!m_highlight)
		return;
	GDISelector brush(hdc, BrushType::Hollow);
	GDISelector pen(hdc, PenType::Blue);
	Utils::DrawRect(hdc, pos, size);
}

void MasterHandTestScene::OnRelease()
{
	GET_SINGLE(MasterHandAppearManager)->Release();
	GET_SINGLE(MasterHandController)->Release();
	GET_SINGLE(ConfettiManager)->Release();
	GET_SINGLE(ClapManager)->Release();
}
