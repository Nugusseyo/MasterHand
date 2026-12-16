#pragma once
#include "SteamPattern.h"
class AmongUs;
class AmongUsPattern :
    public SteamPattern
{
protected:
    void OnStart() override;
    void OnUpdate() override;
private:
    AmongUs* m_among = nullptr;
};
