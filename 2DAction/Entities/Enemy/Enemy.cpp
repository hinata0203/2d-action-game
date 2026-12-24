#include "Enemy.h"
#include "Stage.h"
#include "DxLib.h"
#include "GameConfig.h"
#include "SoundManager.h"
#include "MathUtil.h"
#include <cmath>

namespace
{
	//基本ステータス・当たり判定サイズ
	constexpr int   ENEMY_MAX_HP = 50;
	constexpr float ENEMY_MOVE_SPEED = 80.0f;  //追跡中の移動速度(px/秒)
	constexpr float ENEMY_HALF_WIDTH = 16.0f;
	constexpr float ENEMY_HALF_HEIGHT = 24.0f;

	//崖の判定（足場の端で落ちないようにする）
	constexpr float EDGE_CHECK_OFFSET_X = 8.0f; //体の端から、どれだけ前の足元を調べるか    
	constexpr float EDGE_CHECK_OFFSET_Y = 4.0f; //足元から、どれだけ下を調べるか(px)     

	//巡回
	constexpr float PATROL_SPEED_RATE = 0.5f;     
	constexpr float PATROL_TURN_INTERVAL = 3.0f;   //向きを変える間隔(秒)  

	//プレイヤーとの距離による状態の切り替え
	constexpr float PLAYER_DETECT_RANGE = 200.0f;  //この距離より近づくと追跡を始める(px)  
	constexpr float ATTACK_START_RANGE = 40.0f;    //この距離以内で攻撃を始める(px)  
	constexpr float CHASE_GIVE_UP_RANGE = 300.0f;  //この距離より離れると巡回に戻る(px)  

	//被ダメージ・ノックバック
	constexpr float DAMAGE_STUN_DURATION = 0.25f; //被弾後に動けない時間(秒)   
	constexpr float KNOCKBACK_VELOCITY_X = 180.0f;
	constexpr float KNOCKBACK_VELOCITY_Y = -150.0f;
	constexpr int ENEMY_ATTACK_DAMAGE = 20;
	constexpr int ENEMY_CONTACT_DAMAGE = 20;

	constexpr float DAMAGE_VELOCITY_DAMPING = 0.9f;

	//攻撃判定サイズ
	constexpr float ATTACK_WIDTH = 32.0f;
	constexpr float ATTACK_HEIGHT = 28.0f;
}

void Enemy::Initialize()
{
	m_maxHp = ENEMY_MAX_HP;
	m_hp = m_maxHp;
	m_speed = ENEMY_MOVE_SPEED;
	m_gravity = GameConfig::DEFAULT_GRAVITY;

	m_halfWidth = ENEMY_HALF_WIDTH;
	m_halfHeight = ENEMY_HALF_HEIGHT;
	m_facingDirection = -1.0f;

	m_isGrounded = false;
	m_isDead = false;
	m_state = EnemyState::Patrol;
	m_stateTimer = 0.0f;
	m_attackTimer = 0.0f;
	m_hasAttacked = false;

	m_attackDamage = ENEMY_ATTACK_DAMAGE;
	m_contactDamage = ENEMY_CONTACT_DAMAGE;
}

//敵AI、重力、アニメーションを更新する
void Enemy::Update(float deltaTime, const Vector2D& playerPosition)
{
	if (m_isDead) return;

	UpdateAI(deltaTime, playerPosition);
	ApplyGravity(deltaTime);

	m_renderer.UpdateAnimation(deltaTime, m_state);
}

