#pragma once
#include "Object.h"
class Texture;
class MasterHand : public Object
{
public:
	MasterHand();
	void Render(HDC hdc) override;
	void SetFist(bool fist) { m_fist = fist; }
private:
	Texture* m_handTex = nullptr;
	Texture* m_fistTex = nullptr;
	bool m_fist = false;
};
