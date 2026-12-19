#pragma once
#include "SteamPattern.h"
class Scene;
class Object;
class MasterHand;
enum class SteamPatternType
{
	Sans,
	AmongUs,
	Bowser,
	Geometry,
	Spiral,
	END
};
class SteamPatternManager
{
	DECLARE_SINGLE(SteamPatternManager);
public:
	void Init(Scene* scene, Object* player);
	void Execute(SteamPatternType type, MasterHand* hand = nullptr);
	void Update();
	void Render(HDC hdc);
	void Release();
	bool IsPlaying() { return !m_playing.empty(); }
	bool IsPlaying(SteamPatternType type); // 박민성 추가: 이 종류가 지금 나오고 있나
	void ToggleTest();
private:
	void UpdateTest();
	void ExecuteTestPattern();
	template<typename T>
	void AddPattern(SteamPatternType type)
	{
		auto pattern = std::make_unique<T>();
		pattern->SetScene(m_scene);
		pattern->SetPlayer(m_player);
		m_patterns[(int)type] = std::move(pattern);
	}
private:
	static constexpr float TEST_START_INTERVAL = 9.f;
	static constexpr float TEST_INTERVAL_STEP = 0.2f;
	static constexpr float TEST_MIN_INTERVAL = 3.f;
private:
	Scene* m_scene = nullptr;
	Object* m_player = nullptr;
	std::unique_ptr<SteamPattern> m_patterns[(int)SteamPatternType::END];
	vector<SteamPattern*> m_playing;
	bool m_testing = false;
	float m_testInterval = 0.f;
	float m_testTimer = 0.f;
};
