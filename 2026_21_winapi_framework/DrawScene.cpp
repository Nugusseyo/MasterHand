#include "pch.h"
#include "DrawScene.h"
#include "SceneManager.h"
#include "Core.h"
#include "TraceGuide.h"
#include "Canvas.h"
#include "Palette.h"
#include "ConfettiManager.h"
#include "MasterHandAppearManager.h"
#include "MasterHandController.h"
#include "ClapManager.h"
#include "PhotoReveal.h"
#include "ResourceManager.h"
#include "SoundManager.h"

void DrawScene::Init()
{
	RECT rt = GET_SINGLE(Core)->GetFakeClientRect();
	m_origin = { rt.left, rt.top };   // 도화지 왼쪽 위

	m_stages.clear();
	DrawingStage house;
	house.path = {
		{ 250, 300 }, { 400, 180 }, { 550, 300 },
		{ 550, 450 }, { 250, 450 }, { 250, 300 }
	};
	m_stages.push_back(house);

	DrawingStage star;
	star.path = {
		{ 400, 100 }, { 490, 370 }, { 250, 205 },
		{ 550, 205 }, { 310, 370 }, { 400, 100 }
	};
	m_stages.push_back(star);

	DrawingStage heart;
	heart.path = {
		{ 400, 200 }, { 440, 150 }, { 500, 140 }, { 550, 180 },
		{ 555, 240 }, { 520, 310 }, { 400, 430 },         
		{ 280, 310 }, { 245, 240 }, { 250, 180 },
		{ 300, 140 }, { 360, 150 }, { 400, 200 }            // 왼쪽 → 다시 가운데
	};
	m_stages.push_back(heart);

	DrawingStage fish;
	fish.path = {
		{ 200, 280 }, { 300, 200 }, { 430, 200 },           // 머리 → 등
		{ 520, 280 },                                       // 꼬리 시작
		{ 600, 210 }, { 600, 350 }, { 520, 280 },           // 꼬리 삼각형
		{ 430, 360 }, { 300, 360 }, { 200, 280 }            // 배 → 머리
	};
	m_stages.push_back(fish);

	DrawingStage hand;
	hand.path = {
		{ 295, 492 }, { 305, 462 }, { 315, 438 }, { 308, 421 }, { 301, 369 },   // 손목 → 손바닥 왼쪽
		{ 296, 318 }, { 290, 301 }, { 278, 262 }, { 270, 228 }, { 271, 189 },   // 새끼
		{ 276, 180 }, { 285, 180 }, { 291, 198 }, { 294, 225 }, { 301, 246 },
		{ 307, 269 }, { 315, 292 }, { 328, 295 },
		{ 339, 269 }, { 341, 256 }, { 339, 223 }, { 340, 189 }, { 342, 155 },   // 약지
		{ 342, 116 }, { 348, 103 }, { 362, 101 }, { 362, 116 }, { 362, 155 },
		{ 365, 189 }, { 367, 223 }, { 367, 258 }, { 378, 280 },
		{ 389, 253 }, { 389, 194 }, { 391, 167 }, { 395, 142 }, { 394, 86 },    // 중지
		{ 398, 72 }, { 415, 72 }, { 420, 86 }, { 420, 146 }, { 418, 190 },
		{ 418, 232 }, { 416, 258 }, { 428, 280 },
		{ 441, 256 }, { 445, 223 }, { 453, 185 }, { 458, 142 }, { 458, 113 },   // 검지
		{ 462, 102 }, { 475, 102 }, { 480, 113 }, { 482, 146 }, { 480, 180 },
		{ 475, 206 }, { 476, 249 }, { 476, 318 }, { 475, 350 }, { 486, 370 },
		{ 502, 368 }, { 513, 349 }, { 512, 318 }, { 515, 297 }, { 524, 278 },   // 엄지
		{ 534, 271 }, { 544, 271 }, { 549, 282 }, { 549, 296 }, { 543, 318 },
		{ 533, 349 }, { 528, 363 }, { 527, 380 }, { 522, 402 },
		{ 508, 421 }, { 490, 440 }, { 478, 448 }, { 463, 453 }, { 438, 463 },   // 손바닥 아래 → 손목
		{ 405, 470 }, { 379, 468 }, { 363, 475 }, { 343, 484 }, { 295, 492 }
	};

	hand.isTwist = true; ////////////////////////////////////////////////////////////////////////////

	m_stages.push_back(hand);

	m_guide = AddObject<TraceGuide>(Layer::Default);

	m_reveal = AddObject<PhotoReveal>(Layer::Default);
	m_reveal->SetTexture(GET_SINGLE(ResourceManager)->GetTexture(L"Draw_Hand"));
	m_reveal->SetPos(m_origin + Vec2{ 400, 280 });

	Palette* palette = AddObject<Palette>(Layer::Default);
	palette->SetPos({ rt.left + 40, rt.bottom - 40 });

	m_canvas = AddObject<Canvas>(Layer::Default);
	m_canvas->SetGuide(m_guide);
	m_canvas->SetPalette(palette);

	GET_SINGLE(MasterHandAppearManager)->Init(this, nullptr);
	StartStage(0);
}

