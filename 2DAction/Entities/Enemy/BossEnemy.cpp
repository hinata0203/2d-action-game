#include "BossEnemy.h"
#include "Camera.h"
#include "SoundManager.h"
#include "GameConfig.h"
#include "MathUtil.h"
#include <cmath>

namespace
{
	//攻撃パターンの識別子
	constexpr int ATTACK_PATTERN_MELEE = 0; //近接攻撃
	constexpr int ATTACK_PATTERN_CHARGE = 1; //突進攻撃

	//基本ステータス
	constexpr int   BOSS_MAX_HP = 300;
	constexpr float BOSS_HALF_WIDTH = 28.0f;
	constexpr float BOSS_HALF_HEIGHT = 40.0f;
	constexpr float PHASE1_MOVE_SPEED = 90.0f;
	constexpr float PHASE2_MOVE_SPEED = 120.0f;
	constexpr float PHASE2_CHARGE_SPEED = 430.0f;
	constexpr int BOSS_ATTACK_DAMAGE = 30;
	constexpr int BOSS_CONTACT_DAMAGE = 20;

	//初回咆哮・フェーズ2移行演出
	constexpr float INTRO_SHAKE_DELAY = 0.25f;
	constexpr float INTRO_SHAKE_DURATION = 0.75f;
	constexpr float INTRO_SHAKE_INTENSITY = 5.5f;

	constexpr float PHASE2_HITSTOP_DURATION = 0.15f;
	constexpr float PHASE2_HITSTOP_SCALE = 0.05f;
	constexpr float PHASE2_SHAKE_DELAY = 0.2f;
	constexpr float PHASE2_SHAKE_DURATION = 0.8f;
	constexpr float PHASE2_SHAKE_INTENSITY = 6.5f;
	constexpr float PHASE2_ROAR_DURATION = 1.0f;
	constexpr float PHASE2_POST_COOLDOWN = 0.2f;

	//攻撃判定サイズ
	constexpr float MELEE_ATTACK_WIDTH = 45.0f;
	constexpr float MELEE_ATTACK_HEIGHT = 50.0f;
	constexpr float CHARGE_ATTACK_WIDTH = 50.0f;
	constexpr float CHARGE_ATTACK_HEIGHT = 35.0f;

	//AIの攻撃選択距離
	constexpr float MELEE_TRIGGER_RANGE = 60.0f;
	constexpr float CHARGE_MIN_TRIGGER_RANGE = 150.0f;
	constexpr float CHARGE_MAX_TRIGGER_RANGE = 350.0f;

	//近接攻撃のフレーム・時間設定
	constexpr float MELEE_WINDUP_TIME = 0.4f;
	constexpr float MELEE_ACTIVE_END_TIME = 0.6f;
	constexpr float MELEE_TOTAL_DURATION = 1.0f;
	constexpr float MELEE_COOLDOWN_PHASE1 = 1.5f;
	constexpr float MELEE_COOLDOWN_PHASE2 = 0.8f;

	//突進攻撃のフレーム・時間設定
	constexpr float CHARGE_WINDUP_TIME = 0.5f;
	constexpr float CHARGE_END_TIME = 1.2f;
	constexpr float CHARGE_TOTAL_DURATION = 1.8f;
	constexpr float CHARGE_BACKSTEP_SPEED = 40.0f;
	constexpr float CHARGE_BRAKE_DAMPING = 0.8f;
	constexpr float CHARGE_COOLDOWN = 2.0f;

	//被ダメージ硬直
	constexpr float DAMAGE_VELOCITY_DAMPING = 0.95f;
	constexpr float DAMAGE_STUN_DURATION = 0.15f;

}

void BossEnemy::Initialize()
{
	Enemy::Initialize();

	m_maxHp = BOSS_MAX_HP;
	m_hp = m_maxHp;
	m_speed = PHASE1_MOVE_SPEED;
	m_halfWidth = BOSS_HALF_WIDTH;
	m_halfHeight = BOSS_HALF_HEIGHT;

	m_bossPhase = BossPhase::Phase1;
	m_canStartRoar = false;
	m_hasRoared = false;
	m_hasRoarShaken = false;
	m_isPhase2Roaring = false;
	m_isCharging = false;
	m_attackPattern = ATTACK_PATTERN_MELEE;
	m_attackDamage = BOSS_ATTACK_DAMAGE;
	m_contactDamage = BOSS_CONTACT_DAMAGE;
}

