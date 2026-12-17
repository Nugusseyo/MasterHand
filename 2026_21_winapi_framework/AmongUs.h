#pragma once
#include "Object.h"
class Animator;
class AmongUs :
    public Object
{
public:
    AmongUs();
    void Update() override;
    void OnCollisionEnter(Collider* other) override;
public:
    static constexpr float SIZE = 160.f;
    static constexpr float FOOT = 50.f;
private:
    static constexpr float RUN_SPEED = 400.f;
    static constexpr float RUN_FRAME_TIME = 0.1f;
    static constexpr float KILL_FRAME_TIME = 0.2f;
    static constexpr int DAMAGE = 1;
private:
    Animator* m_animator = nullptr;
    bool m_killing = false;
};
