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
private:
	template<typename T>
	void AddPattern(SteamPatternType type)
	{
		auto pattern = std::make_unique<T>();
		pattern->SetScene(m_scene);
		pattern->SetPlayer(m_player);
		m_patterns[(int)type] = std::move(pattern);
	}
private:
	Scene* m_scene = nullptr;
	Object* m_player = nullptr;
	std::unique_ptr<SteamPattern> m_patterns[(int)SteamPatternType::END];
	vector<SteamPattern*> m_playing;
};
