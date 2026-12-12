#pragma once
#include "Object.h"
class Texture;
class HealthBar;
class Animator;
class MasterHandAsset;
class MasterHand : public Object
{
public:
	MasterHand();
	void SetAsset(const MasterHandAsset* asset);
	bool IsRight() const;
	void Update() override;
	void Render(HDC hdc) override;
	void SetAnim(HandAnim anim);
	HandAnim GetAnim() const { return m_anim; }
	void SetHp(int hp);
	int GetHp() const { return m_hp; }
	void SetGrabIcon(Texture* icon) { m_grabIcon = icon; }
	Vec2 GetGrabOffset() const;
private:
	void AddFrameAnim(HandAnim anim, Texture* tex);
	void CreateHealthBar();
private:
	const MasterHandAsset* m_asset = nullptr;
	Animator* m_animator = nullptr;
	HandAnim m_anim = HandAnim::END;
	Vec2 m_grabSize = {};
	Texture* m_grabIcon = nullptr;
	HealthBar* m_healthBar = nullptr;
	int m_maxHp = 100;
	int m_hp = 100;
};
