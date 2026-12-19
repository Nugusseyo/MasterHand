#pragma once
#include "Object.h"
class Texture;

// 디스코드 야바위를 틀리면 총 모양 손이 쏘는 메시지. 쏜 방향으로 기울어진 채 빠르게 날아가서 바닥에 박힌다.
// 박힌 뒤에도 닿으면 데미지를 주고, 지우는 건 패턴이 끝날 때 패턴이 한다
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
    static constexpr int TEXTURE_COUNT = 9; // 쏘는 메시지 캡처 가짓수 (ResourceManager에서도 씀)
private:
    void Stick(Vec2 tip, Vec2 dir);
    void HitPlayer(Collider* other);
private:
    static constexpr int DAMAGE = 1;
private:
    Texture* m_tex = nullptr;
    Vec2 m_velocity = {};
    float m_floorY = 0.f; // 이 높이에 닿으면 박힌다
    bool m_stuck = false;
};
