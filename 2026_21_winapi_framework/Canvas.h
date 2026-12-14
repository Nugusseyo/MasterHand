#pragma once
#include "Object.h"
class TraceGuide;
class Palette;
class PhotoReveal;

class Canvas :
    public Object
{
public:
    void Update() override;
    void Render(HDC hdc) override;
    void SetGuide(TraceGuide* guide) { m_guide = guide; }
    void SetPalette(Palette* palette) { m_palette = palette; }
    void SetReveal(PhotoReveal* reveal) { m_reveal = reveal; }
private:
    void PaintAt(Vec2 pos);
private:
    TraceGuide* m_guide = nullptr;
    Palette* m_palette = nullptr;
    PhotoReveal* m_reveal = nullptr; // 있으면 사진도 같이 드러낸다
    Vec2 m_prevPos;
    bool m_drawing = false;
};