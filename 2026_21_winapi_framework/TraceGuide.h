#pragma once
#include "Object.h"
class TraceGuide :
    public Object
{
public:
    void Render(HDC hdc) override;
    // path는 도화지 왼쪽 위 기준 좌표 origin은 도화지 왼쪽 위의 화면 좌표
    void SetPath(const vector<Vec2>& path, Vec2 origin);
private:
    vector<Vec2> m_dots; // 점선의 점들
};