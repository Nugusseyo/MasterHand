#pragma once
#include "BossPattern.h"
// 플레이어 위를 따라다니다가 내려찍기를 여러 번 반복한다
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
    void Return();
private:
    enum class Step { Follow, Raise, Down, Return };
private:
    MasterHand* m_hand = nullptr; // 이번에 내려찍을 손
    Step m_step = Step::Follow;
    float m_followTimer = 0.f; // 따라다닐 남은 시간
    int m_slamCount = 0; // 지금까지 찍은 횟수
};