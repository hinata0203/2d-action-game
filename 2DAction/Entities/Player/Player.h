#pragma once
#include "Character.h"
#include "PlayerState.h"
#include "AfterImageManager.h"
#include "HitHistoryManager.h"
#include "ChainSystem.h"
#include "PlayerRenderer.h"
#include <vector>

class Enemy;

class Player : public Character
{
public:
	void Initialize() override;
	void Update(float deltaTime) override;
	void Render(float cameraX, float cameraY) override;
	void RenderUI();

	//判定・ダメージ関係
	Rect GetAttackRect() const;
	bool CheckJustDodge(const Rect* enemyAttackRect);
	void TakeDamage(int damage) override;
	bool TakeDamage(int damage, float enemyX);
	int GetAttackDamage() const;
	bool IsFinisherAttack() const;

	//コンポーネントとの連携
	void AddHitEnemy(Enemy* enemy) { m_hitHistory.Add(enemy); }
	bool HasHitEnemy(const Enemy* enemy) const { return m_hitHistory.HasHit(enemy); }
	void ClearHitEnemies() { m_hitHistory.Clear(); }

	void AddChain() { m_chainSystem.AddChain(); }
	int GetChainCount() const { return m_chainSystem.GetCount(); }

	//ゲッター・セッター
	int GetHp() const { return m_hp; }
	int GetMaxHp() const { return m_maxHp; }
	bool IsAttacking() const { return m_isAttacking; }
	int GetComboIndex() const { return m_comboIndex; }

	void SetStateGraphHandles(PlayerState state, const std::vector<int>& handles) { m_renderer.SetStateHandles(state, handles); }
	void SetComboGraphHandle(int comboIndex, const std::vector<int>& handles) { m_renderer.SetComboHandles(comboIndex, handles); }

	//即死処理
	void Kill();
private:
	//入力・移動・コンボ攻撃
	void HandleInput();
	void Move(float deltaTime);
	void Jump();
	void Attack();
	void UpdateTimers(float deltaTime);
	void ChangeState(PlayerState newState);

private:
	//基本パラメータ
	int   m_hp = 100;
	int   m_maxHp = 100;
	float m_speed = 200.0f;
	float m_baseSpeed = 200.0f;
	float m_jumpPower = 450.0f;
	float m_facingDirection = 1.0f;

	//攻撃・コンボ制御
	bool  m_isAttacking = false;
	int   m_comboIndex = 0;
	float m_attackTimer = 0.0f;
	float m_attackDuration = 0.2f;
	bool  m_hasNextComboInput = false;

	//回避・無敵タイマー
	float m_dodgeTimer = 0.0f;
	float m_invincibleTimer = 0.0f;
	float m_knockbackTimer = 0.0f;
	float m_dodgeCooldownTimer = 0.0f;
	bool  m_isJustDodge = false;

	//アニメーション
	PlayerState m_state = PlayerState::Idle;

	//サブコンポーネント
	AfterImageManager m_afterImageManager;
	HitHistoryManager m_hitHistory;
	ChainSystem       m_chainSystem;
	PlayerRenderer	  m_renderer;
	float             m_afterImageSpawnTimer = 0.0f;
};