#pragma once
#include <shlobj.h>
#include <exdisp.h>
#include <shlwapi.h>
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
private:
	vector<IconData> m_iconData;
};

