#pragma once
enum class Layer
{
	BackGround,
	Default,
	Enemy,
	Player,
	PlayerBullet,
	EnemyBullet,
	Effect,
	UI,
	END
};

enum class BrushType
{
	Hollow,
	Pink,
	CloseActive,
	CloseBtn,
	HpShadow,
	HpBack,
	HpFill,
	HpTag,
	HpAccent,
	ConfettiRed,
	ConfettiYellow,
	ConfettiGreen,
	ConfettiBlue,
	ConfettiOrange,
	ConfettiCyan,
	END
};
enum class PenType
{
	Hollow,
	Green,
	Red,
	Blue,
	HpOutline,
	END
};
enum class FontType
{
	CaptionName,
	BossName,
	Congrats,
	END
};
enum class HandAnim
{
	Idle,
	Fist,
	Grab,
	Swipe,
	Hand,
	END
};