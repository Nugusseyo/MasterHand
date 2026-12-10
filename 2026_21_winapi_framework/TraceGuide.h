#pragma once
#include "Object.h"
class TraceGuide :
    public Object
{
public:
    void Render(HDC hdc) override;
    // path는 도화지 왼쪽 위 기준 좌표 origin은 도화지 왼쪽 위의 화면 좌표
    void SetPath(const vector<Vec2>& path, Vec2 origin);
    // pos 근처 range 안에 있는 점들을 칠함으로 표시
    void Paint(Vec2 pos, float range, COLORREF color);
    float GetProgress() const;
private:
    void AddLine(Vec2 from, Vec2 to);
    void RenderGuide(HDC hdc); // 회색 점선
    void RenderPainted(HDC hdc); // 칠해진 곳 실선
private:
    vector<Vec2> m_dots; // 점선의 점들

    // m_dots와 같은 순서
    vector<bool> m_painted; // 점마다 칠해졌나
    vector<COLORREF> m_dotColors; // 점마다 칠해진 색
};