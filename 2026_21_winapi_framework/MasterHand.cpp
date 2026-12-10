#include "pch.h"
#include "MasterHand.h"
#include "ResourceManager.h"

MasterHand::MasterHand()
{
	m_handTex = GET_SINGLE(ResourceManager)->GetTexture(L"MasterHand_Hand");
	m_fistTex = GET_SINGLE(ResourceManager)->GetTexture(L"MasterHand_Fist");
	if (m_handTex)
		SetSize({ m_handTex->GetWidth(), m_handTex->GetHeight() });
}

void MasterHand::Render(HDC hdc)
{
	Utils::DrawTexture(hdc, 
		m_fist 
		? m_fistTex 
		: m_handTex
		, GetPos(), GetSize());
}
