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

    void TakeDamage(int damage);

    int  GetLostHp() const { return MAX_HP - m_hp; }
private:
    float Move();
    void  MoveX(float distance);
    float GetFacing() const;
    void  Jump(bool onGround);
    void  StartDash(float dirX);
    void  UpdateDash();
    void  UpdateAnimation(float dirX);
    void  Punch();

    void  UpdateHealth();
private:
    Rigidbody* m_rb;
    Animator* m_animator;

    // 체력 관련 변수들
    static constexpr int MAX_HP = 5; ////////// 미정
    int   m_hp = MAX_HP;
    float m_invincibleTimer = 0.f; // 맞은 뒤 무적 남은 시간
    float m_regenTimer = 0.f;

    // 키 바인딩을 위한 변수로 빼두기
    Key m_keyLeft = Key::LEFT;
    Key m_keyRight = Key::RIGHT;
    Key m_keyJump = Key::Z;
    Key m_keyAttack = Key::X;
    Key m_keyDash = Key::C;

    // 펀치
    float  m_punchCooldown = 0.f;
    size_t m_comboStep = 0;      // 지금 몇번째 펀치
    float  m_comboTimer = 0.f;

    // 대쉬 관련 변수들
    float m_dashTimer = 0.f;
    float m_dashCooldown = 0.f;
    float m_dashDir = 1.f;
    bool  m_canDash = true;

    Texture* m_tex;
    //Scene* m_scene;
};