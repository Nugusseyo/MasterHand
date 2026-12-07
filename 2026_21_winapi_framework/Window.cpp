#include "pch.h"
#include "Window.h"
#include "Resource.h"
#include "Core.h"
Window::Window()
    : m_hInst(nullptr)
    , m_hWnd(nullptr)
{
}

Window::~Window()
{
}

int Window::Run(HINSTANCE hInstance, int nCmdShow)
{
    // window세팅
    m_hInst = hInstance;
    MyRegisterClass();
    RegisterFakeClass();
    Create();
    CreateFake();
    Show(nCmdShow);
    if (!GET_SINGLE(Core)->Init(m_hWnd))
    {
        ::MessageBox(m_hWnd, L"초기화 실패", L"ERROR", MB_OK);
    }
    GET_SINGLE(Core)->SetFakeHwnd(m_hFakeWnd);
    ::SetWindowPos(m_hFakeWnd, m_hWnd, 0, 0, 0, 0,
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    ::SendMessage(m_hFakeWnd, WM_NCACTIVATE, ::GetForegroundWindow() == m_hWnd, 0);

    return MessageLoop();
}

ATOM Window::MyRegisterClass()
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = Window::WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = m_hInst;
    wcex.hIcon = LoadIcon(m_hInst, MAKEINTRESOURCE(IDI_MY202621WINAPIFRAMEWORK));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)::GetStockObject(WHITE_BRUSH);
    wcex.lpszMenuName = nullptr;
    wcex.lpszClassName = CLASS_NAME;
    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return ::RegisterClassExW(&wcex);
}

ATOM Window::RegisterFakeClass()
{
    WNDCLASSEXW wcex = {};
    wcex.cbSize = sizeof(WNDCLASSEX);
    wcex.lpfnWndProc = ::DefWindowProcW;
    wcex.hInstance = m_hInst;
    wcex.hIcon = LoadIcon(m_hInst, MAKEINTRESOURCE(IDI_MY202621WINAPIFRAMEWORK));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)::GetStockObject(WHITE_BRUSH);
    wcex.lpszClassName = FAKE_CLASS_NAME;
    wcex.hIconSm = LoadIcon(m_hInst, MAKEINTRESOURCE(IDI_SMALL));
    return ::RegisterClassExW(&wcex);
}
    
void Window::Create()
{
    // 중앙 띄우기
    // 창 조절
    DWORD style = WS_POPUP;

    RECT windowRt = { 0, 0, WINDOW_WIDTH * SCALE, WINDOW_HEIGHT * SCALE };
    ::AdjustWindowRect(&windowRt, style, false);
    int winW = windowRt.right - windowRt.left;
    int winH = windowRt.bottom - windowRt.top;

    int windowPosX = (::GetSystemMetrics(SM_CXSCREEN) - winW) / 2;
    int windowPosY = (::GetSystemMetrics(SM_CYSCREEN) - winH) / 2;

    m_hCatchWnd = ::CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        CLASS_NAME, L"", style,
        windowPosX, windowPosY, winW, winH,
        nullptr, nullptr, m_hInst, nullptr);
    ::SetLayeredWindowAttributes(m_hCatchWnd, 0, 1, LWA_ALPHA);
    ::ShowWindow(m_hCatchWnd, SW_SHOWNOACTIVATE);

    m_hWnd = ::CreateWindowExW(WS_EX_LAYERED | WS_EX_APPWINDOW, CLASS_NAME, TITLE_NAME, style,
        windowPosX, windowPosY, winW, winH,
        m_hCatchWnd, nullptr, m_hInst, nullptr);

    SetLayeredWindowAttributes(m_hWnd, RGB(255, 0, 255), 0, LWA_COLORKEY);
  /*  int subPosX = windowPosX - windowRt.left - MAIN_OFFSET;
    int subPosY = windowPosY - windowRt.top;

    HWND hSubWnd = ::CreateWindowEx(WS_EX_NOACTIVATE, CLASS_NAME, L"", WS_POPUP,
        subPosX, subPosY, SUB_WIDTH, WINDOW_HEIGHT, m_hWnd, nullptr, m_hInst, nullptr);
    ::ShowWindow(hSubWnd, SW_SHOWNOACTIVATE);
    GET_SINGLE(Core)->SetSubHwnd(hSubWnd);*/

}

void Window::CreateFake()
{
    DWORD style = (WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX) | WS_DISABLED;
    UINT dpi = ::GetDpiForSystem();
    RECT rt = { 0, 0, ::MulDiv(FAKE_WIDTH, dpi, DESKTOP_DPI), ::MulDiv(FAKE_HEIGHT, dpi, DESKTOP_DPI) };
    ::AdjustWindowRect(&rt, style, false);
    int w = rt.right - rt.left;
    int h = rt.bottom - rt.top;

    m_hFakeWnd = ::CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT, FAKE_CLASS_NAME, TITLE_NAME, style,
        (::GetSystemMetrics(SM_CXSCREEN) - w) / 2, (::GetSystemMetrics(SM_CYSCREEN) - h) / 2, w, h,
        m_hCatchWnd, nullptr, m_hInst, nullptr);
    ::SetLayeredWindowAttributes(m_hFakeWnd, 0, 255, LWA_ALPHA);
}

void Window::Show(int nCmdShow)
{
    ::ShowWindow(m_hWnd, nCmdShow);
}


int Window::MessageLoop()
{
    MSG msg = {};
    while (true)
    {
        // 메시지가 있으면
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (WM_QUIT == msg.message)
                break;
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        // 메시지가 없으면
        else
        {
            // Core야 메시지가 없으면 너가 게임 돌려
            GET_SINGLE(Core)->GameLoop();
        }
    }
    GET_SINGLE(Core)->CleanUp();
    return (int)msg.wParam;
}

LRESULT Window::WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    //case WM_MOUSEHWHEEL:
    //    break;
    case WM_MOUSEWHEEL:
        m_wheelDelta += GET_WHEEL_DELTA_WPARAM(wParam);
        break;
    case WM_ACTIVATE:
    {
        HWND fake = GET_SINGLE(Core)->GetFakeHwnd();
        if (fake)
            ::SendMessage(fake, WM_NCACTIVATE, LOWORD(wParam) != WA_INACTIVE, 0);
    }
        return ::DefWindowProc(hWnd, message, wParam, lParam);
    case WM_SETCURSOR:
        if (LOWORD(lParam) == HTCLIENT && GET_SINGLE(Core)->ApplyBusyCursor())
            return TRUE;
        return ::DefWindowProc(hWnd, message, wParam, lParam);
    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
    case WM_MBUTTONDOWN:
        if (hWnd != GET_SINGLE(Core)->GetHwnd())
            ::SetForegroundWindow(GET_SINGLE(Core)->GetHwnd());
        break;
    case WM_DESTROY:
        ::PostQuitMessage(0); // WM_QUIT
        break;
    default:
        return ::DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}
