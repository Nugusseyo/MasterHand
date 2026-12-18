#pragma once
class Texture;
class ClapManager
{
	DECLARE_SINGLE(ClapManager);
public:
	void Play();
	void PlayFrenzy();
	void SetStutter(bool stutter) { m_stutter = stutter; }
	void Freeze() { m_frozen = true; }
	void FinalClap();
	bool IsPlaying() const { return m_playing; }
	Vec2 GetCenter() const { return m_center; }
	float GetOffset() const { return m_offset; }
	void Update();
	void Render(HDC hdc);
	void Release();
private:
	bool Begin();
	void UpdateFinal();
private:
	static constexpr int CLAP_COUNT = 10;
	static constexpr float CLAP_TIME = 0.22f;
	static constexpr float MIN_CLAP_TIME = 0.035f;
	static constexpr float SPEED_UP = 0.45f;
	static constexpr float STUTTER_MIN = 0.08f;
	static constexpr float STUTTER_MAX = 0.35f;
	static constexpr float FINAL_OPEN_TIME = 0.8f;
	static constexpr float FINAL_CLOSE_TIME = 0.2f;
	static constexpr float FINAL_HOLD_TIME = 0.25f;
	static constexpr float Y_RATIO = 0.7f;
	static constexpr float CLOSE_GAP = 0.2f;
	static constexpr float OPEN_GAP = 1.8f;
private:
	Texture* m_leftTex = nullptr;
	Texture* m_rightTex = nullptr;
	Vec2  m_center = {};
	Vec2  m_size = {};
	float m_clapTime = 0.f;
	float m_phase = 0.f;
	float m_offset = 0.f;
	float m_holdTime = 0.f;
	float m_finalTime = 0.f;
	float m_finalFrom = 0.f;
	bool  m_playing = false;
	bool  m_frenzy = false;
	bool  m_stutter = false;
	bool  m_frozen = false;
	bool  m_final = false;
};
