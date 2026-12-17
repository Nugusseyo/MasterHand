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
	//res는 S_OK or S_FALSE를 뱉는다. RPC_E_CHANGED_MODE라고 뭐가 또 있는데 얘는 뭔지 잘 모르겠다.
	//아마도 스레드 충돌 이슈라고 봄. 
	//다시 확인해봤는데, 이미 다른 형태로 선언된 스레드를 다시 초기화하려고 하면 발생한다.
	IShellWindows* shellWindows = nullptr;
	CoCreateInstance(CLSID_ShellWindows,
		nullptr, CLSCTX_ALL,
		IID_PPV_ARGS(&shellWindows));

	VARIANT location;
	VariantInit(&location);
	location.vt = VT_I4;
	location.lVal = CSIDL_DESKTOP;

	VARIANT nullVar;
	VariantInit(&nullVar);

	long hWnd = 0;
	IDispatch* dispatch = nullptr; 
	HRESULT find = shellWindows->FindWindowSW(
		&location, &nullVar, SWC_DESKTOP, &hWnd, SWFO_NEEDDISPATCH, &dispatch);

	IServiceProvider* service = nullptr; 
	dispatch->QueryInterface(IID_PPV_ARGS(&service));

	IShellBrowser* shellBrowser = nullptr;
	service->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(&shellBrowser));

	IShellView* shellView = nullptr;
	shellBrowser->QueryActiveShellView(&shellView);

	IFolderView* folderView = nullptr;
	shellView->QueryInterface(IID_PPV_ARGS(&folderView));

	IShellFolder* shellFolder = nullptr;
	folderView->GetFolder(IID_PPV_ARGS(&shellFolder));

	IEnumIDList* item;
	folderView->Items(SVGIO_ALLVIEW, IID_PPV_ARGS(&item));
	PITEMID_CHILD pidl = nullptr;

	int iconSize = MulDiv(48, GetDpiForSystem(), DESKTOP_DPI);
	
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
			factory->GetImage({ iconSize, iconSize }, SIIGBF_ICONONLY, &bitmap);
			factory->Release();
		}

		m_iconData.push_back({ name ? name : L"", pt, bitmap });

		CoTaskMemFree(name);
		CoTaskMemFree(pidl);
		pidl = nullptr;
	}

	item->Release();
	shellFolder->Release();
	folderView->Release();
	shellView->Release();
	shellBrowser->Release();
	service->Release();
	dispatch->Release();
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

	CoUninitialize();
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