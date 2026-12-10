#pragma once
#define SAFE_DELETE(ptr) if(ptr !=nullptr) {delete ptr; ptr= nullptr;}
#define GET_SINGLE(className) className::GetInst()
#define DECLARE_SINGLE(className)					\
private:											\
	className()=default;							\
public:												\
	className(const className&) = delete;			\
	className& operator=(const className&) = delete;\
public:												\
	static className* GetInst()						\
	{												\
		static className inst;						\
		return &inst;								\
	}

#define fDT Time::GetDT()
#define GET_KEY(key) Input::GetKey(key)
#define GET_KEYDOWN(key) Input::GetKeyDown(key)
#define GET_KEYUP(key) Input::GetKeyUp(key)

inline const wchar_t* TITLE_NAME = L"2-1 framework";
constexpr int SUB_WIDTH = 300;
constexpr int SUB_GAP = 100;
constexpr int MAIN_OFFSET = SUB_WIDTH + SUB_GAP;

//constexpr int WINDOW_WIDTH = 1280;
//constexpr int WINDOW_HEIGHT = 720;

constexpr int TILE = 32;
inline int WINDOW_WIDTH = GetSystemMetrics(SM_CXSCREEN);
inline int WINDOW_HEIGHT = GetSystemMetrics(SM_CYSCREEN);
constexpr int SCALE = 1;
constexpr int FAKE_WIDTH = 800;
constexpr int FAKE_HEIGHT = 600;
constexpr int DESKTOP_DPI = 96;
constexpr float FIXED_DT = 1.f / 60.f;