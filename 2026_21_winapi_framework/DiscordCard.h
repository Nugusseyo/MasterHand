#pragma once
#include "Object.h"
class Texture;

class DiscordCard :
    public Object
{
public:
    enum class Mark { None, Hover, Answer, Correct, Wrong };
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
    Texture* m_face = nullptr;
    Texture* m_cover = nullptr;
    bool m_correct = false;
    bool m_covered = false;

    Mark m_mark = Mark::None;
    float m_markTime = 0.f;

    Vec2 m_from = {};
    Vec2 m_to = {};
    int m_depth = 0;
    float m_progress = 0.f;
    float m_time = 0.f;
    float m_duration = 0.f;
    bool m_moving = false;
};
