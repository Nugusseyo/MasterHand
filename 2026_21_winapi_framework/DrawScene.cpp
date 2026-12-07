#include "pch.h"
#include "DrawScene.h"
#include "SceneManager.h"
#include "Core.h"
#include "TraceGuide.h"

void DrawScene::Init()
{
	RECT rt = GET_SINGLE(Core)->GetFakeClientRect();
	Vec2 origin = { rt.left, rt.top };   // 도화지 왼쪽 위

	vector<Vec2> house = {
		{ 250, 300 }, { 400, 180 }, { 550, 300 },   // 지붕
		{ 550, 450 }, { 250, 450 }, { 250, 300 }    // 벽
	};
	TraceGuide* guide = AddObject<TraceGuide>(Layer::Default);
	guide->SetPath(house, origin);
}

void DrawScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Title");
}

void DrawScene::OnRender(HDC hdc)
{
}