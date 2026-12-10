#include "pch.h"
#include "AlarmManager.h"
#include "Resource.h"

void AlarmManager::Init(HWND hWnd)
{
	m_nid.cbSize = sizeof(NOTIFYICONDATAW);
	m_nid.hWnd = hWnd;
	m_nid.uID = 1;

	m_nid.uFlags = NIF_ICON | NIF_TIP;

	m_nid.hIcon = (HICON)::LoadImage(::GetModuleHandle(nullptr), MAKEINTRESOURCE(IDI_SMALL), IMAGE_ICON,
		::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), 0);
	
	wcsncpy_s(m_nid.szTip, TITLE_NAME, _TRUNCATE);

	m_added = ::Shell_NotifyIconW(NIM_ADD, &m_nid);
}

void AlarmManager::ToastAlarm(const wstring& title, const wstring& message)
{
	if (!m_added)
		return;

	m_nid.uFlags = NIF_INFO;
	
	wcsncpy_s(m_nid.szInfoTitle, title.c_str(), _TRUNCATE);
	wcsncpy_s(m_nid.szInfo, message.c_str(), _TRUNCATE);

	m_nid.dwInfoFlags = NIIF_ERROR;

	::Shell_NotifyIconW(NIM_MODIFY, &m_nid);
}

void AlarmManager::Release()
{
	if (m_added)
		::Shell_NotifyIconW(NIM_DELETE, &m_nid);
	m_added = false;

	if (m_nid.hIcon)
		::DestroyIcon(m_nid.hIcon);
	m_nid.hIcon = nullptr;
}
