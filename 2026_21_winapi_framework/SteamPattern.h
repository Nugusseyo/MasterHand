#pragma once
class Scene;
class Object;
class MasterHand;
class SteamPattern
{
public:
	virtual ~SteamPattern() = default;
public:
	void SetScene(Scene* scene) { m_scene = scene; }
	void SetPlayer(Object* player) { m_player = player; }
	void Start(MasterHand* hand)
	{
		m_hand = hand;
		m_finished = false;
		m_time = 0.f;
		m_prevTime = 0.f;
		OnStart();
	}
	void Update()
	{
		m_prevTime = m_time;
		m_time += fDT;
		OnUpdate();
	}
	virtual void Render(HDC hdc) {}
	bool IsFinished() { return m_finished; }
protected:
	virtual void OnStart() = 0;
	virtual void OnUpdate() = 0;
	void Finish() { m_finished = true; }
	bool IsMyTime(float t) { return m_prevTime < t && m_time >= t; }
protected:
	Scene* m_scene = nullptr;
	Object* m_player = nullptr;
	MasterHand* m_hand = nullptr;
	float m_time = 0.f;
private:
	float m_prevTime = 0.f;
	bool m_finished = false;
};
