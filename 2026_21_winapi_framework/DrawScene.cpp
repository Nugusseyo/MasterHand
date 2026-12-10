#include "pch.h"
#include "DrawScene.h"
#include "SceneManager.h"
#include "Core.h"
#include "TraceGuide.h"
#include "Canvas.h"
#include "Palette.h"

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
		{ 335, 500 }, { 318, 420 },                                 // 손목 → 손바닥 왼쪽
		{ 270, 370 }, { 240, 330 }, { 245, 305 }, { 268, 305 },     // 엄지
		{ 318, 350 },
		{ 318, 190 }, { 326, 170 }, { 345, 170 }, { 353, 190 },     // 검지
		{ 357, 285 },
		{ 361, 165 }, { 369, 145 }, { 388, 145 }, { 396, 165 },     // 중지
		{ 400, 285 },
		{ 404, 180 }, { 412, 160 }, { 431, 160 }, { 439, 180 },     // 약지
		{ 443, 290 },
		{ 447, 235 }, { 455, 218 }, { 472, 218 }, { 480, 235 },     // 새끼
		{ 485, 330 }, { 470, 430 }, { 455, 500 }, { 335, 500 }      // 손바닥 오른쪽 → 손목
	};

	hand.isTwist = true; ////////////////////////////////////////////////////////////////////////////

	m_stages.push_back(hand);

	m_guide = AddObject<TraceGuide>(Layer::Default);

	Palette* palette = AddObject<Palette>(Layer::Default);
	palette->SetPos({ rt.left + 40, rt.bottom - 40 });

	Canvas* canvas = AddObject<Canvas>(Layer::Default);
	canvas->SetGuide(m_guide);
	canvas->SetPalette(palette);

	StartStage(0);
}

void DrawScene::StartStage(size_t index)
{
	m_stageIndex = index;
	m_complete = false;
	m_guide->SetPath(m_stages[index].path, m_origin);
}

void DrawScene::NextStage()
{
	if (m_stages[m_stageIndex].isTwist)
	{
		return;
	}

	if (m_stageIndex + 1 < m_stages.size())
		StartStage(m_stageIndex + 1);
}

void DrawScene::OnUpdate()
{
	constexpr float COMPLETE_RATE = 1.f;
	constexpr float NEXT_DELAY = 1.5f; // 연출 보여주는 시간

	if (!m_complete && m_guide->GetProgress() >= COMPLETE_RATE)
	{
		m_complete = true;
		m_completeTimer = NEXT_DELAY;
	}

	// 완성 후 잠깐 기다렸다가 다음 그림으로
	if (m_complete && m_completeTimer > 0.f)
	{
		m_completeTimer -= fDT;
		if (m_completeTimer <= 0.f)
			NextStage();
	}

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

}