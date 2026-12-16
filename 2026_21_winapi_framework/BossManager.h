#pragma once
#include "MasterHandAsset.h"
#include "BossPattern.h"
class Scene;
class MasterHand;
class Object;
// 손 두 개를 묶어서 보스 하나로 다루는 매니저
class BossManager
{
	DECLARE_SINGLE(BossManager);
public:
	void Init(Scene* scene, Object* player);
	void Update();
	void Release();
	MasterHand* GetLeftHand() const { return m_leftHand; }
	MasterHand* GetRightHand() const { return m_rightHand; }
private:
	MasterHand* CreateHand(Scene* scene, MasterHandAsset* asset, Vec2 home);
	void RegisterPatterns();
	void StartRandomPattern();
	template<typename T>
	void AddPattern(int phase)
	{
		auto pattern = std::make_unique<T>();
		pattern->SetHands(m_leftHand, m_rightHand);
		pattern->SetPlayer(m_player);
		m_patterns[phase].push_back(std::move(pattern));
	}
private:
	static constexpr int PHASE_COUNT = 4;
	static constexpr float PATTERN_DELAY = 1.5f; // 패턴 사이 쉬는 시간
	static constexpr float INTRO_TIME = 2.f;
private:
	MasterHandAsset m_leftAsset;
	MasterHandAsset m_rightAsset;
	MasterHand* m_leftHand = nullptr;
	MasterHand* m_rightHand = nullptr;
	Object* m_player = nullptr;

	vector<std::unique_ptr<BossPattern>> m_patterns[PHASE_COUNT]; // 페이즈마다 쓸 패턴들
	BossPattern* m_curPattern = nullptr; // 지금 하고 있는 패턴
	int m_phase = 0;
	float m_delayTimer = 0.f;
};