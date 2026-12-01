#pragma once
#include "Object.h"
class Rigidbody;
class Enemy :
    public Object
{
private:
    Rigidbody* m_rb;
public:
    void FixedUpdate(float dt) override;
    Enemy();
    void Update() override;
    void Render(HDC hdc) override;
    void SetFormation(Object* formation, Vec2 offset);
    void OnCollisionEnter(Collider* other) override;
    void Die(Vec2 dir);
private:
    Vec2 m_slot; // 지난 프레임 내 자리
    Vec2 m_knock; // 밀려나는 속도
    int  m_hp = 3;
    Object* m_formation = nullptr;
    Vec2 m_offset;
    float m_lifeTimer = 1.f;
    bool  m_dying = false;
    //float m_dir = 1.f;
};

