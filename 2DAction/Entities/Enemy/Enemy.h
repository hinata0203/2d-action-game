#pragma once
#include "Character.h"
#include "EnemyState.h"
#include "EnemyRenderer.h"

class Stage;

class Enemy : public Character
{
public:
	virtual void Initialize() override;
	virtual void Update(float deltaTime, const Vector2D& playerPosition);
	void Update(float deltaTime) override {} 
	virtual void Render(float cameraX, float cameraY) override;

	void TakeDamage(int damage, float attackerX);

	//ダメージを受けられる状態かどうか
	virtual bool IsDamageable() const { return true; }

	//ひるまない状態かどうか(HPは減るが、ノックバックと被弾状態への切り替えが起きない)
	virtual bool HasSuperArmor() const { return false; }


	virtual Rect GetAttackRect() const;
	virtual bool IsAttacking() const;

	int GetHp() const { return m_hp; }
	int GetMaxHp() const { return m_maxHp; }
	EnemyState GetState() const { return m_state; }
	void SetStage(Stage* stage) { m_stage = stage; }
	void SetStateGraphHandles(EnemyState state, const std::vector<int>& handles) { m_renderer.SetStateHandles(state, handles); }

	int GetAttackDamage() const { return m_attackDamage; }
	int GetContactDamage() const { return m_contactDamage; }
protected:
	virtual void UpdateAI(float deltaTime, const Vector2D& playerPosition);
	virtual void ChangeState(EnemyState newState);

protected:
	int   m_hp = 50;
	int   m_maxHp = 50;
	float m_speed = 80.0f;
	float m_facingDirection = -1.0f;

	int m_attackDamage = 0;    //攻撃が当たったときにプレイヤーに与えるダメージ
	int m_contactDamage = 0;   //体に触れたときにプレイヤーに与えるダメージ

	// AI・タイマー制御
	EnemyState m_state = EnemyState::Patrol;
	float m_stateTimer = 0.0f;
	float m_attackTimer = 0.0f;
	bool  m_hasAttacked = false;

	// 攻撃パラメータ
	float m_attackWindupDuration = 0.3f;
	float m_attackActiveDuration = 0.15f;
	float m_attackRecoveryDuration = 0.45f;

	//描画コンポーネント
	EnemyRenderer m_renderer;
	Stage* m_stage = nullptr;

	//崖の判定
	bool IsEdgeAhead() const;

};