void Enemy::UpdateAI(float deltaTime, const Vector2D& playerPosition)
{
	m_stateTimer += deltaTime;
	float distanceToPlayer = std::abs(playerPosition.x - m_position.x);

	switch (m_state)
	{
	case EnemyState::Patrol:


		//もし落ちそうなときは向きを変更する
		if (IsEdgeAhead())
		{
			m_facingDirection *= -1.0f;
			m_stateTimer = 0.0f;
		}
		
		//一定時間ごとに移動方向を反転させて巡回する
		m_velocity.x = m_facingDirection * m_speed * PATROL_SPEED_RATE;
		if (m_stateTimer >= PATROL_TURN_INTERVAL)
		{
			m_stateTimer = 0.0f;
			m_facingDirection *= -1.0f;
		}

		//プレイヤー発見
		if (distanceToPlayer < PLAYER_DETECT_RANGE)
		{
			ChangeState(EnemyState::Chase);
		}
		break;

	case EnemyState::Chase:

		m_facingDirection = (playerPosition.x >= m_position.x) ? 1.0f : -1.0f;
		m_velocity.x = m_facingDirection * m_speed;

		//崖の手前では止まる
		if (IsEdgeAhead()) m_velocity.x = 0.0f;

		//プレイヤーが攻撃範囲にいたら攻撃状態へ
		if (distanceToPlayer <= ATTACK_START_RANGE)
		{
			ChangeState(EnemyState::Attack);
		}
		//プレイヤーが追跡範囲外に出たら巡回状態に戻る
		else if (distanceToPlayer > CHASE_GIVE_UP_RANGE)
		{
			ChangeState(EnemyState::Patrol);
		}
		break;

	case EnemyState::Attack:
		m_velocity.x = 0.0f;
		m_attackTimer += deltaTime;

		//予備動作中に向きを決める
		if (m_attackTimer < m_attackWindupDuration)
		{
			m_facingDirection = (playerPosition.x >= m_position.x) ? 1.0f : -1.0f;
		}

		//予備動作を終えたら攻撃開始のSEを再生する
		if (!m_hasAttacked && m_attackTimer >= m_attackWindupDuration)
		{
			SoundManager::PlaySE(SoundID::Attack);
			m_hasAttacked = true;
		}

		//攻撃後の硬直を終えたら追跡状態に戻る
		if (m_attackTimer >= (m_attackWindupDuration + m_attackActiveDuration + m_attackRecoveryDuration))
		{
			ChangeState(EnemyState::Chase);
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

	m_position.x += m_velocity.x * deltaTime;
}

void Enemy::Render(float cameraX, float cameraY)
{
	if (m_isDead) return;

	EnemyRenderData data;
	data.position = m_position;
	data.state = m_state;
	data.facingDirection = m_facingDirection;
	data.hp = m_hp;
	data.maxHp = m_maxHp;
	data.collisionRect = GetCollisionRect();
	data.cameraX = cameraX;
	data.cameraY = cameraY;

	m_renderer.Render(data);
}


void Enemy::TakeDamage(int damage, float attackerX)
{
	if (m_isDead || ! IsDamageable()) return;

	m_hp -= damage;
	if (m_hp <= 0)
	{
		m_hp = 0;
		m_isDead = true;
		ChangeState(EnemyState::Dead);
		return;
	}

	if (HasSuperArmor()) return;

	//ダメージを与えられたときにノックバック処理を行う

	ChangeState(EnemyState::Damage);
	float knockbackDir = (m_position.x > attackerX) ? 1.0f : -1.0f;
	m_velocity.x = knockbackDir * KNOCKBACK_VELOCITY_X;
	m_velocity.y = KNOCKBACK_VELOCITY_Y;
	m_isGrounded = false;

}

//攻撃判定が有効かどうかを返す
//攻撃状態にあり、予備動作を終え、持続時間内にある時のみtrue
bool Enemy::IsAttacking() const 
{
	return m_state == EnemyState::Attack &&
		m_attackTimer >= m_attackWindupDuration &&
		m_attackTimer < (m_attackWindupDuration + m_attackActiveDuration);
}

//向いている方向に応じて、自身の当たり判定の外側に攻撃判定の矩形を生成する
Rect Enemy::GetAttackRect() const
{

	Rect rect;
	if (m_facingDirection > 0.0f)
	{
		rect.left = m_position.x + m_halfWidth;
		rect.right = rect.left + ATTACK_WIDTH;
	}
	else
	{
		rect.right = m_position.x - m_halfWidth;
		rect.left = rect.right - ATTACK_WIDTH;
	}
	rect.top = m_position.y - (ATTACK_HEIGHT * 0.5f);
	rect.bottom = m_position.y + (ATTACK_HEIGHT * 0.5f);
	return rect;
}

//状態を切替え、タイマー、アニメーション、攻撃フラグを初期化する
void Enemy::ChangeState(EnemyState newState)
{
	if (m_state == newState) return;
	m_state = newState;
	m_stateTimer = 0.0f;
	m_renderer.ResetAnimation();
	if (newState == EnemyState::Attack)
	{
		m_attackTimer = 0.0f;
		m_hasAttacked = false;
	}
}

bool Enemy::IsEdgeAhead() const
{
	if (!m_stage || !m_isGrounded) return false;

	float checkX = m_position.x + (m_facingDirection * (m_halfWidth + EDGE_CHECK_OFFSET_X));
	float checkY = m_position.y + m_halfHeight + EDGE_CHECK_OFFSET_Y;

	return !m_stage->IsSolidTileAt(checkX, checkY);
}