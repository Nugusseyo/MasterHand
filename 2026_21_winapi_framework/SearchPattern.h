#pragma once
#include "SteamPattern.h"
class Texture;
class BouncyBall;
class MasterHand;
class SearchPattern :
    public SteamPattern
{
public:
    void Render(HDC hdc) override;
protected:
    void OnStart() override;
    void OnUpdate() override;
private:
    void PickIcon();
    void UpdateTyping();
    void UpdateChoose();
    void UpdateThrow();
    void Throw(bool success);
    void SpawnObstacle();
    MasterHand* PickIdleHand() const;
    bool IsIdle(MasterHand* hand) const;
    Vec2 GetIconPos() const;
    bool IsMouseOnDesktopIcon() const;
private:
    enum class Step { Typing, Choose, Throw };
private:
    static constexpr float BAR_Y_RATIO = 0.15f;
    static constexpr float TEXT_LEFT = 65.f;
    static constexpr float COVER_LEFT = 55.f;
    static constexpr float COVER_RIGHT = 690.f;
    static constexpr float COVER_MARGIN = 12.f;
    static constexpr float TYPE_INTERVAL = 0.12f;
    static constexpr float RESULT_DELAY = 0.4f;
    static constexpr float CLICK_TIME = 3.f;
    static constexpr float CLICK_MARGIN_RATIO = 0.25f;
    static constexpr float ICON_SIZE = 96.f;
    static constexpr float ICON_GAP = 30.f;
    static constexpr float TIMER_W = 200.f;
    static constexpr float TIMER_H = 6.f;
    static constexpr float TIMER_GAP = 16.f;
    static constexpr float SPAWN_MIN = 1.2f;
    static constexpr float SPAWN_MAX = 2.f;
private:
    Step m_step = Step::Typing;
    float m_stepTime = 0.f;
    wstring m_name;
    int m_iconIndex = -1;
    Texture* m_iconTex = nullptr;
    Texture* m_barTex = nullptr;
    int m_typedCount = 0;
    BouncyBall* m_ball = nullptr;
    bool m_success = false;
    float m_spawnTimer = 0.f;
    float m_floorY = 0.f;
};
