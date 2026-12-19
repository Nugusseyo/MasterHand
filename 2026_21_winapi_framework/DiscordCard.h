#pragma once
#include "Object.h"
class Texture;

// 디스코드 야바위에 쓰는 메시지 창 한 장. 가려지면 디스코드 로고만 보인다.
// 자리를 옮길 땐 앞(크게)이나 뒤(작고 어둡게)로 지나가서 겹쳐도 어느 카드인지 따라갈 수 있다
class DiscordCard :
    public Object
{
public:
    enum class Mark { None, Hover, Answer, Correct, Wrong }; // 카드 위에 그리는 표시
public:
    void Update() override;
    void Render(HDC hdc) override;
    void Setup(Texture* face, bool correct, Vec2 pos);
    void MoveTo(Vec2 target, float duration, int depth);
    void SetCovered(bool covered) { m_covered = covered; }
    void SetMark(Mark mark);
    bool IsCorrect() const { return m_correct; }
    bool Contains(Vec2 point) const;
private:
    float GetScale() const;
    float GetShakeX() const;
    void DrawMark(HDC hdc, Vec2 pos, Vec2 size) const;
private:
    Texture* m_face = nullptr;  // 메시지 캡처
    Texture* m_cover = nullptr; // 가렸을 때 보이는 디스코드 로고
    bool m_correct = false;
    bool m_covered = false;

    Mark m_mark = Mark::None;
    float m_markTime = 0.f; // 표시가 붙은 지 지난 시간 (통통 튀기, 흔들기에 쓴다)

    Vec2 m_from = {};
    Vec2 m_to = {};
    int m_depth = 0;  // 지나가는 깊이 (+1 앞, -1 뒤, 0 겹치지 않음)
    float m_progress = 0.f; // 이동 진행도 (0~1)
    float m_time = 0.f;
    float m_duration = 0.f;
    bool m_moving = false;
};
