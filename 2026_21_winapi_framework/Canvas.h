#pragma once
#include "Object.h"
class TraceGuide;
class Palette;

class Canvas :
    public Object
{
public:
    void Update() override;
    void Render(HDC hdc) override;
    void SetGuide(TraceGuide* guide) { m_guide = guide; }
    void SetPalette(Palette* palette) { m_palette = palette; }
private:
    TraceGuide* m_guide = nullptr;
    Palette* m_palette = nullptr;
    Vec2 m_prevPos;
    bool m_drawing = false;
};