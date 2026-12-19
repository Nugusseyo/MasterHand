#pragma once
class MasterHand;
class Texture;
class MasterHandController
{
	DECLARE_SINGLE(MasterHandController);
	friend class IconPattern; // 박민성 추가: 아이콘 패턴마다 하나씩 가져서 두 손이 따로 집어 온다
public:
	void Init(MasterHand* hand);
	void Update();
	void Release();
	void HandMoveIcon(const wstring& iconName);
	bool IsPlaying() const { return m_playing; }
	void SetCarryPos(Vec2 pos) { m_carryPos = pos; } // 박민성 추가: 집은 아이콘을 들고 갈 곳
private:
	void StartMove(Vec2 target, float duration, float delay = 0.f);
	void Grab();
private:
	static constexpr float REACH_TIME = 2.5f;
	static constexpr float CARRY_TIME = 1.2f;
	static constexpr float GRAB_WAIT = 1.f;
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
	Vec2  m_carryPos = { WINDOW_WIDTH * 0.5f, WINDOW_HEIGHT * 0.2f }; // 박민성 추가
};
