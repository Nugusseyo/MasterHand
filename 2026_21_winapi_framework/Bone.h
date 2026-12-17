#pragma once
#include "Object.h"
class Texture;
class Bone :
    public Object
{
public:
    Bone();
    void Update() override;
    void Render(HDC hdc) override;
    void SetFloor(Vec2 floor);
    void OnCollisionEnter(Collider* other) override;
public:
    static constexpr float WIDTH = 32.f;
    static constexpr float HEIGHT = 64.f;
    static constexpr float RISE_TIME = 0.08f;
    static constexpr float HOLD_TIME = 0.4f;
    static constexpr float FALL_TIME = 0.15f;
    static constexpr float LIFE_TIME = RISE_TIME + HOLD_TIME + FALL_TIME;
private:
    static constexpr int DAMAGE = 1;
private:
    Texture* m_tex = nullptr;
    Vec2 m_floor = {};
    float m_timer = 0.f;
};
