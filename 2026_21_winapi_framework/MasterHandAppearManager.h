#pragma once
class Scene;
class MasterHand;
class MasterHandAsset;
class MasterHandAppearManager
{
	DECLARE_SINGLE(MasterHandAppearManager);
public:
	void Init(Scene* scene, MasterHandAsset* asset);
	void Start();
	void Release();
	void Update();
	void Render(HDC hdc);
	MasterHand* GetHand() { return m_hand; }
	bool GetIsPlaying() { return m_playing; }
private:
	bool IsMyTime(float t) { return m_prevTime < t && m_time >= t; }
	void MoveHand(Vec2 target, float duration);
	void Reveal();
	void SetCloseBarRect();
private:
	static constexpr float CONFETTI_GAP = 0.6f;
	static constexpr float HANG_TIME = 4.f;
	static constexpr float FREEZE_TIME = 6.5f;
	static constexpr float TOAST_TIME = 9.5f;
	static constexpr float FINAL_CLAP_TIME = 12.5f;
	static constexpr float RISE_TIME = 0.8f;
private:
	MasterHand* m_hand = nullptr;
	RECT  m_fakeRect = {};
	RECT  m_closeRect = {};
	bool  m_used = false;
	bool  m_playing = false;
	bool  m_revealed = false;
	float m_time = 0.f;
	float m_prevTime = 0.f;
	float m_revealTime = 0.f;
	Vec2  m_target = {};
	Vec2  m_velocity = {};
};
