#pragma once
#include "BossPattern.h"
#include "MasterHandController.h"

class IconPattern :
    public BossPattern
{
public:
    virtual bool UsesScreenCenter() const { return false; }
protected:
    void StartGrab(const wstring& iconName);
    bool UpdateGrab();
private:
    MasterHandController m_grab;
};
