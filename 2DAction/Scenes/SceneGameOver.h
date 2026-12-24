#pragma once
#include "IScene.h"

class SceneManager;

class SceneGameOver : public IScene
{
public:
	void Initialize() override {}
	void Update(float deltaTime) override;
	void Render() override;

	

private:
};