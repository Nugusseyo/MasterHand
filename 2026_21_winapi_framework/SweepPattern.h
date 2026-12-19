#pragma once
#include "BossPattern.h"

// 마당청소: 바닥을 한쪽 끝에서 반대쪽 끝까지 휩쓴다 (왼손 → 오른쪽, 오른손 → 왼쪽)
class SweepPattern :
    public BossPattern
{
protected:
    void OnStart() override;
    void OnUpdate() override;
private:
    void Ready();
    void StartWait();
    void Wait();
    void Sweep();
    void Return();
    void SetHitLower(float lower);
    float GetSweepY() const;
private:
    enum class Step { Ready, Wait, Sweep, Return };
private:
    Step m_step = Step::Ready;
    float m_waitTimer = 0.f; // 쓸기 전에 기다릴 남은 시간
    float m_dir = 1.f;       // 쓰는 방향 (왼손 +1: 오른쪽으로, 오른손 -1: 왼쪽으로)
};