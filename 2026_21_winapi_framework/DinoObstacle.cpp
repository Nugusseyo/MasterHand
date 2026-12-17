#include "pch.h"
#include "DinoObstacle.h"
#include "Player.h"
#include "BoxCollider.h"
#include "ResourceManager.h"

void DinoObstacle::Setup(DinoType type, float floorY, float playerHeight)
{
	ResourceManager* res = GET_SINGLE(ResourceManager);
	m_ptera = type == DinoType::Ptera;
	if (m_ptera)
	{
		m_tex = res->GetTexture(L"Dino_Ptera");
		m_srcSize = { PTERA_W, PTERA_H };
		SetSize(m_srcSize);
		float colliderBottom = floorY - playerHeight - PTERA_GAP;
		SetPos({ WINDOW_WIDTH + PTERA_W / 2.f, colliderBottom - PTERA_H * COLLIDER_RATIO / 2.f });
	}
	else
	{
		bool small = type == DinoType::CactusSmall;
		m_tex = res->GetTexture(small ? L"Dino_CactusSmall" : L"Dino_CactusLarge");
		float w = small ? SMALL_W : LARGE_W;
		float h = small ? SMALL_H : LARGE_H;
		int count = std::rand() % 3 + 1;
		m_srcPos = { w * count * (count - 1) / 2.f, 0.f };
		m_srcSize = { w * count, h };
		SetSize(m_srcSize);
		SetPos({ WINDOW_WIDTH + m_srcSize.x / 2.f, floorY - h / 2.f });
	}
	AddComponent<BoxCollider>(m_srcSize * COLLIDER_RATIO)->SetTrigger(true);
}

void DinoObstacle::Update()
{
	m_timer += fDT;
	Translate({ -SPEED * fDT, 0.f });
	if (m_ptera)
		m_srcPos.x = (int)(m_timer / FRAME_TIME) % 2 * PTERA_W;
	if (GetPos().x + GetSize().x / 2.f < 0.f)
		Destroy();
}

void DinoObstacle::Render(HDC hdc)
{
	Utils::DrawTextureRotated(hdc, m_tex, GetPos(), GetSize(), 0.f, m_srcPos, m_srcSize);
}

void DinoObstacle::OnCollisionEnter(Collider* other)
{
	Player* player = dynamic_cast<Player*>(other->GetOwner());
	if (player)
		player->TakeDamage(DAMAGE);
}
