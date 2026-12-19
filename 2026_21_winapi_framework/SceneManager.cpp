#include "pch.h"
#include "SceneManager.h"
#include "GameScene.h"
#include "TitleScene.h"
#include "DrawScene.h"
#include "CollisionManager.h"
#include "MasterHandTestScene.h"
#include "DeadScene.h"
#include "EndingScene.h"
#include "SoundManager.h"

void SceneManager::Init()
{
	RegisterScene<GameScene>(L"Game");
	RegisterScene<TitleScene>(L"Title");
	RegisterScene<DrawScene>(L"Draw");
	RegisterScene<MasterHandTestScene>(L"MasterHandTest");
	RegisterScene<DeadScene>(L"Dead");
	RegisterScene<EndingScene>(L"Ending");

	LoadScene(L"Title");
}

void SceneManager::LoadScene(const wstring& sceneName)
{
	auto iter = m_scenes.find(sceneName);
	if (iter == m_scenes.end())
		return;
	//	if (m_curScene != nullptr)
	//		m_curScene->Release();
	m_nextScene = iter->second.get();

	//	m_curScene->Init();
}
void SceneManager::Release()
{
	//for (auto& [name, scene] : m_scenes)
	//{
	//	SAFE_DELETE(scene);
	//}
	GET_SINGLE(CollisionManager)->Clear();
	if (m_curScene != nullptr)
		m_curScene->Release();
	m_scenes.clear();
	m_curScene = nullptr;
}

void SceneManager::Update()
{
	if (m_curScene != nullptr)
		m_curScene->Update();
	//// 예약된 씬이 있으면
	//if (m_nextScene != nullptr)
	//{
	//	GET_SINGLE(CollisionManager)->Clear();
	//	// 현재 씬 있으면
	//	if (m_curScene != nullptr)
	//		m_curScene->Release();

	//	m_curScene = m_nextScene;
	//	m_nextScene = nullptr;
	//	m_curScene->Init();
	//}
	//if (m_curScene != nullptr)
	//	m_curScene->Update();

}

void SceneManager::Render(HDC hdc)
{
	//int* ptr = new int;
	if (m_curScene != nullptr)
		m_curScene->Render(hdc);
}


void SceneManager::RemoveDeadObjects()
{
	if (m_curScene != nullptr)
		m_curScene->RemoveDeadObjects();
}

void SceneManager::Flush()
{
	if (m_curScene != nullptr)
		m_curScene->Flush();
	if (m_nextScene == nullptr)
		return;

	GET_SINGLE(CollisionManager)->Clear();
	if (m_curScene != nullptr)
		m_curScene->Release();

	m_curScene = m_nextScene;
	m_nextScene = nullptr;
	Time::Reset();

	if (m_curScene == m_scenes[L"Game"].get())
		GET_SINGLE(SoundManager)->PlayBGM(L"Sound\\BGM\\BGM_2.wav");
	else if (m_curScene != m_scenes[L"Dead"].get())
		GET_SINGLE(SoundManager)->PlayBGM(L"Sound\\BGM\\BGM_1.wav");

	m_curScene->Init();
	m_curScene->Flush();
}

void SceneManager::FixedUpdate(float dt)
{
	if (m_curScene != nullptr)
		m_curScene->FixedUpdate(dt);
}