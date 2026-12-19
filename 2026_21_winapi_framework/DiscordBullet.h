#pragma once
#include "Object.h"
class Texture;

class DiscordBullet :
    public Object
{
public:
    DiscordBullet();
    void Update() override;
    void Render(HDC hdc) override;
    void OnCollisionEnter(Collider* other) override;
    void OnCollisionStay(Collider* other) override;
    void Setup(int textureIndex, Vec2 pos, Vec2 velocity, float floorY);
public:
    static constexpr int TEXTURE_COUNT = 9;
private:
    void Stick(Vec2 tip, Vec2 dir);
    void HitPlayer(Collider* other);
private:
    static constexpr int DAMAGE = 1;
private:
    Texture* m_tex = nullptr;
    Vec2 m_velocity = {};
    float m_floorY = 0.f;
    bool m_stuck = false;
};
