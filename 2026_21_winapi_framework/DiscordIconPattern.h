#pragma once
#include "IconPattern.h"
class DiscordCard;
class DiscordBullet;

class DiscordIconPattern :
    public IconPattern
{
public:
    void Render(HDC hdc) override;
    bool UsesScreenCenter() const override { return true; }
protected:
    void OnStart() override;
    void OnUpdate() override;
private:
    void Grab();
    void SpawnCards();
    void CoverCards();
    void StartShuffle();
    void Shuffle();
    void Choose();
    void TimeOver();
    void RevealAll();
    void EndReveal();
    void StartAim();
    void Aim();
    void FacePlayer();
    void Fire();
    Vec2 GetMuzzlePos() const;
    void ClearCards();
    void ClearBullets();
    void Return();
    bool Tick();
    void RenderChooseTimer(HDC hdc);
    static int PickExceptLast(int count, int& last);
private:
    enum class Step { Grab, Show, Cover, Shuffle, Choose, PickReveal, RevealAll, Aim, AfterShot, Return };
    enum class Formation { RingCW, RingCCW, BlockCW, BlockCCW, SwapColumn, SwapRow, END };
    static constexpr int CARD_COUNT = 8;
private:
    static int GetDest(Formation formation, int slot);
    static int StepRing(int row, int col, int rowCount, int dir);
private:
    Step m_step = Step::Grab;
    DiscordCard* m_cards[CARD_COUNT] = {};
    Vec2 m_slots[CARD_COUNT] = {};
    DiscordCard* m_picked = nullptr;
    vector<DiscordBullet*> m_bullets;
    Vec2 m_anchor = {};
    Vec2 m_aimPos = {};
    Vec2 m_aimDir = {};
    float m_facing = 1.f;
    float m_timer = 0.f;
    float m_moveTime = 0.f;
    int m_count = 0;
    int m_lastFormation = -1;
    int m_lastBullet = -1;
};
