#pragma once
#include "MasterHandAsset.h"
#include "BossPattern.h"
class Scene;
class MasterHand;
class Object;

template<typename T>
concept PatternType = std::is_convertible_v<T*, BossPattern*>;
class BossManager
{
	DECLARE_SINGLE(BossManager);
public:
	void Init(Scene* scene, Object* player);
	void Update();
	void Render(HDC hdc);
	void Release();
	void StartSearchPattern();
	MasterHand* GetLeftHand() const { return m_leftHand; }
	MasterHand* GetRightHand() const { return m_rightHand; }
	void DamageBoss(int damage);
private:
	MasterHand* CreateHand(Scene* scene, MasterHandAsset* asset, Vec2 home);
	void RegisterPatterns();

	void UpdatePhase();

	void UpdatePatterns();
	bool StartRandomPattern();
	bool IsHandFree(MasterHand* hand) const;
	MasterHand* PickFreeHand() const;
	template<PatternType T>
	void AddPattern(int phase)
	{
		auto pattern = std::make_unique<T>();
		pattern->SetScene(m_scene);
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
	Scene* m_scene = nullptr;

	std::unique_ptr<BossPattern> m_searchPattern;
	vector<std::unique_ptr<BossPattern>> m_patterns[PHASE_COUNT]; // 페이즈마다 쓸 패턴들
	vector<BossPattern*> m_running; // 지금 하고 있는 패턴들
	int m_phase = 0;
	float m_delayTimer = 0.f;
};