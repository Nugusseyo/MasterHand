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
}

void COMManager::Release()
{
	CoUninitialize();
}
