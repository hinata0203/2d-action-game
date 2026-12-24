#pragma once
#include "IScene.h"


class SceneManager;

class SceneTitle : public IScene
{
public:
	void Initialize();
	void Update(float deltaTime) override;
	void Render() override;

	

private:
	float m_blinkTimer = 0.0f;
};