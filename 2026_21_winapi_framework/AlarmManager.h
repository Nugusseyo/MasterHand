#pragma once
#include <shellapi.h>

class AlarmManager
{
	DECLARE_SINGLE(AlarmManager);
public:
	void Init(HWND hWnd);
	void ToastAlarm(const wstring& title, const wstring& message);
	void Release();
private:
	NOTIFYICONDATAW m_nid = {};
	bool m_added = false;
};
