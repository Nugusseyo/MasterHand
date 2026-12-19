#pragma once
#include "SteamPattern.h"
class SpiralPattern :
    public SteamPattern
{
protected:
    void OnStart() override;
    void OnUpdate() override;
private:
    void Fire();
private:
    static constexpr int ARM_COUNT = 3;
    static constexpr float FIRE_INTERVAL = 0.5f;
    static constexpr float TURN_ANGLE = 15.f;
    static constexpr float BULLET_SPEED = 300.f;
    static constexpr float DURATION = 999.f;
private:
    float m_fireTimer = 0.f;
    float m_angle = 0.f;
    int m_iconIndex = 0;
};
