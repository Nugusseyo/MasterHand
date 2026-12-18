#include "pch.h"
#include "ClapManager.h"
#include "Core.h"
#include "ResourceManager.h"
#include "SoundManager.h"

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
	m_center = { (area.left + area.right) * 0.5f, area.top + (area.bottom - area.top) * Y_RATIO };
	m_offset = OPEN_GAP * m_size.x;
	m_clapTime = CLAP_TIME;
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
	if (Begin())
		GET_SINGLE(SoundManager)->Play("Clap");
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

	if (m_frenzy)
		m_clapTime = std::max(MIN_CLAP_TIME, m_clapTime - m_clapTime * (SPEED_UP * fDT));
	m_phase += fDT / m_clapTime;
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
	float prevTime = m_finalTime;
	m_finalTime += fDT;
	float openOffset = OPEN_GAP * m_size.x;
	if (m_finalTime < FINAL_OPEN_TIME)
	{
		float t = m_finalTime / FINAL_OPEN_TIME;
		m_offset = m_finalFrom + (openOffset - m_finalFrom) * t;
		return;
	}
	float t = (m_finalTime - FINAL_OPEN_TIME) / FINAL_CLOSE_TIME;
	if (t < 1.f)
	{
		m_offset = openOffset + (CLOSE_GAP * m_size.x - openOffset) * t;
		return;
	}
	m_offset = CLOSE_GAP * m_size.x;
	float clapTime = FINAL_OPEN_TIME + FINAL_CLOSE_TIME;
	if (prevTime < clapTime)
		GET_SINGLE(SoundManager)->Play("LastClap");
	if (m_finalTime >= clapTime + FINAL_HOLD_TIME)
		m_playing = false;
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
