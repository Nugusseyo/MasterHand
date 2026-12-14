#include "pch.h"
#include "ResourceManager.h"
#include "Core.h"
#include "COMManager.h"

bool ResourceManager::Init()
{
	wchar_t pathBuf[MAX_PATH] = {};
	GetModuleFileName(nullptr, pathBuf, MAX_PATH);
	fs::path parentPath = fs::path(pathBuf).parent_path();
	m_resPath = parentPath.parent_path() / L"build" / L"Resource";
	if(!fs::exists(m_resPath))
		return false;
	RegisterTextures();
	RegisterBrushes();
	RegisterPens();
	RegisterFonts();
	RegisterIconTextures();
	return true;
}
void ResourceManager::RegisterBrushes()
{
	m_brushes[(int)BrushType::Pink] = ::CreateSolidBrush(RGB(255, 0, 255));
	m_brushes[(int)BrushType::Hollow] = (HBRUSH)::GetStockObject(HOLLOW_BRUSH);
	m_brushes[(int)BrushType::CloseActive] = ::CreateSolidBrush(RGB(196, 43, 28));
	m_brushes[(int)BrushType::CloseBtn] = ::CreateSolidBrush(RGB(224, 163, 157));
	m_brushes[(int)BrushType::HpShadow] = ::CreateSolidBrush(RGB(22, 6, 12));
	m_brushes[(int)BrushType::HpBack] = ::CreateSolidBrush(RGB(64, 14, 26));
	m_brushes[(int)BrushType::HpFill] = ::CreateSolidBrush(RGB(232, 28, 52));
	m_brushes[(int)BrushType::HpTag] = ::CreateSolidBrush(RGB(16, 8, 12));
	m_brushes[(int)BrushType::HpAccent] = ::CreateSolidBrush(RGB(255, 255, 255));
	m_brushes[(int)BrushType::ConfettiRed] = ::CreateSolidBrush(RGB(255, 70, 70));
	m_brushes[(int)BrushType::ConfettiYellow] = ::CreateSolidBrush(RGB(255, 214, 0));
	m_brushes[(int)BrushType::ConfettiGreen] = ::CreateSolidBrush(RGB(60, 200, 90));
	m_brushes[(int)BrushType::ConfettiBlue] = ::CreateSolidBrush(RGB(50, 140, 255));
	m_brushes[(int)BrushType::ConfettiOrange] = ::CreateSolidBrush(RGB(255, 140, 0));
	m_brushes[(int)BrushType::ConfettiCyan] = ::CreateSolidBrush(RGB(0, 220, 220));
}

void ResourceManager::RegisterPens()
{
	m_pens[(int)PenType::Hollow] = (HPEN)::GetStockObject(NULL_PEN);
	m_pens[(int)PenType::Green] = ::CreatePen(PS_SOLID, 1, RGB(0, 255, 0));
	m_pens[(int)PenType::Red] = ::CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
	m_pens[(int)PenType::Blue] = ::CreatePen(PS_SOLID, 2, RGB(0, 0, 255));
	m_pens[(int)PenType::Guide] = ::CreatePen(PS_SOLID, 4, RGB(150, 150, 150));
	m_pens[(int)PenType::Paint] = ::CreatePen(PS_SOLID, 8, RGB(0, 0, 0));
	m_pens[(int)PenType::HpOutline] = ::CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
}

void ResourceManager::RegisterFonts()
{
	UINT dpi = ::GetDpiForSystem();
	m_fonts[(int)FontType::CaptionName] = ::CreateFontW(-::MulDiv(10, dpi, DESKTOP_DPI), 0, 0, 0, FW_NORMAL, false, false, false,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH, L"Segoe Fluent Icons");
	m_fonts[(int)FontType::BossName] = ::CreateFontW(-24, 0, 0, 0, FW_BOLD, true, false, false,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH, L"Bahnschrift SemiBold Condensed");
	m_fonts[(int)FontType::Congrats] = ::CreateFontW(-::MulDiv(72, dpi, DESKTOP_DPI), 0, 0, 0, FW_HEAVY, false, false, false,
		HANGUL_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, NONANTIALIASED_QUALITY, DEFAULT_PITCH, L"Malgun Gothic");
}

