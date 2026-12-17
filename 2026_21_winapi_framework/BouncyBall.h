#pragma once
#include "Object.h"
class Texture;
class BouncyBall :
    public Object
{
public:
    BouncyBall();
    void Update() override;
    void Render(HDC hdc) override;
    void OnCollisionEnter(Collider* other) override;
    void Setup(Vec2 pos, Vec2 dir, float floorY);
    bool IsGone() const;
private:
    void Bounce();
private:
    static constexpr float SIZE = 96.f;
    static constexpr float SPEED = 700.f;
    static constexpr float SPIN_SPEED = 360.f;
    static constexpr int MAX_BOUNCE = 10;
    static constexpr float SHAKE_TIME = 0.15f;
    static constexpr float SHAKE_POWER = 8.f;
    static constexpr int DAMAGE = 1;
private:
    Texture* m_tex = nullptr;
    Vec2 m_velocity = {};
    float m_floorY = 0.f;
    int m_bounceCount = 0;
};
