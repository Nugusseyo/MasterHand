#pragma once
class Window
{
public:
	Window();
	~Window();
public:
	int Run(HINSTANCE hInstance, int nCmdShow);
private:
	ATOM MyRegisterClass();
	ATOM RegisterFakeClass();
	void Create();
	void CreateFake();
	void Show(int nCmdShow);
	int MessageLoop();
	static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
public:
	static int ConsumeWheel()
	{
		int delta = m_wheelDelta;
		m_wheelDelta = 0;
		return delta;	
	}
private:
	HINSTANCE m_hInst;
	HWND	  m_hWnd;
	HWND	  m_hCatchWnd = nullptr;
	HWND	  m_hFakeWnd = nullptr;
	inline static const wchar_t* CLASS_NAME = L"FrameWork";
	inline static const wchar_t* FAKE_CLASS_NAME = L"FrameWorkFake";
	inline static int m_wheelDelta = 0;
};