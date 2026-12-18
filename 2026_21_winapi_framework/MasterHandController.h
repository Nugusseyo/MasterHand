#pragma once
class MasterHand;
class Texture;
class MasterHandController
{
	DECLARE_SINGLE(MasterHandController);
public:
	void Init(MasterHand* hand);
	void Update();
	void Release();
	void HandMoveIcon(const wstring& iconName);
	bool IsPlaying() const { return m_playing; }
private:
	void StartMove(Vec2 target, float duration, float delay = 0.f);
	void Grab();
private:
	static constexpr float REACH_TIME = 3.5f;
	static constexpr float CARRY_TIME = 1.8f;
	static constexpr float GRAB_WAIT = 2.f;
private:
	MasterHand* m_hand = nullptr;
	Texture* m_iconTex = nullptr;
	Vec2  m_from = {};
	Vec2  m_to = {};
	float m_time = 0.f;
	float m_duration = 0.f;
	float m_delay = 0.f;
	bool  m_playing = false;
	bool  m_carrying = false;
};
