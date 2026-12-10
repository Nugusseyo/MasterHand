#pragma once
#include "Texture.h"
class ResourceManager
{
	DECLARE_SINGLE(ResourceManager);
public:
	bool Init();
	void Release();
public:
	const fs::path& GetResPath() const { return m_resPath; }
	Texture* GetTexture(const wstring& key) const;
	HBRUSH GetBrush(BrushType type) const { return m_brushes[(int)type]; }
	HPEN GetPen(PenType type) const { return m_pens[(int)type]; }
	HFONT GetFont(FontType type) const { return m_fonts[(int)type]; }
private:
	void RegisterTextures();
	void LoadTexture(const wstring& key, const wstring& path, int width = 0, int height = 0);
	void RegisterBrushes();
	void RegisterPens();
	void RegisterFonts();
	void RegisterIconTextures();
private:
	HPEN m_pens[(int)PenType::END] = {};
	HBRUSH m_brushes[(int)BrushType::END] = {};
	HFONT m_fonts[(int)FontType::END] = {};
	fs::path m_resPath;
	std::unordered_map<wstring, std::unique_ptr<Texture>> m_textures;
};

