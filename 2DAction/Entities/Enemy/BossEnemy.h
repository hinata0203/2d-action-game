#pragma once
#include "Enemy.h"

class Camera;

enum class BossPhase
{
	Phase1,
	Phase2
};

class BossEnemy : public Enemy
{
public:
	void Initialize() override;
	Rect GetAttackRect() const override;
	bool IsAttacking() const override;
	void StartRoar();

	BossPhase GetBossPhase() const { return m_bossPhase; }
	void SetCamera(Camera* camera) { m_camera = camera; }

	bool IsDamageable() const override;
	bool HasSuperArmor() const override;

protected:
	void UpdateAI(float deltaTime, const Vector2D& playerPosition) override;

private:
	Camera* m_camera = nullptr;
	BossPhase m_bossPhase = BossPhase::Phase1;
	float m_chargeSpeed = 350.0f;
	bool m_isCharging = false;
	bool m_hasRoarShaken = false;

	float m_bossAttackCooldown = 0.0f;
	int m_attackPattern = 0;


	bool m_hasRoared = false;
	float m_roarTimer = 0.0f;
	float m_roarDuration = 1.0f;
	bool m_canStartRoar = false;
	bool  m_isPhase2Roaring = false;

	void UpdateIntroRoar(float deltaTime);
	bool UpdatePhaseTransition(float deltaTime, const Vector2D& playerPosition);
	void UpdateBattleState(float deltaTime, const Vector2D& playerPosition);

};