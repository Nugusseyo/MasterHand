#pragma once
#include "Object.h"
class Texture;
class HealthBar;
class MasterHand : public Object
{
public:
	MasterHand();
	void Update() override;
	void Render(HDC hdc) override;
	void SetFist(bool fist) { m_fist = fist; }
	void SetHp(int hp);
	int GetHp() const { return m_hp; }
private:
	Texture* m_handTex = nullptr;
	Texture* m_fistTex = nullptr;
	HealthBar* m_healthBar = nullptr;
	int m_maxHp = 100;
	int m_hp = 100;
	bool m_fist = false;
};
