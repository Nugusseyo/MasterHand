#pragma once
#include "SteamPattern.h"
class Bowser;
class BowserPattern :
    public SteamPattern
{
protected:
    void OnStart() override;
    void OnUpdate() override;
private:
    void UpdateBowserPos();
    void PushPlayer();
    Vec2 Jump(Vec2 from, Vec2 to, float rate) const;
    void UpdateFire();
    void SpawnFire();
private:
    static constexpr float PEEK_RATIO = 0.25f;
    static constexpr float WALL_RATIO = 0.4f;
    static constexpr float OUT_MARGIN = 20.f;
    static constexpr float WAIT_TIME = 3.f;
    static constexpr float JUMP_TIME = 1.f;
    static constexpr float JUMP_HEIGHT = 400.f;
    static constexpr float FIRE_TIME = WAIT_TIME + JUMP_TIME;
    static constexpr float FIRE_DURATION = 15.f;
    static constexpr float LEAVE_TIME = FIRE_TIME + FIRE_DURATION;
    static constexpr float START_INTERVAL = 0.6f;
    static constexpr float END_INTERVAL = 0.2f;
    static constexpr float SHAKE_TIME = 0.3f;
    static constexpr float SHAKE_POWER = 15.f;
private:
    Bowser* m_bowser = nullptr;
    float m_side = 1.f;
    float m_wallHalf = 0.f;
    Vec2 m_peekPos = {};
    Vec2 m_landPos = {};
    Vec2 m_outPos = {};
    float m_fireTimer = 0.f;
    bool m_landed = false;
};
