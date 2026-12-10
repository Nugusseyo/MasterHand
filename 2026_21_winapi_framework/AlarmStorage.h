#pragma once

struct AlarmMessage
{
	const wchar_t* title;
	const wchar_t* message;
};

namespace AlarmStorage
{
	inline constexpr AlarmMessage AccountStolen = { L"Master Hand", L"사용자의 계정이 탈취되었습니다." };
}
