#pragma once
#include "MasterHandAsset.h"
#include "IconPattern.h"
class Scene;
class MasterHand;
class Object;

template<typename T>
concept PatternType = std::is_convertible_v<T*, BossPattern*>;
template<typename T>
concept IconPatternType = std::is_convertible_v<T*, IconPattern*>;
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
	bool IsInvincible() const { return m_invincibleTimer > 0.f; }
private:
	MasterHand* CreateHand(Scene* scene, MasterHandAsset* asset, Vec2 home);
	void RegisterPatterns();

	void UpdatePhase();

	void UpdatePatterns();
	void KeepSpiral();
	bool StartRandomPattern();
	bool IsHandFree(MasterHand* hand) const;
	MasterHand* PickFreeHand() const;

	BossPattern* PickByWeight(const vector<BossPattern*>& candidates) const;
	int GetPickWeight(BossPattern* pattern) const;
	bool CanStartIcon(IconPattern* icon) const;
	template<PatternType T>
	std::unique_ptr<T> MakePattern(int weight)
	{
		auto pattern = std::make_unique<T>();
		pattern->SetScene(m_scene);
		pattern->SetPlayer(m_player);
		pattern->SetWeight(weight);
		return pattern;
	}
	template<PatternType T>
	void AddPattern(int phase, int weight = 1)
	{
		m_patterns[phase].push_back(MakePattern<T>(weight));
	}
	template<IconPatternType T>
	void AddIconPattern(int phase, int weight = 1)
	{
		m_iconPatterns[phase] = MakePattern<T>(weight);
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
	vector<std::unique_ptr<BossPattern>> m_patterns[PHASE_COUNT]; // 이 페이즈부터 나오는 패턴들
	std::unique_ptr<IconPattern> m_iconPatterns[PHASE_COUNT]; // 페이즈마다 아이콘 패턴 하나 (그 페이즈부터 나오고, 지난 페이즈 것은 덜 나온다)
	vector<BossPattern*> m_running; // 지금 하고 있는 패턴들
	int m_phase = 0;
	float m_delayTimer = 0.f;
	float m_invincibleTimer = 0.f; // 페이즈가 오른 뒤 무적 남은 시간
};