#include "Player.h"
#include "Input.h"
#include "GameConfig.h"
#include "Stage.h"
#include "SoundManager.h"
#include "PlayerUI.h"
#include "MathUtil.h"
#include <cmath>

namespace
{
	//基本ステータス・当たり判定サイズ
	constexpr int   PLAYER_MAX_HP = 100;
	constexpr float PLAYER_BASE_SPEED = 200.0f;
	constexpr float PLAYER_JUMP_POWER = 450.0f;
	constexpr float PLAYER_HALF_WIDTH = 16.0f;
	constexpr float PLAYER_HALF_HEIGHT = 24.0f;

	//初期スポーン配置
	constexpr float SPAWN_POS_X = 200.0f;
	constexpr float SPAWN_GROUND_ROW = 8.0f;
	constexpr float SPAWN_MARGIN_Y = 2.0f;

	//移動・ステート判定
	constexpr float ATTACK_VELOCITY_DAMPING = 0.9f;  
	constexpr float MOVE_STATE_MIN_SPEED = 10.0f; 
	constexpr float KNOCKBACK_LOCK_DURATION = 0.2f;

	//コンボ・攻撃設定
	constexpr int   FIRST_COMBO_STEP = 1;
	constexpr int   MAX_COMBO_STEP = 3;
	constexpr float DEFAULT_ATTACK_TIME = 0.2f;

	constexpr float NORMAL_ATTACK_WIDTH = 32.0f;
	constexpr float NORMAL_ATTACK_HEIGHT = 32.0f;
	constexpr float FINISHER_ATTACK_WIDTH = 48.0f;
	constexpr float FINISHER_ATTACK_HEIGHT = 40.0f;

	constexpr int NORMAL_ATTACK_DAMAGE = 10;
	constexpr int FINISHER_ATTACK_DAMAGE = 25;

	//回避・ジャスト回避設定
	constexpr float DODGE_INPUT_WINDOW = 0.25f;
	constexpr float JUST_DODGE_INVINCIBLE_TIME = 2.0f;
	constexpr float JUST_DODGE_SPEED = 400.0f;
	constexpr float JUST_DODGE_HITSTOP_DURATION = 0.25f;
	constexpr float JUST_DODGE_HITSTOP_SCALE = 0.2f;
	constexpr float DODGE_COOLDOWN = 0.5f;

	//被ダメージ・ノックバック設定
	constexpr float DAMAGE_INVINCIBLE_TIME = 1.0f;
	constexpr float KNOCKBACK_VELOCITY_X = 250.0f;
	constexpr float KNOCKBACK_VELOCITY_Y = -200.0f;

	//残像・描画設定
	constexpr float AFTERIMAGE_SPAWN_INTERVAL = 0.04f;
	constexpr float AFTERIMAGE_INITIAL_ALPHA = 180.0f;
}

//プレイヤーのステータス、位置、各システムの初期化
void Player::Initialize()
{
	m_maxHp = PLAYER_MAX_HP;
	m_hp = m_maxHp;

	m_baseSpeed = PLAYER_BASE_SPEED;
	m_speed = m_baseSpeed;
	m_jumpPower = PLAYER_JUMP_POWER;
	m_gravity = GameConfig::DEFAULT_GRAVITY;

	m_halfWidth = PLAYER_HALF_WIDTH;
	m_halfHeight = PLAYER_HALF_HEIGHT;
	m_facingDirection = 1.0f;
	m_attackDuration = DEFAULT_ATTACK_TIME;

	//ステージの地面位置を基準にプレイヤーの初期位置を決定する
	const float mapTotalHeight = Stage::MapHeight * Stage::TileSize;
	const float offsetY = GameConfig::SCREEN_HEIGHT_F - mapTotalHeight;
	float groundTopY = offsetY + (SPAWN_GROUND_ROW * Stage::TileSize);
	m_position = { SPAWN_POS_X, groundTopY - m_halfHeight - SPAWN_MARGIN_Y };
	m_velocity = { 0.0f, 0.0f };

	m_isGrounded = false;
	m_isDead = false;
	m_isAttacking = false;
	m_isJustDodge = false;
	m_dodgeTimer = 0.0f;
	m_invincibleTimer = 0.0f;
	m_knockbackTimer = 0.0f;

	m_chainSystem.Initialize();
	m_afterImageManager.Clear();
	m_hitHistory.Clear();
	ChangeState(PlayerState::Idle);
}

