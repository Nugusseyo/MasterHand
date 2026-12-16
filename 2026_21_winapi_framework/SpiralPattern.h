#pragma once
#include "SteamPattern.h"
class MasterHand;
class SpiralPattern :
    public SteamPattern
{
protected:
    void OnStart() override;
    void OnUpdate() override;
private:
    void Fire();
    MasterHand* PickIdleHand();
    bool IsIdle(MasterHand* hand);
private:
    static constexpr int ARM_COUNT = 6;
    static constexpr float FIRE_INTERVAL = 0.3f;
    static constexpr float TURN_ANGLE = 10.f;
    static constexpr float BULLET_SPEED = 300.f;
    static constexpr float DURATION = 6.f;
private:
    MasterHand* m_hand = nullptr;
    float m_fireTimer = 0.f;
    float m_angle = 0.f;
    int m_iconIndex = 0;
};
