#pragma once
#include "BossPattern.h"

class SlamPattern :
    public BossPattern
{
protected:
    void OnStart() override;
    void OnUpdate() override;
private:
    void StartFollow();
    void Follow();
    void Raise();
    void Down();
    void Land();
    void StartStuck();
    void Stuck();
    void Return();
private:
    enum class Step { Follow, Raise, Down, Stuck, Return };
private:
    Step m_step = Step::Follow;
    float m_followTimer = 0.f; // 따라다닐 남은 시간
    int m_slamCount = 0; // 지금까지 찍은 횟수
    float m_stuckTimer = 0.f; // 박혀 있을 남은 시간
    Vec2 m_stuckPos = {}; // 박힌 자리 (흔들림의 중심)
};