//プレイヤーの移動、攻撃、アニメーションを更新する
void Player::Update(float deltaTime)
{
	if (m_isDead)
	{
		ChangeState(PlayerState::Dead);
		ApplyGravity(deltaTime);
		m_renderer.UpdateAnimation(deltaTime, PlayerState::Dead, m_comboIndex);
		m_afterImageManager.Update(deltaTime);
		return;
	}

	UpdateTimers(deltaTime);
	HandleInput();

	//攻撃中は通常移動を制限し、残っている水平速度を徐々に減衰させる
	if (!m_isAttacking)
	{
		Move(deltaTime);
		Jump();
	}
	else
	{
		m_velocity.x *= MathUtil::DampingFactor(ATTACK_VELOCITY_DAMPING, deltaTime);
		m_position.x += m_velocity.x * deltaTime;
	}

	ApplyGravity(deltaTime);

	//現在の移動、攻撃状況に応じてプレイヤーの状態を決定する
	if (m_knockbackTimer > 0.0f) ChangeState(PlayerState::Damage);
	else if (m_isAttacking) ChangeState(PlayerState::Attack);
	else if (m_dodgeTimer > 0.0f) ChangeState(PlayerState::Dodge);
	else if (!m_isGrounded) ChangeState(PlayerState::Jump);
	else if (std::abs(m_velocity.x) > MOVE_STATE_MIN_SPEED) ChangeState(PlayerState::Move);
	else ChangeState(PlayerState::Idle);

	m_renderer.UpdateAnimation(deltaTime, m_state, m_comboIndex);

	//ジャスト回避中は一定間隔で現在のスプライトを残像として生成する
	if (m_isJustDodge)
	{
		m_afterImageSpawnTimer += deltaTime;
		if (m_afterImageSpawnTimer >= AFTERIMAGE_SPAWN_INTERVAL)
		{
			m_afterImageSpawnTimer = 0.0f;
			int handle = m_renderer.GetCurrentFrameHandle(m_state, m_comboIndex);
			if (handle != -1)
			{
				m_afterImageManager.Spawn(m_position, handle, m_facingDirection, AFTERIMAGE_INITIAL_ALPHA);
			}
		}
	}
	m_afterImageManager.Update(deltaTime);
}

//攻撃、回避、無敵時間などのタイマーを更新する
void Player::UpdateTimers(float deltaTime)
{
	if (m_dodgeTimer > 0.0f)
	{
		m_dodgeTimer -= deltaTime;

		if (m_dodgeTimer <= 0.0f) m_dodgeCooldownTimer = DODGE_COOLDOWN;
	}

	if (m_dodgeCooldownTimer > 0.0f) m_dodgeCooldownTimer -= deltaTime;

	if (m_invincibleTimer > 0.0f)
	{
		m_invincibleTimer -= deltaTime;

		//無敵時間が終了したらジャスト回避状態も解除する
		if (m_invincibleTimer <= 0.0f) m_isJustDodge = false;
	}

	if (m_knockbackTimer > 0.0f) m_knockbackTimer -= deltaTime;

	//ジャスト回避中以外は、コンボシステムの速度補正を反映する
	if (!m_isJustDodge)
	{
		m_speed = m_baseSpeed * m_chainSystem.GetSpeedMultiplier();
	}

	//攻撃時間を管理し、次のコンボまたは攻撃を終了へ移行する
	if (m_isAttacking)
	{
		m_attackTimer -= deltaTime;
		if (m_attackTimer <= 0.0f)
		{
			//次のコンボ入力が受け付けられていれば、攻撃段階を進める
			if (m_hasNextComboInput && m_comboIndex < MAX_COMBO_STEP)
			{
				m_comboIndex++;
				m_attackTimer = m_attackDuration;
				m_hasNextComboInput = false;
				m_hitHistory.Clear();
				m_renderer.ResetAnimation();
				SoundManager::PlaySE(SoundID::Attack);
			}
			else
			{
				//なければ攻撃を終了する
				m_isAttacking = false;
				m_comboIndex = 0;
				m_hasNextComboInput = false;
				m_hitHistory.Clear();
			}
		}
	}

	m_chainSystem.Update(deltaTime);
}

//プレイヤーの入力を受け取り、各アクションを実行する
void Player::HandleInput()
{
	if (Input::IsTrigger(VK_SHIFT) && m_dodgeCooldownTimer <= 0.0f && m_dodgeTimer <= 0.0f) m_dodgeTimer = DODGE_INPUT_WINDOW;
	Attack();
}

//プレイヤーの移動を処理する
void Player::Move(float deltaTime)
{
	//ノックバック中は一定時間プレイヤー操作を制限し、速度による移動だけを行う
	if (m_knockbackTimer > 0.0f && !m_isGrounded)
	{
		m_position.x += m_velocity.x * deltaTime;
		return;
	}

	float direction = 0.0f;
	if (Input::IsHold(VK_LEFT) || Input::IsHold('A')) 
	{ 
		direction -= 1.0f;
		m_facingDirection = -1.0f; 
	}

	if (Input::IsHold(VK_RIGHT) || Input::IsHold('D'))
	{
		direction += 1.0f; 
		m_facingDirection = 1.0f;
	}

	m_velocity.x = direction * m_speed;
	m_position.x += m_velocity.x * deltaTime;
}

//地面にいたときにジャンプ入力があった場合、上方向の速度を与える
void Player::Jump()
{
	if (m_isGrounded && Input::IsTrigger(VK_SPACE))
	{
		m_velocity.y = -m_jumpPower;
		m_isGrounded = false;
	}
}

