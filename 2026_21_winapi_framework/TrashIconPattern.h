#pragma once
#include "IconPattern.h"

class TrashIconPattern :
    public IconPattern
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
    float m_dir = 1.f;
    float m_startX = 0.f;
    float m_endX = 0.f;
    float m_facing = 1.f;
    float m_tilt = 0.f;
    bool m_back = false;
    int m_dropIndex = 0;
    float m_timer = 0.f;
    bool m_dropped = false;
    Vec2 m_anchor = {};
    bool m_otherSide = false;
};
