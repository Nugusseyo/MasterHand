#include "pch.h"
#include "ResourceManager.h"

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
}

void ResourceManager::RegisterFonts()
{
	UINT dpi = ::GetDpiForSystem();
	m_fonts[(int)FontType::CaptionIcon] = ::CreateFontW(-::MulDiv(10, dpi, 96), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH, L"Segoe Fluent Icons");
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
	int handW = ::MulDiv(50, dpi, 96);
	int handH = ::MulDiv(70, dpi, 96);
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

