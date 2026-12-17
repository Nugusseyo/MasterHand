#pragma once
#include "Object.h"
class Texture;
class Fireball :
    public Object
{
public:
    Fireball();
    void Update() override;
    void Render(HDC hdc) override;
    void OnCollisionEnter(Collider* other) override;
public:
    static constexpr float LENGTH = 144.f;
    static constexpr float THICK = 48.f;
private:
    static constexpr float FALL_SPEED = 500.f;
    static constexpr float FRAME_TIME = 0.1f;
    static constexpr float FRAME_W = 384.f;
    static constexpr float FRAME_H = 128.f;
    static constexpr float ANGLE = -90.f;
    static constexpr int DAMAGE = 1;
private:
    Texture* m_tex = nullptr;
    float m_timer = 0.f;
};
