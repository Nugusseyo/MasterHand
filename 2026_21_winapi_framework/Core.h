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
public:
	HWND GetHwnd() const { return m_hWnd; }
	void SetFakeHwnd(HWND hWnd) { m_hFakeWnd = hWnd; }
	HWND GetFakeHwnd() const { return m_hFakeWnd; }
	void DestroyFakeWindow();
	void ShakeScreen(float duration, float power);
	void SetBusyCursor(bool busy);
	bool ApplyBusyCursor();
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
	bool m_busyCursor = false;
	//GameScene m_gameScene;
	//Object m_obj;
};
