#include "pch.h"
#include "PhotoReveal.h"
#include "Texture.h"
#include "Core.h"

PhotoReveal::~PhotoReveal()
{
	::DeleteDC(m_maskDC);
	::DeleteObject(m_maskBit);
}

void PhotoReveal::SetTexture(Texture* tex)
{
	if (tex == nullptr || m_maskDC != nullptr)
		return;
	m_tex = tex;
	int w = tex->GetWidth();
	int h = tex->GetHeight();
	SetSize({ w, h });

	
	m_maskDC = ::CreateCompatibleDC(GET_SINGLE(Core)->GetMainDC());
	m_maskBit = ::CreateBitmap(w, h, 1, 1, nullptr);
	::SelectObject(m_maskDC, m_maskBit);
	// 테두리 없는 흰 원을 찍을 준비
	::SelectObject(m_maskDC, ::GetStockObject(WHITE_BRUSH));
	::SelectObject(m_maskDC, ::GetStockObject(NULL_PEN));

	// 처음엔 전부 검정 = 아무것도 안 보임
	::PatBlt(m_maskDC, 0, 0, w, h, BLACKNESS);
}

void PhotoReveal::Paint(Vec2 pos, float range)
{
	// 화면 좌표 -> 마스크 좌표
	Vec2 local = pos - (GetPos() - GetSize() / 2.f);
	Utils::DrawEllipse(m_maskDC, local, { range * 2.f, range * 2.f });
}

void PhotoReveal::RevealAll()
{
	if (m_tex == nullptr)
		return;
	::PatBlt(m_maskDC, 0, 0, m_tex->GetWidth(), m_tex->GetHeight(), WHITENESS);
}

void PhotoReveal::Render(HDC hdc)
{
	if (m_tex == nullptr)
		return;
	constexpr DWORD KEEP_DEST = 0x00AA0029; // MSDN의 래스터 연산 표에서 찾은 것. 화면을 그대로 두는 연산임 미리 정의된 이름이 없어서 상수로 이름을 붙임
	RECT rt = Utils::MakeRect(GetPos(), GetSize());
	// 흰 곳은 사진 복사, 검은 곳은 그대로
	::MaskBlt(hdc, rt.left, rt.top, m_tex->GetWidth(), m_tex->GetHeight(),
		m_tex->GetTextureDC(), 0, 0,
		m_maskBit, 0, 0, MAKEROP4(SRCCOPY, KEEP_DEST));
}