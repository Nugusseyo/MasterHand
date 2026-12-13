#pragma once

struct Piece
{
	Vec2 pos;
	Vec2 velocity;
	Vec2 size;
	BrushType brush;
};

class ConfettiManager
{
	DECLARE_SINGLE(ConfettiManager);
public:
	void Fire();
	void ShowCongrats();
	void Update();
	void Render(HDC hdc);
	void Release();
private:
	void Shoot(Vec2 origin, float dirX);
	void RenderCongrats(HDC hdc);
private:
	static constexpr int PIECE_COUNT = 70;
	static constexpr float GRAVITY = 1.5f;
	static constexpr float DRAG = 2.8f;
	static constexpr float CONGRATS_TIME = 3.f;
	static constexpr const wchar_t* CONGRATS_TEXT = L"축하합니다!";
private:
	vector<Piece> m_pieces;
	RECT m_area = {};
	RECT m_congratsArea = {};
	float m_congratsTime = 0.f;
};