#pragma once
#include "BossPattern.h"
// 한 손으로 내려찍고 제자리로 돌아간다
class SlamPattern :
    public BossPattern
{
protected:
    void OnStart() override;
    void OnUpdate() override;
private:
    enum class Step { Down, Return };
private:
    MasterHand* m_hand = nullptr; // 이번에 내려찍을 손
    Step m_step = Step::Down;
};