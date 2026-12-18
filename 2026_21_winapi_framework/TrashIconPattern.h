#pragma once
#include "BossPattern.h"

// 바탕화면의 휴지통 아이콘을 집어 와서, 기울이고 흔들며 종이 쓰레기를 쏟는다
// 화면 끝에서 끝까지 왕복하며 칸마다 [움직이고 → 멈추고 → 탁! 한 번 흔들며 쏟고]를 반복하고(돌아올 땐 그 사이사이),
// 양쪽 위 구석에서 팔을 뒤로 젖혔다가 한 번에 탁! 작은 종이를 흩뿌린다
class TrashIconPattern :
    public BossPattern
{
protected:
    void OnStart() override;
    void OnUpdate() override;
private:
    void Grab();
    void StartToStart();
    void StartPass(bool back);
    void StartStepMove();
    void StartShake();
    void Shake();
    void FinishShake();
    void StartWindUp();
    void StartFlick();
    void Flick();
    void StartToOther();
    void ArriveOther();
    void Return();

    void MoveIconTo(Vec2 iconPos, float duration);
    float GetTravelTime(Vec2 iconPos) const;
    void SetTilt(float facing);
    void DropPaper(Vec2 velocity, float scale, float drag);
    float GetDropX(int index) const;
    Vec2 GetCornerPos() const;
    Vec2 GetMouthPos() const;
private:
    enum class Step { Grab, ToStart, StepMove, Shake, WindUp, Flick, ToOther, Return };
private:
    Step m_step = Step::Grab;
    float m_dir = 1.f;        // 처음 쏟으며 가는 방향 (왼손 +1: 오른쪽으로, 오른손 -1: 왼쪽으로)
    float m_startX = 0.f;     // 시작 쪽 화면 끝 (휴지통 아이콘 x)
    float m_endX = 0.f;       // 반대쪽 화면 끝 (휴지통 아이콘 x)
    float m_facing = 1.f;     // 휴지통 입구가 보는 쪽 (+1 오른쪽 아래, -1 왼쪽 아래)
    float m_tilt = 0.f;       // 흔들기 전 기울기 (도)
    bool m_back = false;      // 돌아오는 순회인가 (1차 위치 사이사이에 쏟는다)
    int m_dropIndex = 0;      // 이번 순회에서 다음에 쏟을 위치 번호
    float m_timer = 0.f;      // 흔들기 / 탁 친 자세의 남은 시간
    bool m_dropped = false;   // 이번 흔들기에서 이미 쏟았나
    Vec2 m_anchor = {};       // 멈춰서 흔들 때 기준 위치
    bool m_otherSide = false; // 반대쪽 구석에서 뿌리는 중인가
};
