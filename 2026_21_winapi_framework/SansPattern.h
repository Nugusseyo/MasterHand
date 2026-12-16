#pragma once
#include "SteamPattern.h"
class Texture;
class SansPattern :
    public SteamPattern
{
public:
    void Render(HDC hdc) override;
protected:
    void OnStart() override;
    void OnUpdate() override;
private:
    void UpdateSansPos();
    void Slam();
    void SpawnBones();
private:
    static constexpr float SANS_SIZE = 512.f;
    static constexpr float FRAME_SIZE = 512.f;
    static constexpr float HEAD_OFFSET = 148.f;
    static constexpr float WAIST_OFFSET = 107.f;
    static constexpr float HIDE_MARGIN = 20.f;
    static constexpr float SPOT_ANGLES[4] = { 90.f, 135.f, -90.f, -135.f };
    static constexpr float SLIDE_TIME = 0.5f;
    static constexpr float IDLE_FRAME_TIME = 0.5f;
    static constexpr float ATTACK_TIME = 4.f;
    static constexpr float ATTACK_FRAME_TIME = 0.1f;
    static constexpr int ATTACK_FRAME_COUNT = 4;
    static constexpr float SLAM_TIME = ATTACK_TIME + ATTACK_FRAME_TIME * 3.f;
    static constexpr float WARN_TIME = 0.8f;
    static constexpr float BONE_TIME = SLAM_TIME + WARN_TIME;
    static constexpr float END_DELAY = 0.5f;
    static constexpr float SLAM_SPEED = 1000.f;
    static constexpr float BONE_AREA = 640.f;
private:
    Texture* m_idleTex = nullptr;
    Texture* m_attackTex = nullptr;
    Texture* m_warnTex = nullptr;
    Vec2 m_edge = {};
    Vec2 m_headDir = {};
    Vec2 m_sansPos = {};
    float m_angle = 0.f;
    float m_outTime = 0.f;
    Vec2 m_warnPos = {};
    bool m_showWarn = false;
};