void BossEnemy::StartRoar()
{
	m_canStartRoar = true;
}

void BossEnemy::UpdateAI(float deltaTime, const Vector2D& playerPosition)
{
	m_stateTimer += deltaTime;

	if (!m_canStartRoar || !m_hasRoared)
	{
		UpdateIntroRoar(deltaTime);
		return;
	}

	if (UpdatePhaseTransition(deltaTime, playerPosition))
	{
		return;
	}

	//通常の戦闘ステート
	UpdateBattleState(deltaTime, playerPosition);

	m_position.x += m_velocity.x * deltaTime;
}

bool BossEnemy::IsAttacking() const
{
	if (m_state != EnemyState::Attack) return false;

	if (m_attackPattern == ATTACK_PATTERN_MELEE)
	{
		return m_attackTimer >= MELEE_WINDUP_TIME && m_attackTimer < MELEE_ACTIVE_END_TIME;
	}
	else if (m_attackPattern == ATTACK_PATTERN_CHARGE)
	{
		return m_isCharging;
	}

	return false;
}

Rect BossEnemy::GetAttackRect() const
{
	bool isCharge = (m_attackPattern == ATTACK_PATTERN_CHARGE);
	float attackWidth = isCharge ? CHARGE_ATTACK_WIDTH : MELEE_ATTACK_WIDTH;
	float attackHeight = isCharge ? CHARGE_ATTACK_HEIGHT : MELEE_ATTACK_HEIGHT;

	Rect rect;
	if (m_facingDirection > 0.0f)
	{
		rect.left = m_position.x + m_halfWidth;
		rect.right = rect.left + attackWidth;
	}
	else
	{
		rect.right = m_position.x - m_halfWidth;
		rect.left = rect.right - attackWidth;
	}

	rect.top = m_position.y - (attackHeight * 0.5f);
	rect.bottom = m_position.y + (attackHeight * 0.5f);
	return rect;
}

//登場前の待機と初回咆哮演出
void BossEnemy::UpdateIntroRoar(float deltaTime)
{
	//bossが最奥で待ち構える演出
	if (!m_canStartRoar)
	{
		m_velocity.x = 0.0f;
		m_facingDirection = -1.0f;
		ChangeState(EnemyState::Idle);
		return;
	}

	//プレイヤーが咆哮ができる状態で指定された位置に来た時
	if (m_state != EnemyState::Roar)
	{
		m_velocity.x = 0.0f;
		m_facingDirection = -1.0f;
		ChangeState(EnemyState::Roar);
	}

	m_roarTimer += deltaTime;

	if (!m_hasRoarShaken && m_roarTimer >= INTRO_SHAKE_DELAY)
	{
		m_hasRoarShaken = true;
		SoundManager::PlaySE(SoundID::Attack);
		if (m_camera)
		{
			m_camera->RequestShake(INTRO_SHAKE_DURATION, INTRO_SHAKE_INTENSITY);
		}
	}

	if (m_roarTimer >= m_roarDuration)
	{
		m_hasRoared = true;
		ChangeState(EnemyState::Chase);
	}
}

//フェーズ2への移行判定と再咆哮演出:演出中はtrue
bool BossEnemy::UpdatePhaseTransition(float deltaTime, const Vector2D& playerPosition)
{
	if (m_hp <= (m_maxHp / 2) && m_bossPhase == BossPhase::Phase1)
	{
		m_bossPhase = BossPhase::Phase2;
		m_speed = PHASE2_MOVE_SPEED;
		m_chargeSpeed = PHASE2_CHARGE_SPEED;

		m_isPhase2Roaring = true;
		m_roarTimer = 0.0f;
		m_hasRoarShaken = false;
		m_isCharging = false;
		m_velocity.x = 0.0f;

		m_facingDirection = (playerPosition.x >= m_position.x) ? 1.0f : -1.0f;
		ChangeState(EnemyState::Roar);

		GameConfig::RequestHitStop(PHASE2_HITSTOP_DURATION, PHASE2_HITSTOP_SCALE);
	}

	if (!m_isPhase2Roaring) return false;

	m_velocity.x = 0.0f;
	m_roarTimer += deltaTime;
	m_renderer.SetRageVisual(true, true);

	if (!m_hasRoarShaken && m_roarTimer >= PHASE2_SHAKE_DELAY)
	{
		m_hasRoarShaken = true;
		SoundManager::PlaySE(SoundID::Attack);
		if (m_camera)
		{
			m_camera->RequestShake(PHASE2_SHAKE_DURATION, PHASE2_SHAKE_INTENSITY);
		}
	}

	if (m_roarTimer >= PHASE2_ROAR_DURATION)
	{
		m_isPhase2Roaring = false;
		m_bossAttackCooldown = PHASE2_POST_COOLDOWN;
		m_renderer.SetRageVisual(true, false);
		ChangeState(EnemyState::Chase);
	}

	return true;
}