void ResourceManager::RegisterIconTextures()
{
	HDC mainDC = GET_SINGLE(Core)->GetMainDC();
	HDC bitmapDC = ::CreateCompatibleDC(mainDC);
	vector<IconData>& icons = GET_SINGLE(COMManager)->GetIconData();
	for (size_t i = 0; i < icons.size(); ++i)
	{
		BITMAP bitmap = {};

		::GetObject(icons[i].bitmap, sizeof(BITMAP), &bitmap);

		int wid = bitmap.bmWidth;
		int hei = bitmap.bmHeight;

		ICONINFO iconInfo = {};
		iconInfo.fIcon = true;	//true면 Icon임을 나타내는것임.
		iconInfo.hbmMask = ::CreateBitmap(wid, hei, 1, 1, nullptr); //세번째 인자값은 무조건 1, 마지막은 nullptr
		iconInfo.hbmColor = icons[i].bitmap;
		HICON icon = ::CreateIconIndirect(&iconInfo);

		HBITMAP compBitmap = ::CreateCompatibleBitmap(mainDC, wid, hei);
		HBITMAP old = (HBITMAP)::SelectObject(bitmapDC, compBitmap);
		RECT rt = { 0, 0, wid, hei };
		::FillRect(bitmapDC, &rt, m_brushes[(int)BrushType::Pink]);
		::DrawIconEx(bitmapDC, 0, 0, icon, wid, hei, 0, nullptr, DI_NORMAL);
		::SelectObject(bitmapDC, old);

		::DestroyIcon(icon);
		::DeleteObject(iconInfo.hbmMask);

		auto tex = std::make_unique<Texture>();
		tex->LoadFromBitmap(compBitmap);
		m_textures[L"Icon_" + std::to_wstring(i)] = std::move(tex);
	}
	::DeleteDC(bitmapDC);
}

void ResourceManager::Release()
{
	for (int i = 1; i < (int)PenType::END; ++i)
	{
		::DeleteObject(m_pens[i]);
	}
	for (int i = 1; i < (int)BrushType::END; ++i)
	{
		::DeleteObject(m_brushes[i]);
	}

	for (int i = 0; i < (int)FontType::END; ++i)
	{
		::DeleteObject(m_fonts[i]);
	}

	m_textures.clear();
}

Texture* ResourceManager::GetTexture(const wstring& key) const
{
	auto iter = m_textures.find(key);
	if (iter == m_textures.end())
		return nullptr;
	return iter->second.get();
}

void ResourceManager::RegisterTextures()
{
	LoadTexture(L"Player", L"Texture\\water_player.bmp");
	LoadTexture(L"Player_m", L"Texture\\water_player_m.bmp");
	LoadTexture(L"Player_walk", L"Texture\\water_walk_sheet.bmp");
	LoadTexture(L"Player_splash", L"Texture\\water_splash_sheet.bmp");

	UINT dpi = ::GetDpiForSystem();
	int idleSize = ::MulDiv(120, dpi, DESKTOP_DPI);
	LoadTexture(L"MasterHand_IdleL", L"Texture\\MasterHand\\masterhand_idle_l.bmp", idleSize * 3, idleSize);
	LoadTexture(L"MasterHand_IdleR", L"Texture\\MasterHand\\masterhand_idle_r.bmp", idleSize * 3, idleSize);
	LoadTexture(L"MasterHand_FistL", L"Texture\\MasterHand\\masterhand_fist_l.bmp", idleSize, idleSize);
	LoadTexture(L"MasterHand_FistR", L"Texture\\MasterHand\\masterhand_fist_r.bmp", idleSize, idleSize);
	LoadTexture(L"MasterHand_GrabL", L"Texture\\MasterHand\\masterhand_grab_l.bmp", idleSize, idleSize);
	LoadTexture(L"MasterHand_GrabR", L"Texture\\MasterHand\\masterhand_grab_r.bmp", idleSize, idleSize);
	LoadTexture(L"MasterHand_SwipeL", L"Texture\\MasterHand\\masterhand_swipe_l.bmp", idleSize, idleSize);
	LoadTexture(L"MasterHand_SwipeR", L"Texture\\MasterHand\\masterhand_swipe_r.bmp", idleSize, idleSize);
	LoadTexture(L"MasterHand_Hand", L"Texture\\MasterHand\\masterhand_hand.bmp", idleSize, idleSize);
	LoadTexture(L"Draw_Hand", L"Texture\\MasterHand\\masterhand_hand.bmp", 440, 440);
	LoadTexture(L"MasterHand_ClapL", L"Texture\\MasterHand\\masterhand_clap_l.bmp", idleSize / 2, idleSize);
	LoadTexture(L"MasterHand_ClapR", L"Texture\\MasterHand\\masterhand_clap_r.bmp", idleSize / 2, idleSize);
	for (int i = 1; i <= 4; ++i)
		LoadTexture(L"ScreenCrack_" + std::to_wstring(i), L"Texture\\Crack\\screen_crack_" + std::to_wstring(i) + L".bmp", WINDOW_WIDTH, WINDOW_HEIGHT);
}

void ResourceManager::LoadTexture(const wstring& key, const wstring& path, int width, int height)
{
	fs::path filePath = m_resPath / path;
	auto tex = std::make_unique<Texture>();
	tex->Load(filePath.wstring(), width, height);
	m_textures[key] = std::move(tex);
}

