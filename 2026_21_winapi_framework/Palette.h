#pragma once
#include "Object.h"
class Palette :
    public Object
{
public:
    void Update() override;
    void Render(HDC hdc) override;
    COLORREF GetColor() const { return m_colors[m_select]; }
private:
    Vec2 GetButtonPos(size_t index) const;   // index번째 버튼 중심
private:
    vector<COLORREF> m_colors = {
        RGB(0, 0, 0),       // 검정
        RGB(230, 50, 50),   // 빨강
        RGB(50, 100, 230),  // 파랑
        RGB(50, 180, 80),   // 초록
        RGB(240, 200, 40)   // 노랑
    };
    size_t m_select = 0;
};