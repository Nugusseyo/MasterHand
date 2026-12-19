#pragma once
#include <shlobj.h>
#include <exdisp.h>
#include <shlwapi.h>
#include <shellapi.h>
#pragma comment(lib, "shlwapi.lib")

class IconData
{
public:
	wstring name;
	POINT point;
	HBITMAP bitmap;
};
class COMManager
{
	DECLARE_SINGLE(COMManager);
public:
	void Init();
	void Release();
	vector<IconData>& GetIconData() { return m_iconData; }
	RECT GetABMRect() { return m_abmRect; }
	float GetABMHeight() { return m_abmRect.bottom - m_abmRect.top; }
	float GetFloorY() { return WINDOW_HEIGHT - GetABMHeight(); } // 박민성 추가: 플레이어가 서는 바닥 (작업 표시줄 위)
	int FindIcon(const wstring& name) const;
	const wchar_t* GetFallbackIcon(const wstring& name) const;
	void MinimizeAllWindows();
public:
	static constexpr int FALLBACK_ICON_COUNT = 4;
	static constexpr const wchar_t* FALLBACK_KEYWORDS[FALLBACK_ICON_COUNT] = { L"\uD734\uC9C0\uD1B5", L"discord", L"steam", L"chrome" };
	static constexpr const wchar_t* FALLBACK_ICONS[FALLBACK_ICON_COUNT] = { L"FallbackIcon_RecycleBin", L"FallbackIcon_Discord", L"FallbackIcon_Steam", L"FallbackIcon_Chrome" };
private:
	vector<IconData> m_iconData;
	RECT m_abmRect = {};
};

