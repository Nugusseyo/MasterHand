#pragma once
#include "Object.h"
class Fist :
    public Object
{
public:
    Fist();
    void Update() override;
    void Render(HDC hdc) override;
    void SetOwner(Object* owner, Vec2 dir);
    void SetPunch(float range, float time);
    void OnCollisionEnter(Collider* other) override;
private:
    Object* m_owner = nullptr;
    Vec2  m_dir;

    float m_timer = 0.f;
    float m_range = 20.f;
    float m_time = 0.2f;
};