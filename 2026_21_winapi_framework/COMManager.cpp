#include "pch.h"
#include "COMManager.h"
#include <cwctype>
#include <shldisp.h>

void COMManager::Init()
{
	APPBARDATA abd = { sizeof(abd) };
	if (::SHAppBarMessage(ABM_GETTASKBARPOS, &abd))
		m_abmRect = abd.rc;

	HRESULT res = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
	m_comInit = SUCCEEDED(res);

	IShellWindows* shellWindows = nullptr;
	IDispatch* dispatch = nullptr;
	IServiceProvider* service = nullptr;
	IShellBrowser* shellBrowser = nullptr;
	IShellView* shellView = nullptr;
	IFolderView* folderView = nullptr;
	IShellFolder* shellFolder = nullptr;
	IEnumIDList* item = nullptr;

	VARIANT location;
	VariantInit(&location);
	location.vt = VT_I4;
	location.lVal = CSIDL_DESKTOP;

	VARIANT nullVar;
	VariantInit(&nullVar);

	long hWnd = 0;
	bool ready = SUCCEEDED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&shellWindows)))
		&& shellWindows->FindWindowSW(&location, &nullVar, SWC_DESKTOP, &hWnd, SWFO_NEEDDISPATCH, &dispatch) == S_OK
		&& dispatch != nullptr
		&& SUCCEEDED(dispatch->QueryInterface(IID_PPV_ARGS(&service)))
		&& SUCCEEDED(service->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(&shellBrowser)))
		&& SUCCEEDED(shellBrowser->QueryActiveShellView(&shellView))
		&& SUCCEEDED(shellView->QueryInterface(IID_PPV_ARGS(&folderView)))
		&& SUCCEEDED(folderView->GetFolder(IID_PPV_ARGS(&shellFolder)))
		&& SUCCEEDED(folderView->Items(SVGIO_ALLVIEW, IID_PPV_ARGS(&item)))
		&& item != nullptr;

	if (ready)
	{
		int iconSize = MulDiv(48, GetDpiForSystem(), DESKTOP_DPI);
		PITEMID_CHILD pidl = nullptr;
		while (item->Next(1, &pidl, nullptr) == S_OK)
		{
			STRRET str;
			wchar_t* name = nullptr;
			if (shellFolder->GetDisplayNameOf(pidl, SHGDN_NORMAL, &str) == S_OK)
				StrRetToStrW(&str, pidl, &name);

			POINT pt = {};
			folderView->GetItemPosition(pidl, &pt);

			HBITMAP bitmap = nullptr;
			IShellItemImageFactory* factory = nullptr;
			if (SHCreateItemFromIDList(pidl, IID_PPV_ARGS(&factory)) == S_OK)
			{
				if (FAILED(factory->GetImage({ iconSize, iconSize }, SIIGBF_ICONONLY, &bitmap)))
					bitmap = nullptr;
				factory->Release();
			}

			if (bitmap)
				m_iconData.push_back({ name ? name : L"", pt, bitmap });

			CoTaskMemFree(name);
			CoTaskMemFree(pidl);
			pidl = nullptr;
		}
	}

	if (item)
		item->Release();
	if (shellFolder)
		shellFolder->Release();
	if (folderView)
		folderView->Release();
	if (shellView)
		shellView->Release();
	if (shellBrowser)
		shellBrowser->Release();
	if (service)
		service->Release();
	if (dispatch)
		dispatch->Release();
	if (shellWindows)
		shellWindows->Release();

	VariantClear(&location);
	VariantClear(&nullVar);
}

void COMManager::MinimizeAllWindows()
{
	HRESULT res = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
	IShellDispatch* shell = nullptr;
	if (SUCCEEDED(CoCreateInstance(CLSID_Shell, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&shell))))
	{
		shell->MinimizeAll();
		shell->Release();
	}
	if (SUCCEEDED(res))
		CoUninitialize();
}

void COMManager::Release()
{
	for (auto& icon : m_iconData)
	{
		if (icon.bitmap)
			DeleteObject(icon.bitmap);
	}
	m_iconData.clear();

	if (m_comInit)
		CoUninitialize();
	m_comInit = false;
}

int COMManager::FindIcon(const wstring& name) const
{
	for (size_t i = 0; i < m_iconData.size(); ++i)
	{
		if (_wcsicmp(m_iconData[i].name.c_str(), name.c_str()) == 0)
			return (int)i;
	}
	return -1;
}

const wchar_t* COMManager::GetFallbackIcon(const wstring& name) const
{
	wstring lower = name;
	for (wchar_t& c : lower)
		c = (wchar_t)std::towlower(c);
	for (int i = 0; i < FALLBACK_ICON_COUNT; ++i)
	{
		if (lower.find(FALLBACK_KEYWORDS[i]) != wstring::npos)
			return FALLBACK_ICONS[i];
	}
	return FALLBACK_ICONS[0];
}