#pragma once
enum class Layer
{
	BackGround,
	Default,
	BackEffect, // 박민성 추가: 적(쿠파 등)보다 앞, 플레이어·투사체·보스 손보다 뒤에 그리는 연출 (디코 카드)
	Player,
	PlayerBullet,
	PlayerAttack,
	EnemyBullet,
	Enemy,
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
	HpInvincible,
	ConfettiRed,
	ConfettiYellow,
	ConfettiGreen,
	ConfettiBlue,
	ConfettiOrange,
	ConfettiCyan,
	SearchWhite,
	SearchTimer,
	GlitchRed,
	GlitchCyan,
	GlitchBlack,
	GlitchWhite,
	END
};
enum class PenType
{
	Green,
	Red,
	Guide,
	Paint,
	Blue,
	Hollow,
	HpOutline,
	END
};
enum class FontType
{
	CaptionName,
	BossName,
	Congrats,
	Search,
	Dead,
	TitleLogo,
	TitleLogoLast = TitleLogo + 5,
	TitleMenu,
	END
};
enum class HandAnim
{
	Idle,
	Fist,
	Grab,
	Swipe,
	Hand,
	Gun,
	END
};