#pragma once
//#include "Object.h"
//#include "GameScene.h"
class Core
{
	DECLARE_SINGLE(Core);
public:
	bool Init(HWND hWnd);
	void GameLoop(); 
	void CleanUp();
private:
	void MainUpdate();
	void MainRender();
	void CreateBackBuffer();
	void ReleaseBackBuffer();
	void UpdateShake();
	void UpdateGlitch();
	void MakeGlitchBars();
	void RenderGlitch();
public:
	HWND GetHwnd() const { return m_hWnd; }
	void SetFakeHwnd(HWND hWnd) { m_hFakeWnd = hWnd; }
	HWND GetFakeHwnd() const { return m_hFakeWnd; }
	void DestroyFakeWindow();
	void ShakeScreen(float duration, float power);
	void GlitchScreen(float duration);
	void SetBusyCursor(bool busy);
	RECT GetFakeClientRect();
	HDC  GetMainDC() const { return m_hDC; }
	void SetSubHwnd(HWND hWnd)
	{
		m_hSubWnd = hWnd;
		m_hSubDC = ::GetDC(m_hSubWnd);
	}
	HDC GetTempDC() const { return m_hTempDC; }
	HDC GetAlphaDC() const { return m_hAlphaDC; }
private:
	float		m_physicsAccum = 0.f;
	HDC			m_hAlphaDC = nullptr;
	HBITMAP     m_hAlphaBit = nullptr;
	HBITMAP		m_hOldAlphaBit = nullptr;
	HDC     m_hTempDC = nullptr;
	HBITMAP m_hTempBit = nullptr;
	HBITMAP m_hOldTempBit = nullptr;
	// ∫Ò∆Æ∏ 
	HBITMAP m_hBackBit;
	HDC		m_hBackDC;
	HWND	m_hWnd;
	HDC		m_hDC;
	HWND m_hSubWnd;
	HDC  m_hSubDC;
	HWND m_hFakeWnd = nullptr;
	float m_shakeTime = 0.f;
	float m_shakePower = 0.f;
	POINT m_shakeOffset = {};
	POINT m_fakeOrigin = {};
	float m_glitchTime = 0.f;
	float m_glitchTimer = 0.f;
	bool m_glitchOn = false;
	struct GlitchBar
	{
		RECT rect;
		BrushType core;
	};
	vector<GlitchBar> m_glitchBars;
private:
	static constexpr float GLITCH_BURST_TIME = 0.08f;
	static constexpr float GLITCH_PAUSE_MIN = 0.05f;
	static constexpr float GLITCH_PAUSE_MAX = 0.2f;
	static constexpr int GLITCH_MAX_CLUSTER = 5;
	static constexpr int GLITCH_MIN_BAR = 3;
	static constexpr int GLITCH_MAX_BAR = 6;
	static constexpr int GLITCH_SPREAD_X = 160;
	static constexpr int GLITCH_SPREAD_Y = 48;
	static constexpr int GLITCH_MIN_W = 32;
	static constexpr int GLITCH_MAX_W = 320;
	static constexpr int GLITCH_MIN_H = 8;
	static constexpr int GLITCH_MAX_H = 24;
	static constexpr int GLITCH_SPLIT = 4;
	static constexpr BrushType GLITCH_CORE_BRUSHES[] = { BrushType::GlitchBlack, BrushType::GlitchWhite };
	//GameScene m_gameScene;
	//Object m_obj;
};
