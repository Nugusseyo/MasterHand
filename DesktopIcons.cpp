// 바탕화면 아이콘의 이름, 위치, 아이콘을 가져오는 예제
// 빌드: cl /EHsc /utf-8 DesktopIcons.cpp
#include <windows.h>
#include <shlobj.h>     // IShellFolder, IFolderView, SHGetFileInfoW
#include <exdisp.h>     // IShellWindows
#include <shlwapi.h>    // StrRetToStrW
#include <cstdio>
#include <io.h>
#include <fcntl.h>
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "oleaut32.lib")

// COM 객체를 다 쓰면 Release()를 호출하고 포인터를 비워 주는 도우미
template <typename T>
void SafeRelease(T*& p)
{
    if (p) { p->Release(); p = nullptr; }
}

// 바탕화면 창에 연결된 IFolderView를 얻는다. 실패하면 nullptr.
IFolderView* GetDesktopFolderView()
{
    IShellWindows*    shellWindows = nullptr;
    IDispatch*        disp         = nullptr;
    IServiceProvider* provider     = nullptr;
    IShellBrowser*    browser      = nullptr;
    IShellView*       view         = nullptr;
    IFolderView*      folderView   = nullptr;

    // 1) "열려 있는 셸 창 목록" 객체 만들기
    HRESULT hr = CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL,
                                  IID_PPV_ARGS(&shellWindows));

    // 2) 그중 바탕화면 창 찾기
    if (SUCCEEDED(hr)) {
        VARIANT loc;   VariantInit(&loc);   loc.vt = VT_I4; loc.lVal = CSIDL_DESKTOP;
        VARIANT empty; VariantInit(&empty);
        long hwnd = 0;
        hr = shellWindows->FindWindowSW(&loc, &empty, SWC_DESKTOP, &hwnd,
                                        SWFO_NEEDDISPATCH, &disp);
        if (hr == S_FALSE) hr = E_FAIL;   // S_FALSE = 못 찾음
    }

    // 3) 바탕화면 창 -> 셸 브라우저 -> 현재 뷰 -> 폴더 뷰 순서로 따라가기
    if (SUCCEEDED(hr)) hr = disp->QueryInterface(IID_PPV_ARGS(&provider));
    if (SUCCEEDED(hr)) hr = provider->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(&browser));
    if (SUCCEEDED(hr)) hr = browser->QueryActiveShellView(&view);
    if (SUCCEEDED(hr)) hr = view->QueryInterface(IID_PPV_ARGS(&folderView));

    // 중간에 쓴 객체들은 정리 (folderView만 돌려줌)
    SafeRelease(view);
    SafeRelease(browser);
    SafeRelease(provider);
    SafeRelease(disp);
    SafeRelease(shellWindows);
    return folderView;
}

int main()
{
    _setmode(_fileno(stdout), _O_U16TEXT);   // 콘솔에 한글 출력

    // COM 사용 시작 (이 스레드에서)
    if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) return 1;

    IFolderView* folderView = GetDesktopFolderView();
    if (!folderView) {
        wprintf(L"바탕화면 뷰를 찾지 못했습니다.\n");
        CoUninitialize();
        return 1;
    }

    IShellFolder* folder = nullptr;   // 이름을 물어볼 "폴더" 객체
    IEnumIDList*  items  = nullptr;   // 항목을 하나씩 꺼내 주는 열거자

    if (SUCCEEDED(folderView->GetFolder(IID_PPV_ARGS(&folder))) &&
        SUCCEEDED(folderView->Items(SVGIO_ALLVIEW, IID_PPV_ARGS(&items))))
    {
        PITEMID_CHILD pidl = nullptr;   // 항목 하나를 가리키는 "셸 주소"
        while (items->Next(1, &pidl, nullptr) == S_OK)
        {
            // --- 1) 이름 ---
            wchar_t* name = nullptr;
            STRRET str;
            if (SUCCEEDED(folder->GetDisplayNameOf(pidl, SHGDN_NORMAL, &str)))
                StrRetToStrW(&str, pidl, &name);

            // --- 2) 위치 ---
            POINT pt = {};
            folderView->GetItemPosition(pidl, &pt);

            // --- 3) 아이콘 ---
            // 바탕화면은 셸의 맨 꼭대기라서 자식 주소를 그대로 전체 주소로 쓸 수 있음
            SHFILEINFOW sfi = {};
            SHGetFileInfoW((LPCWSTR)pidl, 0, &sfi, sizeof(sfi),
                           SHGFI_PIDL | SHGFI_ICON | SHGFI_LARGEICON);

            int iconW = 0, iconH = 0;
            ICONINFO ii;
            if (sfi.hIcon && GetIconInfo(sfi.hIcon, &ii)) {
                BITMAP bm;
                GetObject(ii.hbmColor ? ii.hbmColor : ii.hbmMask, sizeof(bm), &bm);
                iconW = bm.bmWidth;
                iconH = ii.hbmColor ? bm.bmHeight : bm.bmHeight / 2;
                if (ii.hbmColor) DeleteObject(ii.hbmColor);
                DeleteObject(ii.hbmMask);
            }

            wprintf(L"%-28s 위치=(%5d, %5d)  아이콘=%dx%d\n",
                    name ? name : L"(이름 없음)", pt.x, pt.y, iconW, iconH);

            // 다 쓴 것들 정리
            if (sfi.hIcon) DestroyIcon(sfi.hIcon);   // 아이콘 핸들
            CoTaskMemFree(name);                     // 셸이 만들어 준 문자열
            CoTaskMemFree(pidl);                     // 셸이 만들어 준 주소
            pidl = nullptr;
        }
    }

    SafeRelease(items);
    SafeRelease(folder);
    SafeRelease(folderView);

    CoUninitialize();   // COM 사용 끝
    return 0;
}
