#pragma once
#include "Object.h"

constexpr const wchar_t* ANIM_NAMES[(int)HandAnim::END] = { L"Idle", L"Fist", L"Grab", L"Swipe", L"Hand" };

class Texture;
class HealthBar;
class Animator;
class MasterHandAsset;
class MasterHand : public Object
{
public:
	MasterHand();
	void SetAsset(MasterHandAsset* asset);
	bool IsRight();
	void Update() override;
	void Render(HDC hdc) override;
	void SetAnim(HandAnim anim);
	HandAnim GetAnim() { return m_anim; }
	void SetHp(int hp);
	int GetHp() { return m_hp; }
	void ShowHealthBar();
	void SetGrabIcon(Texture* icon) { m_grabIcon = icon; }
	Vec2 GetGrabOffset();

	// 박민성 추가
	void MoveTo(Vec2 target, float duration);
	bool IsMoving() const { return m_moving; }
	void SetHome(Vec2 home) { m_home = home; }
	void MoveHome(float duration) { MoveTo(m_home, duration); }
private:
	void AddFrameAnim(HandAnim anim, Texture* tex);
	void CreateHealthBar();

	//ㅂㅁㅅ 추가
	void UpdateMove();
private:
	MasterHandAsset* m_asset = nullptr;
	Animator* m_animator = nullptr;
	HandAnim m_anim = HandAnim::END;
	Vec2 m_grabSize = {};
	Texture* m_grabIcon = nullptr;
	HealthBar* m_healthBar = nullptr;
	int m_maxHp = 100;
	int m_hp = 100;

	// ㅂㅁㅅ 추가 
	Vec2 m_from = {};
	Vec2 m_to = {};
	float m_moveTime = 0.f;
	float m_moveDuration = 0.f;
	bool m_moving = false;
	Vec2 m_home = {};
};
