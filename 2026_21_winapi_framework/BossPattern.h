#pragma once
class MasterHand;
class BossPattern
{
public:
	virtual ~BossPattern() = default;
public:
	void SetHands(MasterHand* left, MasterHand* right)
	{
		m_left = left;
		m_right = right;
	}
	void Start()
	{
		m_finished = false;
		OnStart();
	}
	void Update() { OnUpdate(); }
	bool IsFinished() const { return m_finished; }
protected:
	virtual void OnStart() = 0;
	virtual void OnUpdate() = 0;
	void Finish() { m_finished = true; }
protected:
	MasterHand* m_left = nullptr;
	MasterHand* m_right = nullptr;
private:
	bool m_finished = false;
};