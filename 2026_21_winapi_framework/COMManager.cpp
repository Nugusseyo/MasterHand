#include "pch.h"
#include "COMManager.h"

void COMManager::Init()
{
	HRESULT res = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
	//res는 S_OK or S_FALSE를 뱉는다. RPC_E_CHANGED_MODE라고 뭐가 또 있는데 얘는 뭔지 잘 모르겠다.
	//아마도 스레드 충돌 이슈라고 봄.
	IShellWindows* shellWindows = nullptr;
	CoCreateInstance(CLSID_ShellWindows,     // 무엇을 만들지 (기계 종류)
		nullptr, CLSCTX_ALL,
		IID_PPV_ARGS(&shellWindows));

	VARIANT location;
	VariantInit(&location);
	location.vt = VT_I4;
	location.lVal = CSIDL_DESKTOP;

	VARIANT nullVar;
	VariantInit(&nullVar);

	long hWnd = 0;
	IDispatch* dispatch;
	HRESULT find = shellWindows->FindWindowSW(
		&location, &nullVar, SWC_DESKTOP, &hWnd, SWFO_NEEDDISPATCH, &dispatch);


}

void COMManager::Release()
{
	CoUninitialize();
}