//攻撃入力を受け取り、コンボの開始、継続を管理する
void Player::Attack()
{
	//ノックバック中は攻撃を受け付けない
	if (m_knockbackTimer > 0.0f) return;

	//攻撃中でなければ、最初のコンボ攻撃を開始する
	if (!m_isAttacking && (Input::IsTrigger('Z') || Input::IsTrigger('J')))
	{
		m_isAttacking = true;
		m_comboIndex = FIRST_COMBO_STEP;
		m_attackTimer = m_attackDuration;
		m_hasNextComboInput = false;
		m_hitHistory.Clear();
		SoundManager::PlaySE(SoundID::Attack);
		return;
	}

	//攻撃中の入力は、次のコンボのための先行入力として扱う
	if (m_isAttacking && (Input::IsTrigger('Z') || Input::IsTrigger('J')))
	{
		if (m_comboIndex < MAX_COMBO_STEP) m_hasNextComboInput = true;
	}
}

//プレイヤーと残像を描画する
void Player::Render(float cameraX, float cameraY)
{

	m_afterImageManager.Render(cameraX, cameraY, GameConfig::CHARA_SPRITE_OFFSET_Y);

	PlayerRenderData data;
	data.position = m_position;
	data.state = m_state;
	data.comboIndex = m_comboIndex;
	data.facingDirection = m_facingDirection;
	data.invincibleTimer = m_invincibleTimer;
	data.isJustDodge = m_isJustDodge;
	data.cameraX = cameraX;
	data.cameraY = cameraY;

	m_renderer.Render(data);
}

//プレイヤーのHPとコンボの情報をUIに表示する
void Player::RenderUI()
{
	PlayerUI::Render(m_hp, m_maxHp, m_chainSystem.GetCount(), m_chainSystem.GetTimer(), m_isJustDodge);
}

void Player::TakeDamage(int damage)
{
	//攻撃方向が指定されていない場合は、現在の向きの正面から攻撃を受けたものとしてノックバックさせる
	TakeDamage(damage, m_position.x + m_facingDirection);
}

//ダメージを受け、HPの減少、死亡、無敵時間、ノックバックを処理する
bool Player::TakeDamage(int damage, float enemyX)
{
	if (m_isDead || m_invincibleTimer > 0.0f) return false;

	m_hp -= damage;
	SoundManager::PlaySE(SoundID::Damage);

	if (m_hp <= 0)
	{
		m_hp = 0;
		m_isDead = true;
	}
	else
	{
		//被弾したら攻撃を中断する
		m_isAttacking = false;
		m_comboIndex = 0;
		m_hasNextComboInput = false;
		m_hitHistory.Clear();

		m_invincibleTimer = DAMAGE_INVINCIBLE_TIME;
		m_knockbackTimer = KNOCKBACK_LOCK_DURATION;

		//攻撃者と反対方向へノックバックさせる
		float knockbackDir = (m_position.x > enemyX) ? 1.0f : -1.0f;
		m_velocity.x = knockbackDir * KNOCKBACK_VELOCITY_X;
		m_velocity.y = KNOCKBACK_VELOCITY_Y;
		m_isGrounded = false;
	}

	return true;
}

//敵の攻撃範囲に対するジャスト回避の成立判定を行う
bool Player::CheckJustDodge(const Rect* enemyAttackRect)
{
	if (m_dodgeTimer <= 0.0f || !enemyAttackRect) return false;

	if (CheckAABB(GetCollisionRect(), *enemyAttackRect))
	{
		m_invincibleTimer = JUST_DODGE_INVINCIBLE_TIME;
		m_speed = JUST_DODGE_SPEED;
		m_isJustDodge = true;
		m_dodgeTimer = 0.0f;
		SoundManager::PlaySE(SoundID::JustDodge);

		//ジャスト回避の成功に合わせてヒットストップを行う
		GameConfig::RequestHitStop(JUST_DODGE_HITSTOP_DURATION, JUST_DODGE_HITSTOP_SCALE);
		return true;
	}
	return false;
}

//コンボ段階に応じたプレイヤーの攻撃判定範囲を取得する
Rect Player::GetAttackRect() const
{
	bool isFinisher = IsFinisherAttack();
	float attackWidth = isFinisher ? FINISHER_ATTACK_WIDTH : NORMAL_ATTACK_WIDTH;
	float attackHeight = isFinisher ? FINISHER_ATTACK_HEIGHT : NORMAL_ATTACK_HEIGHT;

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

//プレイヤーの状態を変更し、アニメーションを先頭から再生する
void Player::ChangeState(PlayerState newState)
{
	if (m_state == newState) return;
	m_state = newState;
	m_renderer.ResetAnimation();
}

//穴に落ちたときにSceneGameから即死処理を行う
void Player::Kill()
{
	m_hp = 0;
	m_isDead = true;
}

//3段目の攻撃中かどうか
bool Player::IsFinisherAttack() const
{
	return m_comboIndex == MAX_COMBO_STEP;
}

//現在のコンボ段階に応じた攻撃力を返す
int Player::GetAttackDamage() const
{
	return IsFinisherAttack() ? FINISHER_ATTACK_DAMAGE : NORMAL_ATTACK_DAMAGE;
}