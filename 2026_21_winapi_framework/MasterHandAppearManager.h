#pragma once
class Scene;
class MasterHand;
class MasterHandAppearManager
{
	DECLARE_SINGLE(MasterHandAppearManager);
public:
	void Appear(Scene* scene);
	void Start();
	void Abort();
	void Update();
	void Render(HDC hdc);
private:
	bool IsMyTime(float t) const { return m_prevTime < t && m_time >= t; }
	void MoveHand(float targetY, float duration);
	void Hit(float duration, float power);
	void SetCloseRect();
private:
	MasterHand* m_hand = nullptr;
	RECT  m_fakeRect = {};
	RECT  m_closeRect = {};
	bool  m_used = false;
	bool  m_playing = false;
	float m_time = 0.f;
	float m_prevTime = 0.f;
	float m_topY = 0.f;
	float m_highY = 0.f;
	float m_floorY = 0.f;
	float m_targetY = 0.f;
	float m_velocity = 0.f;
};
