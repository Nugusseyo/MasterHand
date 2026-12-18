#pragma once
#include "Object.h"
class Texture;

// 휴지통에서 쏟아지는 구겨진 종이. 중력으로 떨어지다가 화면 맨 아래에 닿으면 사라진다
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
    static constexpr int TEXTURE_COUNT = 4; // 종이 모양 가짓수 (ResourceManager에서도 씀)
private:
    static constexpr int DAMAGE = 1;
private:
    Texture* m_tex = nullptr;
    Vec2 m_velocity = {};
    float m_drag = 0.f; // 공기저항 (클수록 빨리 느려져서 팔랑팔랑 떨어진다)
};
