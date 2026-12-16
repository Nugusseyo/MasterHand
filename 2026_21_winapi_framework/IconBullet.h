#pragma once
#include "Object.h"
class Texture;
class IconBullet :
    public Object
{
public:
    IconBullet();
    void Update() override;
    void Render(HDC hdc) override;
    void OnCollisionEnter(Collider* other) override;
    void Setup(Texture* tex, Vec2 pos, Vec2 velocity);
private:
    Texture* m_tex = nullptr;
    Vec2 m_velocity = {};
    bool m_hitPlayer = false;
};
