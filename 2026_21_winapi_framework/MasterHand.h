#pragma once
#include "Object.h"

inline const wchar_t* ANIM_NAMES[(int)HandAnim::END] = { L"Idle", L"Fist", L"Grab", L"Swipe", L"Hand", L"Gun" };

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
	void SetGrabAngle(float deg) { m_grabAngle = deg; }
	void SetFlip(bool flip);
	Vec2 GetGrabOffset();

	// 박민성 추가
	void SetDangerous(bool dangerous) { m_dangerous = dangerous; }

	void SetHittable(bool hittable) { m_hittable = hittable; }
	int GetMaxHp() const { return m_maxHp; }
	void OnCollisionEnter(Collider* other) override;
	void OnCollisionStay(Collider* other) override;
	bool TakeDamage(int damage);

	void MoveTo(Vec2 target, float duration);
	bool IsMoving() const { return m_moving; }
	void SetHome(Vec2 home) { m_home = home; }
	Vec2 GetHome() const { return m_home; }
	void MoveHome(float duration) { MoveTo(m_home, duration); }
private:
	void AddFrameAnim(HandAnim anim, const wstring& texKey);
	void CreateHealthBar();

	//ㅂㅁㅅ 추가
	void UpdateMove();
	void HitPlayer(Collider* other);
private:
	static constexpr float HIT_GLITCH_TIME = 0.3f;
private:
	MasterHandAsset* m_asset = nullptr;
	Animator* m_animator = nullptr;
	HandAnim m_anim = HandAnim::END;
	Vec2 m_grabSize = {};
	Texture* m_grabIcon = nullptr;
	float m_grabAngle = 0.f; // 들고 있는 아이콘 기울기 (도)
	bool m_flip = false; // 손 이미지 좌우 반전
	HealthBar* m_healthBar = nullptr;
	int m_maxHp = 1000;
	int m_hp = 1000;

	// ㅂㅁㅅ 추가 
	bool m_dangerous = false; // 플레이어를 때리는 순간.
	bool m_hittable = false; // 플레이어한테 맞는 순간.

	Vec2 m_from = {};
	Vec2 m_to = {};
	float m_moveTime = 0.f;
	float m_moveDuration = 0.f;
	bool m_moving = false;
	Vec2 m_home = {};

};
