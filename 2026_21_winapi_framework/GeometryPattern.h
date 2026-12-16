#pragma once
#include "SteamPattern.h"
class GeometryCube;
class GeometryPattern :
    public SteamPattern
{
protected:
    void OnStart() override;
    void OnUpdate() override;
private:
    static constexpr float SIZE_RATIO = 1.f / 4.f;
private:
    GeometryCube* m_cube = nullptr;
};
