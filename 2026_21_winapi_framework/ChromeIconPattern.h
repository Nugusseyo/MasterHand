#pragma once
#include "IconPattern.h"
#include "SearchPattern.h"

// 바탕화면의 크롬 아이콘을 집어 와서, 들고 있는 동안 팀원의 검색 패턴(SearchPattern)을 실행한다
class ChromeIconPattern :
    public IconPattern
{
public:
    void Render(HDC hdc) override;
    bool UsesScreenCenter() const override { return true; } // 검색창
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
