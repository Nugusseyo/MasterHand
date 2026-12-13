#include "pch.h"
#include "ClapManager.h"
#include "Core.h"
#include "ResourceManager.h"

bool ClapManager::Begin()
{
	if (GET_SINGLE(Core)->GetFakeHwnd() == nullptr)
		return false;
	ResourceManager* res = GET_SINGLE(ResourceManager);
	m_leftTex = res->GetTexture(L"MasterHand_ClapL");
	m_rightTex = res->GetTexture(L"MasterHand_ClapR");
	if (m_leftTex == nullptr || m_rightTex == nullptr)
		return false;

	RECT area = GET_SINGLE(Core)->GetFakeClientRect();
	m_size = { (float)m_leftTex->GetWidth(), (float)m_leftTex->GetHeight() };
	LOGFONTW font = {};
	::GetObjectW(res->GetFont(FontType::Congrats), sizeof(font), &font);
	float textHalf = std::abs(font.lfHeight) * 0.5f;
	m_center = { (area.left + area.right) * 0.5f,
		(area.top + area.bottom) * 0.5f + textHalf + m_size.y * (TEXT_GAP + 0.5f) };
	m_offset = OPEN_GAP * m_size.x;
	m_time = 0.f;
	m_phase = 0.f;
	m_holdTime = 0.f;
	m_frenzy = false;
	m_stutter = false;
	m_frozen = false;
	m_final = false;
	m_playing = true;
	return true;
}

void ClapManager::Play()
{
	Begin();
}

void ClapManager::PlayFrenzy()
{
	if (Begin())
		m_frenzy = true;
}

void ClapManager::FinalClap()
{
	if (!m_playing)
		return;
	m_final = true;
	m_finalTime = 0.f;
	m_finalFrom = m_offset;
}

void ClapManager::Update()
{
	if (!m_playing)
		return;
	if (m_final)
	{
		UpdateFinal();
		return;
	}
	if (m_frozen)
		return;

	m_time += fDT;
	float clapTime = CLAP_TIME;
	if (m_frenzy)
		clapTime = std::max(MIN_CLAP_TIME, CLAP_TIME * std::exp(-SPEED_UP * m_time));
	m_phase += fDT / clapTime;
	if (!m_frenzy && m_phase >= CLAP_COUNT)
	{
		m_playing = false;
		return;
	}

	if (m_stutter)
	{
		m_holdTime -= fDT;
		if (m_holdTime > 0.f)
			return;
		m_holdTime = Utils::RandRange(STUTTER_MIN, STUTTER_MAX);
	}
	float open = std::abs(std::cos(PI * (m_phase - std::floor(m_phase))));
	m_offset = (CLOSE_GAP + (OPEN_GAP - CLOSE_GAP) * open) * m_size.x;
}

void ClapManager::UpdateFinal()
{
	m_finalTime += fDT;
	float openOffset = OPEN_GAP * m_size.x;
	if (m_finalTime < FINAL_OPEN_TIME)
	{
		float t = m_finalTime / FINAL_OPEN_TIME;
		m_offset = m_finalFrom + (openOffset - m_finalFrom) * t;
		return;
	}
	float t = (m_finalTime - FINAL_OPEN_TIME) / FINAL_CLOSE_TIME;
	if (t >= 1.f)
	{
		m_playing = false;
		return;
	}
	m_offset = openOffset + (CLOSE_GAP * m_size.x - openOffset) * t;
}

void ClapManager::Render(HDC hdc)
{
	if (!m_playing)
		return;
	Utils::DrawTexture(hdc, m_leftTex, { m_center.x - m_offset, m_center.y }, m_size);
	Utils::DrawTexture(hdc, m_rightTex, { m_center.x + m_offset, m_center.y }, m_size);
}

void ClapManager::Release()
{
	m_playing = false;
	m_leftTex = nullptr;
	m_rightTex = nullptr;
}
