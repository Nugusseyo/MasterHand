#pragma once
#include "Object.h"
class Animator;
class Splash : public Object
{
public:
	Splash();
	void Update() override;
private:
	Animator* m_anim = nullptr;
};