void DrawScene::StartStage(size_t index)
{
	m_stageIndex = index;
	m_complete = false;
	m_guide->SetPath(m_stages[index].path, m_origin);

	m_canvas->SetReveal(m_stages[index].isTwist ? m_reveal : nullptr);
	if (m_stages[index].isTwist)
		GET_SINGLE(SoundManager)->StopBGM();
}

void DrawScene::NextStage()
{
	if (m_stageIndex + 1 < m_stages.size())
		StartStage(m_stageIndex + 1);
}

void DrawScene::OnUpdate()
{
	constexpr float COMPLETE_RATE = 1.f;

	constexpr float TWIST_RATE = 0.70f; // 손은 다 채우기 어려워서 85 -> 70 만 채우면 클리어

	constexpr float NEXT_DELAY = 1.5f; // 연출 보여주는 시간

	float completeRate = m_stages[m_stageIndex].isTwist ? TWIST_RATE : COMPLETE_RATE;

	if (!m_complete && (m_guide->GetProgress() >= completeRate || GET_KEYDOWN(Key::K)))
	{
		m_complete = true;
		if (m_stages[m_stageIndex].isTwist)
		{
			m_reveal->RevealAll();
			m_completeTimer = NEXT_DELAY;
		}
		else
		{
			GET_SINGLE(ConfettiManager)->Fire();
			GET_SINGLE(ConfettiManager)->ShowCongrats();
			GET_SINGLE(ClapManager)->Play();
		}
	}

	if (m_completeTimer > 0.f)
	{
		m_completeTimer -= fDT;
		if (m_completeTimer <= 0.f)
			GET_SINGLE(MasterHandAppearManager)->Start();
	}

	if (m_complete && m_stages[m_stageIndex].isTwist && GET_SINGLE(MasterHandAppearManager)->GetIsPlaying()
		&& !GET_SINGLE(ClapManager)->IsPlaying())
	{
		GET_SINGLE(SceneManager)->LoadScene(L"Game");
	}

	if (m_complete && !m_stages[m_stageIndex].isTwist && !GET_SINGLE(ClapManager)->IsPlaying())
		NextStage();

	GET_SINGLE(MasterHandAppearManager)->Update();
	GET_SINGLE(MasterHandController)->Update();
	GET_SINGLE(ConfettiManager)->Update();
	GET_SINGLE(ClapManager)->Update();

	if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Title");
}

void DrawScene::OnRender(HDC hdc)
{
	////////////////////////// 디버깅용 임시 코드

	RECT rt = GET_SINGLE(Core)->GetFakeClientRect();
	int percent = (int)(m_guide->GetProgress() * 100.f);
	wstring text = m_complete ? L"완성!" : std::format(L"{}%", percent);
	Utils::DrawTextColor(hdc, { rt.left + 10, rt.top + 10 }, text);

	GET_SINGLE(MasterHandAppearManager)->Render(hdc);
	GET_SINGLE(ClapManager)->Render(hdc);
	GET_SINGLE(ConfettiManager)->Render(hdc);
}

void DrawScene::OnRelease()
{
	GET_SINGLE(MasterHandAppearManager)->Release();
	GET_SINGLE(MasterHandController)->Release();
	GET_SINGLE(ConfettiManager)->Release();
	GET_SINGLE(ClapManager)->Release();
	GET_SINGLE(SoundManager)->Stop("Pencil_Sound");
}