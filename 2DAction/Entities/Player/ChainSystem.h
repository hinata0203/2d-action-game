#pragma once

class ChainSystem
{
public:
	void Initialize()
	{
		m_chainCount = 0;
		m_chainTimer = 0.0f;
	}

	void Update(float deltaTime)
	{
		if (m_chainCount > 0)
		{
			m_chainTimer -= deltaTime;
			if (m_chainTimer <= 0.0f)
			{
				Reset();
			}
		}
	}

	void AddChain()
	{
		m_chainCount++;
		m_chainTimer = 3.0f;
	}

	void Reset()
	{
		m_chainCount = 0;
		m_chainTimer = 0.0f;
	}

	int GetCount() const { return m_chainCount; }
	float GetTimer() const {return m_chainTimer; }
	float GetSpeedMultiplier() const
	{
		// チェイン数に応じて移動速度倍率を返す（例: チェイン1ごとに+10%、最大3チェインで1.3倍）
		if (m_chainCount <= 0) return 1.0f;
		if (m_chainCount >= 3) return 1.3f;
		return 1.0f + 0.1f * static_cast<float>(m_chainCount);
	}

private:
	int m_chainCount = 0;
	float m_chainTimer = 0.0f;
};