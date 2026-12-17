#pragma once
#include "Object.h"
class Texture;
enum class DinoType
{
    CactusSmall,
    CactusLarge,
    Ptera,
    END
};
class DinoObstacle :
    public Object
{
public:
    void Update() override;
    void Render(HDC hdc) override;
    void OnCollisionEnter(Collider* other) override;
    void Setup(DinoType type, float floorY, float playerHeight);
private:
    static constexpr float SPEED = 600.f;
    static constexpr float FRAME_TIME = 0.25f;
    static constexpr float SMALL_W = 34.f;
    static constexpr float SMALL_H = 70.f;
    static constexpr float LARGE_W = 50.f;
    static constexpr float LARGE_H = 100.f;
    static constexpr float PTERA_W = 92.f;
    static constexpr float PTERA_H = 80.f;
    static constexpr float PTERA_GAP = 16.f;
    static constexpr float COLLIDER_RATIO = 0.8f;
    static constexpr int DAMAGE = 1;
private:
    Texture* m_tex = nullptr;
    Vec2 m_srcPos = {};
    Vec2 m_srcSize = {};
    bool m_ptera = false;
    float m_timer = 0.f;
};
