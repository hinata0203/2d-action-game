#pragma once

#include "SceneManager.h"

class Game
{
public:
	void Initialize();
	void Update(float deltaTime);
	void Render();
	void Finalize();

private:
	//ゲーム内オブジェクト
	SceneManager m_sceneManager;
};