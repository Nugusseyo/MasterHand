#pragma once
class MasterHand;
class Object;
class Scene;

class BossPattern
{
public:
	virtual ~BossPattern() = default;
public:
	void SetScene(Scene* scene) { m_scene = scene; }
	void SetPlayer(Object* player) { m_player = player; }
	void Start(MasterHand* hand)
	{
		m_hand = hand;
		m_running = true;
		OnStart();
	}
	void Update() { OnUpdate(); }
	virtual void Render(HDC hdc) {}
	bool IsRunning() const { return m_running; }
	MasterHand* GetHand() const { return m_hand; }

	void SetWeight(int weight) { m_weight = std::max(weight, 1); }
	int GetWeight() const { return m_weight; }
protected:
	virtual void OnStart() = 0;
	virtual void OnUpdate() = 0;
	void Finish() { m_running = false; }
protected:
	MasterHand* m_hand = nullptr; // 이번에 이 패턴을 하는 손
	Object* m_player = nullptr;
	Scene* m_scene = nullptr;
private:
	bool m_running = false;

	int m_weight = 1;
};