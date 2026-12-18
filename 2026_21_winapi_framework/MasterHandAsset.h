#pragma once
class MasterHandAsset
{
public:
	MasterHandAsset() = default;
	MasterHandAsset(bool isRight, const wstring& idleKey, int idleCount, float idleFrameTime, const wstring& fistKey, const wstring& grabKey, const wstring& swipeKey, const wstring& handKey, const wstring& gunKey, Vec2 grabRatio)
		: m_isRight(isRight)
		, m_idleKey(idleKey)
		, m_idleCount(idleCount)
		, m_idleFrameTime(idleFrameTime)
		, m_fistKey(fistKey)
		, m_grabKey(grabKey)
		, m_swipeKey(swipeKey)
		, m_handKey(handKey)
		, m_gunKey(gunKey)
		, m_grabRatio(grabRatio)
	{
	}
public:
	bool IsRight() { return m_isRight; }
	const wstring& GetIdleKey() const { return m_idleKey; }
	int GetIdleCount() { return m_idleCount; }
	float GetIdleFrameTime() { return m_idleFrameTime; }
	const wstring& GetFistKey() const { return m_fistKey; }
	const wstring& GetGrabKey() const { return m_grabKey; }
	const wstring& GetSwipeKey() const { return m_swipeKey; }
	const wstring& GetHandKey() const { return m_handKey; }
	const wstring& GetGunKey() const { return m_gunKey; }
	Vec2 GetGrabRatio() { return m_grabRatio; }
private:
	bool m_isRight = true;
	wstring m_idleKey;
	int m_idleCount = 1;
	float m_idleFrameTime = 0.2f;
	wstring m_fistKey;
	wstring m_grabKey;
	wstring m_swipeKey;
	wstring m_handKey;
	wstring m_gunKey;
	Vec2 m_grabRatio = {};
};
