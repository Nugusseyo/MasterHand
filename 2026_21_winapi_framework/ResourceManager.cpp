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
	m_brushes[(int)BrushType::CloseInactive] = ::CreateSolidBrush(RGB(224, 163, 157));
}

void ResourceManager::RegisterPens()
{
	m_pens[(int)PenType::Hollow] = (HPEN)::GetStockObject(NULL_PEN);
	m_pens[(int)PenType::Green] = ::CreatePen(PS_SOLID, 1, RGB(0, 255, 0));
	m_pens[(int)PenType::Red] = ::CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
	m_pens[(int)PenType::Blue] = ::CreatePen(PS_SOLID, 2, RGB(0, 0, 255));
	m_pens[(int)PenType::Guide] = ::CreatePen(PS_SOLID, 4, RGB(150, 150, 150));
	m_pens[(int)PenType::Paint] = ::CreatePen(PS_SOLID, 8, RGB(0, 0, 0));
}

void ResourceManager::RegisterFonts()
{
	UINT dpi = ::GetDpiForSystem();
	m_fonts[(int)FontType::CaptionIcon] = ::CreateFontW(-::MulDiv(10, dpi, DESKTOP_DPI), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH, L"Segoe Fluent Icons");
}

void ResourceManager::RegisterIconTextures()
{
	HDC mainDC = GET_SINGLE(Core)->GetMainDC();
	vector<IconData>& icons = GET_SINGLE(COMManager)->GetIconData();
	for (size_t i = 0; i < icons.size(); ++i)
	{
		if (icons[i].bitmap == nullptr)
			continue;

		DIBSECTION ds = {};
		::GetObject(icons[i].bitmap, sizeof(DIBSECTION), &ds);
		if (ds.dsBm.bmBits == nullptr || ds.dsBm.bmBitsPixel != 32)
			continue;

		BITMAPINFO bi = {};
		bi.bmiHeader = ds.dsBmih;
		bi.bmiHeader.biCompression = BI_RGB;
		void* bits = nullptr;
		HBITMAP canvas = ::CreateDIBSection(mainDC, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
		if (canvas == nullptr)
			continue;

		const BYTE* srcPx = (const BYTE*)ds.dsBm.bmBits;
		BYTE* dstPx = (BYTE*)bits;
		int count = ds.dsBm.bmWidth * ds.dsBm.bmHeight;
		for (int p = 0; p < count * 4; p += 4)
		{
			int a = srcPx[p + 3];
			dstPx[p + 0] = (BYTE)((srcPx[p + 0] * a + 255 * (255 - a)) / 255);
			dstPx[p + 1] = (BYTE)((srcPx[p + 1] * a) / 255);
			dstPx[p + 2] = (BYTE)((srcPx[p + 2] * a + 255 * (255 - a)) / 255);
			dstPx[p + 3] = 0;
		}

		auto tex = std::make_unique<Texture>();
		tex->LoadFromBitmap(canvas);
		m_textures[L"Icon_" + std::to_wstring(i)] = std::move(tex);
	}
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
	int handW = ::MulDiv(50, dpi, DESKTOP_DPI);
	int handH = ::MulDiv(70, dpi, DESKTOP_DPI);
	LoadTexture(L"MasterHand_Hand", L"Texture\\MasterHand\\masterhand_hand.bmp", handW, handH);
	LoadTexture(L"MasterHand_Fist", L"Texture\\MasterHand\\masterhand_fist.bmp", handW, handH);
}

void ResourceManager::LoadTexture(const wstring& key, const wstring& path, int width, int height)
{
	fs::path filePath = m_resPath / path;
	auto tex = std::make_unique<Texture>();
	tex->Load(filePath.wstring(), width, height);
	m_textures[key] = std::move(tex);
}

