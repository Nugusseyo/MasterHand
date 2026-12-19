#pragma once
#include "BossPattern.h"
#include "MasterHandController.h"

// 바탕화면 아이콘을 집어 와서 쓰는 패턴들의 부모
// 집어 오는 컨트롤러를 패턴마다 하나씩 가져서, 두 손이 서로 다른 아이콘을 동시에 집어 올 수 있다
class IconPattern :
    public BossPattern
{
public:
    virtual bool UsesScreenCenter() const { return false; } // 화면 가운데를 크게 쓰나 (이런 패턴끼리는 같이 안 나온다)
protected:
    void StartGrab(const wstring& iconName);
    bool UpdateGrab(); // 다 집어 왔으면 true
private:
    MasterHandController m_grab;
};
