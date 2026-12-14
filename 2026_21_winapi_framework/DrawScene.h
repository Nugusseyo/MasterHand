#pragma once
#include "Scene.h"
class TraceGuide;
class Canvas;
class PhotoReveal;
// 그림 한 장 데이터
struct DrawingStage
{
	vector<Vec2> path;   // 도화지 기준 꼭짓점들
	bool isTwist = false;
};
class DrawScene : public Scene
{
public:
	void Init() override;
protected:
	void OnUpdate() override;
	void OnRender(HDC hdc) override;
	void OnRelease() override;
private:
	void StartStage(size_t index);
	void NextStage();
private:
	vector<DrawingStage> m_stages;
	size_t m_stageIndex = 0;
	TraceGuide* m_guide = nullptr;
	Canvas* m_canvas = nullptr;
	PhotoReveal* m_reveal = nullptr;

	Vec2 m_origin;
	bool m_complete = false;
	float m_completeTimer = 0.f; // 완성 후 다음 그림까지 남은 시간
};