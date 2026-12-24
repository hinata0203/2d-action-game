#pragma once
#include "IScene.h"

class SceneManager; //前方宣言

class SceneClear : public IScene
{
public:
	void Initialize() override;
	void Update(float deltaTime) override;
	void Render() override;

	

	void SetResultData(float clearTime, int maxChain)
	{
		m_clearTime = clearTime;
		m_maxChain = maxChain;
	}

private:
	float m_blinkTimer = 0.0f;

	//リザルトデータ
	float m_clearTime = 0.0f;
	int m_maxChain = 0;
};