#pragma once
#include "Object.h"
class Texture; class Animator;
class Rigidbody;
class Player :
    public Object
{
public:
    Player();
    void Update() override;
    bool StandOnScreenBottom();
    //void Render(HDC hdc) override;
    //void SetScene(Scene* scene) { m_scene = scene; }
private:
    void Fire();
private:
    Rigidbody* m_rb;
    Animator* m_animator;
    float m_fireTimer = 0.f;
    Texture* m_tex;
    //Scene* m_scene;
};

