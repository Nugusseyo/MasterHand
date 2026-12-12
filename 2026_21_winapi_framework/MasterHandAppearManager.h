#pragma once
class Scene;
class MasterHand;
class MasterHandAsset;
class MasterHandAppearManager
{
	DECLARE_SINGLE(MasterHandAppearManager);
public:
	void Init(Scene* scene, const MasterHandAsset* asset);
	void Start();
	void Release();
	void Update();
	void Render(HDC hdc);
private:
	bool IsMyTime(float t) const { return m_prevTime < t && m_time >= t; }
	void MoveHand(Vec2 target, float duration);
	void SetCloseBarRect();
private:
	MasterHand* m_hand = nullptr;
	RECT  m_fakeRect = {};
	RECT  m_closeRect = {};
	bool  m_used = false;
	bool  m_playing = false;
	float m_time = 0.f;
	float m_prevTime = 0.f;
	float m_centerX = 0.f;
	float m_topY = 0.f;
	float m_highY = 0.f;
	float m_floorY = 0.f;
	Vec2  m_target = {};
	Vec2  m_velocity = {};
};
