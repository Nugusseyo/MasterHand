#pragma once
#include "Object.h"
class Animator;
class Bowser :
    public Object
{
public:
    Bowser();
    void Setup(float size, bool flip);
private:
    static constexpr float FRAME_TIME = 0.2f;
private:
    Animator* m_animator = nullptr;
};
