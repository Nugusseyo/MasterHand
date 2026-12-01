#include "pch.h"
#include "Bullet.h"
#include "CircleCollider.h"
Bullet::Bullet()
{
	// 밀어내기 하지 않고 알림만 받기
	AddComponent<CircleCollider>()->SetTrigger(true);
}
void Bullet::Update()
{
	Translate(m_velocity * fDT);
	//if (GetPos().y + GetSize().y / 2 < 0.f)
	if (IsOutOfBounds())
		//	SetActive(false);
		Destroy();
}

void Bullet::Render(HDC hdc)
{
	//HBRUSH brush = ::CreateSolidBrush(RGB(255, 0, 0));
	//HBRUSH oldbrush = (HBRUSH)::SelectObject(hdc, brush);
	Utils::DrawEllipse(hdc, GetPos(), GetSize());
	//::DeleteObject(brush);
}

bool Bullet::IsOutOfBounds() const
{
	Vec2 pos = GetPos();
	Vec2 half = GetSize() / 2.f;
	return pos.x + half.x < 0.f || pos.x - half.x > WINDOW_WIDTH
		|| pos.y + half.y < 0.f || pos.y - half.y > WINDOW_HEIGHT;
}
