#include "pch.h"
#include "MasterHandTestScene.h"
#include "SceneManager.h"
#include "MasterHandAppearManager.h"

void MasterHandTestScene::Init()
{
	GET_SINGLE(MasterHandAppearManager)->Appear(this);
}

void MasterHandTestScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Title");
	if (GET_KEYDOWN(Key::SPACE))
		GET_SINGLE(MasterHandAppearManager)->Start();
	GET_SINGLE(MasterHandAppearManager)->Update();
}

void MasterHandTestScene::OnRender(HDC hdc)
{
	GET_SINGLE(MasterHandAppearManager)->Render(hdc);
}

void MasterHandTestScene::OnRelease()
{
	GET_SINGLE(MasterHandAppearManager)->Abort();
}
