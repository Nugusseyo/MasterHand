#pragma once
#include "BossPattern.h"
#include "SteamPatternManager.h"

// 바탕화면의 스팀 아이콘을 집어 와서, 들고 있는 동안 스팀 패턴을 자동재생한다 (팀원 ToggleTest 방식)
class SteamIconPattern :
    public BossPattern
{
protected:
    void OnStart() override;
    void OnUpdate() override;
private:
    void Grab();
    void StartPlay();
    void Play();
    void PlayNext();
    void Return();
private:
    enum class Step { Grab, Play, WaitEnd, Return };
private:
    Step m_step = Step::Grab;
    float m_playTimer = 0.f;  // 스팀 패턴을 더 내보낼 남은 시간
    float m_spawnTimer = 0.f; // 다음 스팀 패턴까지 남은 시간
    float m_interval = 0.f;   // 스팀 패턴 사이 간격 (점점 줄어든다)
    vector<SteamPatternType> m_remaining; // 이번에 아직 안 나온 스팀 패턴 종류
};