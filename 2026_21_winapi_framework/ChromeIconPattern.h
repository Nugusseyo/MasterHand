#pragma once
#include "IconPattern.h"
#include "SearchPattern.h"

class ChromeIconPattern :
    public IconPattern
{
public:
    void Render(HDC hdc) override;
    bool UsesScreenCenter() const override { return true; }
protected:
    void OnStart() override;
    void OnUpdate() override;
private:
    void Grab();
    void Return();
private:
    enum class Step { Grab, Play, Return };
private:
    Step m_step = Step::Grab;
    SearchPattern m_search;
    bool m_guided = false;
};
