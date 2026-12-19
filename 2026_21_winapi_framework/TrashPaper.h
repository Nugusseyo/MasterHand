#pragma once
#include "Object.h"
class Texture;

class TrashPaper :
    public Object
{
public:
    TrashPaper();
    void Update() override;
    void Render(HDC hdc) override;
    void OnCollisionEnter(Collider* other) override;
    void Setup(Vec2 pos, Vec2 velocity, float scale, float drag);
public:
    static constexpr int TEXTURE_COUNT = 4;
private:
    static constexpr int DAMAGE = 1;
private:
    Texture* m_tex = nullptr;
    Vec2 m_velocity = {};
    float m_drag = 0.f;
};
