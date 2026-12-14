#pragma once
#include "Object.h"
class Texture;
// 마스크에 칠한 곳만 사진이 보이는 오브젝트
class PhotoReveal : 
    public Object // 여기서 Reveal은 "드러내다" 라는 뜻을 가지고 있어! :nerd: 
{
public:
    ~PhotoReveal() override;
    void Render(HDC hdc) override;
    void SetTexture(Texture* tex);
    void Paint(Vec2 pos, float range);
    void RevealAll();
private:
    Texture* m_tex = nullptr; // 사진
    HDC     m_maskDC = nullptr; // 마스크 흰색은 보이게 검정은 안 보이게)
    HBITMAP m_maskBit = nullptr;
};