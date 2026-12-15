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
private:
	vector<IconData> m_iconData;
	RECT m_abmRect = {};
};

