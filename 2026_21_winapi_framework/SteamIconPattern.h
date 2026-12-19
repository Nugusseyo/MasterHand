#pragma once
#include "IconPattern.h"
#include "SteamPatternManager.h"

class SteamIconPattern :
    public IconPattern
{
protected:
    void OnStart() override;
    void OnUpdate() override;
private:
    void Grab();
    void StartPlay();
    void Play();
    void PlayNext();
private:
    enum class Step { Grab, Play };
private:
    Step m_step = Step::Grab;
    float m_spawnTimer = 0.f;
    float m_interval = 0.f;
};