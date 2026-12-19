#pragma once
#include "BossPattern.h"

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
    float m_waitTimer = 0.f;
    float m_dir = 1.f;
};