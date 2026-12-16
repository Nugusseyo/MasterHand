#pragma once
#include "Object.h"
class Texture;
class GeometryCube :
    public Object
{
public:
    GeometryCube();
    void Update() override;
    void Render(HDC hdc) override;
    void OnCollisionEnter(Collider* other) override;
    void Setup(float size, float floorY);
private:
    static constexpr float MOVE_SPEED = 400.f;
    static constexpr float JUMP_HEIGHT = 300.f;
    static constexpr float AIR_TIME = 0.8f;
    static constexpr float SPIN_ANGLE = 180.f;
private:
    Texture* m_tex = nullptr;
    float m_floorY = 0.f;
    float m_timer = 0.f;
    bool m_hitPlayer = false;
};