//戦闘中の移動・攻撃・被ダメージ処理
void BossEnemy::UpdateBattleState(float deltaTime, const Vector2D& playerPosition)
{
	float distanceToPlayer = std::abs(playerPosition.x - m_position.x);

	if (m_bossAttackCooldown > 0.0f)
	{
		m_bossAttackCooldown -= deltaTime;
	}

	switch (m_state)
	{
	case EnemyState::Patrol:
	case EnemyState::Chase:
		m_facingDirection = (playerPosition.x >= m_position.x) ? 1.0f : -1.0f;
		m_velocity.x = m_facingDirection * m_speed;

		if (m_bossAttackCooldown <= 0.0f)
		{
			if (distanceToPlayer <= MELEE_TRIGGER_RANGE)
			{
				m_attackPattern = ATTACK_PATTERN_MELEE;
				ChangeState(EnemyState::Attack);
			}
			else if (distanceToPlayer > CHARGE_MIN_TRIGGER_RANGE && distanceToPlayer < CHARGE_MAX_TRIGGER_RANGE)
			{
				m_attackPattern = ATTACK_PATTERN_CHARGE;
				ChangeState(EnemyState::Attack);
			}
		}
		break;

	case EnemyState::Attack:
		m_attackTimer += deltaTime;

		if (m_attackPattern == ATTACK_PATTERN_MELEE)
		{
			m_velocity.x = 0.0f;
			if (m_attackTimer < MELEE_WINDUP_TIME)
			{
				m_facingDirection = (playerPosition.x >= m_position.x) ? 1.0f : -1.0f;
			}
			else if (!m_hasAttacked && m_attackTimer >= MELEE_WINDUP_TIME)
			{
				SoundManager::PlaySE(SoundID::Attack);
				m_hasAttacked = true;
			}

			if (m_attackTimer >= MELEE_TOTAL_DURATION)
			{
				m_bossAttackCooldown = (m_bossPhase == BossPhase::Phase2) ? MELEE_COOLDOWN_PHASE2 : MELEE_COOLDOWN_PHASE1;
				ChangeState(EnemyState::Chase);
			}
		}
		else if (m_attackPattern == ATTACK_PATTERN_CHARGE)
		{
			if (m_attackTimer < CHARGE_WINDUP_TIME)
			{
				m_velocity.x = -m_facingDirection * CHARGE_BACKSTEP_SPEED;
			}
			else if (m_attackTimer >= CHARGE_WINDUP_TIME && m_attackTimer < CHARGE_END_TIME)
			{
				m_isCharging = true;
				m_velocity.x = m_facingDirection * m_chargeSpeed;
				if (!m_hasAttacked)
				{
					SoundManager::PlaySE(SoundID::Attack);
					m_hasAttacked = true;
				}
			}
			else
			{
				m_isCharging = false;
				m_velocity.x *= MathUtil::DampingFactor(CHARGE_BRAKE_DAMPING, deltaTime);
				if (m_attackTimer >= CHARGE_TOTAL_DURATION)
				{
					m_bossAttackCooldown = CHARGE_COOLDOWN;
					ChangeState(EnemyState::Chase);
				}
			}
		}
		break;

	case EnemyState::Damage:
		m_velocity.x *= MathUtil::DampingFactor(DAMAGE_VELOCITY_DAMPING, deltaTime);
		if (m_stateTimer >= DAMAGE_STUN_DURATION)
		{
			ChangeState(EnemyState::Chase);
		}
		break;
	}
}

//咆哮による登場演出が終わるまでは、ダメージを受けない
bool BossEnemy::IsDamageable() const
{
	return m_hasRoared;
}

//攻撃中と咆哮中はひるまない
bool BossEnemy::HasSuperArmor() const
{
	return m_state == EnemyState::Attack || m_state == EnemyState::Roar;
}