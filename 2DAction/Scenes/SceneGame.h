#pragma once
#include <memory>
#include <vector>
#include "IScene.h"
#include "Player.h"
#include "Enemy.h"
#include "Stage.h"
#include "Background.h"
#include "PauseMenu.h"
#include "Camera.h"
#include "WaveManager.h"
#include "CollisionManager.h"

class SceneManager;

class SceneGame : public IScene
{
public:
	void Initialize() override;
	void Update(float deltaTime) override;
	void Render() override;
	void Finalize() override;

	
	void RequestScreenShake(float duration, float intensity);



private:
	void UpdateEnemies(float deltaTime);
	void RenderDebug(float camX, float camY) const;

private:
	std::unique_ptr<Background> m_background;
	std::unique_ptr<Player>     m_player;
	std::unique_ptr<Stage>      m_stage;
	std::vector<std::unique_ptr<Enemy>> m_enemies;
	std::vector<int> m_graphHandles;


	Camera      m_camera;
	WaveManager m_waveManager;
	PauseMenu   m_pauseMenu;

	bool  m_isPaused = false;
	float m_transitionTimer = 0.0f;

	float m_playTime = 0.0f;
	int m_maxChain = 0;
};