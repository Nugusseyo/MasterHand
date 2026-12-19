#pragma once

struct AlarmMessage
{
	const wchar_t* title;
	const wchar_t* message;
};

inline constexpr AlarmMessage AccountStolen = { L"Master Hand", L"사용자의 계정이 탈취되었습니다." };
inline constexpr AlarmMessage Tutorial = { L"System", L"방향키로 이동, Z로 점프, X로 공격, C로 대쉬" };
inline constexpr AlarmMessage ChromeGuide = { L"System", L"좌클릭으로 바탕화면의 아이콘을 클릭" };
inline constexpr AlarmMessage AccountRecovered = { L"System", L"사용자의 계정을 되찾았습니다." };
