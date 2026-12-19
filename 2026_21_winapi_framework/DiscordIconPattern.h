#pragma once
#include "IconPattern.h"
class DiscordCard;
class DiscordBullet;

// 바탕화면의 디스코드 아이콘을 집어 와서 메시지 야바위를 시킨다.
// 정답 메시지를 고르면 그대로 끝나고, 틀리면 손이 총 모양이 되어 조준했다가 메시지를 쏜다
class DiscordIconPattern :
    public IconPattern
{
public:
    void Render(HDC hdc) override; // 조준선
    bool UsesScreenCenter() const override { return true; } // 메시지 카드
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
    float GetFloorY() const;
    void ClearCards();
    void ClearBullets();
    void Return();
    bool Tick(); // 타이머를 줄이고 다 됐으면 true
    void RenderChooseTimer(HDC hdc);
    static int PickExceptLast(int count, int& last);
private:
    enum class Step { Grab, Show, Cover, Shuffle, Choose, PickReveal, RevealAll, Aim, AfterShot, Return };
    enum class Formation { RingCW, RingCCW, BlockCW, BlockCCW, SwapColumn, SwapRow, END }; // 섞을 때 바꾸는 대형
    static constexpr int CARD_COUNT = 8;
private:
    static int GetDest(Formation formation, int slot); // 대형을 바꿀 때 slot 자리 카드가 갈 자리
    static int StepRing(int row, int col, int rowCount, int dir);
private:
    Step m_step = Step::Grab;
    DiscordCard* m_cards[CARD_COUNT] = {}; // 자리 순서대로 (자리를 바꾸면 배열 안에서도 바꾼다)
    Vec2 m_slots[CARD_COUNT] = {};         // 카드가 놓이는 자리 (위에서부터 2장씩)
    DiscordCard* m_picked = nullptr;
    vector<DiscordBullet*> m_bullets;      // 땅에 박힌 총알 (패턴이 끝날 때 한꺼번에 지운다)
    Vec2 m_anchor = {};       // 섞는 동안 손이 지휘하듯 까딱이는 기준 위치
    Vec2 m_aimPos = {};       // 총 쏠 때 손이 서 있는 제자리 (반동 뒤 돌아올 곳)
    Vec2 m_aimDir = {};       // 총알이 날아갈 방향
    float m_facing = 1.f;     // 총구가 보는 쪽 (+1 오른쪽, -1 왼쪽). 손은 여기서 플레이어 쪽으로 더 기운다
    float m_timer = 0.f;
    float m_moveTime = 0.f;   // 이번 대형 이동에 걸리는 시간 (뒤로 갈수록 빨라진다)
    int m_count = 0;          // 섞은 횟수, 쏜 횟수
    int m_lastFormation = -1; // 바로 전에 쓴 대형 (같은 대형이 연달아 나오지 않게)
    int m_lastBullet = -1;    // 바로 전에 쏜 메시지 (같은 메시지가 연달아 나오지 않게)
};
