#pragma once
#include <vector>
#include <memory>
#include "Vector2D.h"

class Enemy;
class Stage;
class Camera;

enum class GamePhase
{
	WaveEnemies,
	GoToBoss,
	BossIntro,
	BossBattle
};

class WaveManager
{
public:

	WaveManager() = default;
	~WaveManager();


	void Initialize(Stage* stage = nullptr, Camera* camera = nullptr);
	void Update(float deltaTime, const Vector2D& playerPos, const std::vector<std::unique_ptr<Enemy>>& enemies);
	void RenderUI() const;

	GamePhase GetPhase() const { return m_phase; }
	Enemy* GetBoss() const { return m_boss.get(); }
	float GetBossTriggerX() const { return m_bossTriggerX; }

	bool IsStageClear() const;

	bool IsEventPlaying() const { return (m_phase == GamePhase::BossIntro); }
private:
	GamePhase m_phase = GamePhase::WaveEnemies;
	std::unique_ptr<Enemy> m_boss = nullptr;
	float m_bossTriggerX = 3050.0f;
	float m_introTimer = 0.0f;
}; 