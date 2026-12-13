#pragma once
class Texture;
class MasterHandAsset
{
public:
	MasterHandAsset() = default;
	MasterHandAsset(bool isRight, Texture* idleTex, int idleCount, float idleFrameTime, Texture* fistTex, Texture* grabTex, Texture* swipeTex, Texture* handTex, Vec2 grabRatio)
		: m_isRight(isRight)
		, m_idleTex(idleTex)
		, m_idleCount(idleCount)
		, m_idleFrameTime(idleFrameTime)
		, m_fistTex(fistTex)
		, m_grabTex(grabTex)
		, m_swipeTex(swipeTex)
		, m_handTex(handTex)
		, m_grabRatio(grabRatio)
	{
	}
public:
	bool IsRight() { return m_isRight; }
	Texture* GetIdleTex() { return m_idleTex; }
	int GetIdleCount() { return m_idleCount; }
	float GetIdleFrameTime() { return m_idleFrameTime; }
	Texture* GetFistTex() { return m_fistTex; }
	Texture* GetGrabTex() { return m_grabTex; }
	Texture* GetSwipeTex() { return m_swipeTex; }
	Texture* GetHandTex() { return m_handTex; }
	Vec2 GetGrabRatio() { return m_grabRatio; }
private:
	bool m_isRight = true;
	Texture* m_idleTex = nullptr;
	int m_idleCount = 1;
	float m_idleFrameTime = 0.2f;
	Texture* m_fistTex = nullptr;
	Texture* m_grabTex = nullptr;
	Texture* m_swipeTex = nullptr;
	Texture* m_handTex = nullptr;
	Vec2 m_grabRatio = {};
};
