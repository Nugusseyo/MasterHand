#pragma once
class Texture;
class MasterHandAsset
{
public:
	MasterHandAsset() = default;
	MasterHandAsset(bool isRight, Texture* idleTex, int idleCount, float idleFrameTime, Texture* fistTex, Texture* grabTex, Vec2 grabRatio)
		: m_isRight(isRight)
		, m_idleTex(idleTex)
		, m_idleCount(idleCount)
		, m_idleFrameTime(idleFrameTime)
		, m_fistTex(fistTex)
		, m_grabTex(grabTex)
		, m_grabRatio(grabRatio)
	{
	}
public:
	bool IsRight() const { return m_isRight; }
	Texture* GetIdleTex() const { return m_idleTex; }
	int GetIdleCount() const { return m_idleCount; }
	float GetIdleFrameTime() const { return m_idleFrameTime; }
	Texture* GetFistTex() const { return m_fistTex; }
	Texture* GetGrabTex() const { return m_grabTex; }
	Vec2 GetGrabRatio() const { return m_grabRatio; }
private:
	bool m_isRight = true;
	Texture* m_idleTex = nullptr;
	int m_idleCount = 1;
	float m_idleFrameTime = 0.2f;
	Texture* m_fistTex = nullptr;
	Texture* m_grabTex = nullptr;
	Vec2 m_grabRatio = {};
};
