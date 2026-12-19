#include "pch.h"
#include "Animation.h"
#include "Animator.h"
#include "Object.h"
#include "Texture.h"
Animation::Animation(Animator* animator, Texture* tex, 
	Vec2 lt, Vec2 size, Vec2 step, 
	int count, float frameTime, bool loop)
	: m_animator(animator)
	, m_tex(tex)
	, m_lt(lt)
	, m_size(size)
	, m_step(step)
	, m_count(std::max(count,1))
	, m_frameTime(std::max(frameTime, 0.001f))
	, m_loop(loop)
{
	//m_frameEvents.reserve(m_count);
	m_frameEvents.resize(m_count);
}
void Animation::Reset()
{
	m_frameIndex = 0;
	m_timer = 0.f;
	m_finished = false;
	if (m_startEvent)
		m_startEvent();
	if (IsCurrent())
		EnterFrame(0);
}


void Animation::Update()
{
	if (m_finished || m_frameTime <= 0.f)
		return;

	m_timer += fDT;

	while (m_timer >= m_frameTime)
	{
		m_timer -= m_frameTime;

		if (m_frameIndex + 1 < m_count)
		{
			++m_frameIndex;
		}
		else
		{
			if (!m_loop)
				m_finished = true;
			if (m_endEvent)
				m_endEvent();
			if (m_finished || !IsCurrent())
				return;
			m_frameIndex = 0;
		}

		EnterFrame(m_frameIndex);

		if (!IsCurrent())
			return;
	}
}


void Animation::Render(HDC hdc)
{
	if (m_tex == nullptr)
		return;
	Object* owner = m_animator->GetOwner();
	bool isFlip = m_animator->GetFlipX();
	// 원본에서 읽을 곳: 지금 칸 = 첫 칸 + step × 몇 번째
	int sx = (int)(m_lt.x + m_step.x * m_frameIndex);
	int sy = (int)(m_lt.y + m_step.y * m_frameIndex);
	int sw = (int)m_size.x;
	int sh = (int)m_size.y;
	// 박민성 추가: 오브젝트가 기울어져 있으면 돌려서 그린다 (각도가 0이면 아래 원래 방식 그대로)
	if (owner->GetAngle() != 0.f)
	{
		RenderRotated(hdc, sx, sy, sw, sh, isFlip);
		return;
	}
	if (isFlip)
		sx = m_tex->GetWidth() -( sx + sw);
	RECT r = Utils::MakeRect(owner->GetPos(), owner->GetSize());
	::TransparentBlt(hdc, r.left, r.top, r.right - r.left, r.bottom - r.top,
		m_tex->GetTextureDC(isFlip), sx, sy, sw, sh, RGB(255, 0, 255));
}

// 박민성 추가: PlgBlt로 오브젝트 각도만큼 돌려 그린다. 좌우 반전은 꼭짓점 순서를 바꿔서 한다 (마스크는 원본 그대로 쓴다)
void Animation::RenderRotated(HDC hdc, int sx, int sy, int sw, int sh, bool flip)
{
	Object* owner = m_animator->GetOwner();
	float rad = DegToRad(owner->GetAngle());
	Vec2 pos = owner->GetPos();
	Vec2 half = owner->GetSize() / 2.f;
	float left = flip ? half.x : -half.x; // 반전이면 원본의 왼쪽 끝이 오른쪽에 온다
	Vec2 lt = pos + Vec2{ left, -half.y }.Rotated(rad);
	Vec2 rt = pos + Vec2{ -left, -half.y }.Rotated(rad);
	Vec2 lb = pos + Vec2{ left, half.y }.Rotated(rad);
	POINT points[3] = { {(LONG)lt.x, (LONG)lt.y}, {(LONG)rt.x, (LONG)rt.y}, {(LONG)lb.x, (LONG)lb.y} };
	::PlgBlt(hdc, points, m_tex->GetTextureDC(), sx, sy, sw, sh, m_tex->GetMask(), sx, sy);
}


void Animation::AddFrameEvent(int frame, std::function<void()> fn)
{
	if (frame < 0 || frame >= m_count)
		return;
	m_frameEvents[frame] = std::move(fn);
}

void Animation::EnterFrame(int frame)
{
	if (m_frameEvents[frame])
		m_frameEvents[frame]();
}

bool Animation::IsCurrent() const
{
	return m_animator->GetCurrent() == this;
}
