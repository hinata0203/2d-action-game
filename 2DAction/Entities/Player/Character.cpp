#include "Character.h"
#include <algorithm>

namespace
{
	constexpr float MAX_FALL_SPEED = 700.0f;
}
void Character::Initialize()
{
	m_position = { 0.0f, 0.0f };
	m_velocity = { 0.0f, 0.0f };
	m_isGrounded = false;
}

void Character::Update(float deltaTime)
{
	m_isGrounded = false;
	ApplyGravity(deltaTime);
}

//重力加速度による落下速度の更新とY座標への反映
void Character::ApplyGravity(float deltaTime)
{
	m_velocity.y += m_gravity * deltaTime;
	if (m_velocity.y > MAX_FALL_SPEED) m_velocity.y = MAX_FALL_SPEED;
	m_position.y += m_velocity.y * deltaTime;
}

//当たり判定の矩形を生成する
Rect Character::GetCollisionRect() const
{
	Rect rect;
	rect.left = m_position.x - m_halfWidth;
	rect.top = m_position.y - m_halfHeight;
	rect.right = m_position.x + m_halfWidth;
	rect.bottom = m_position.y + m_halfHeight;
	return rect;
}

//床・天井の衝突結果に応じた速度の変更と接地状態の管理
bool Character::ResolveGroundCollision(const Rect& ground)
{
	GroundHitType hit = ::ResolveGroundCollision(
		m_position.x, m_position.y, m_velocity.y,
		m_halfWidth, m_halfHeight, ground
	);

	if (hit == GroundHitType::Floor)
	{
		m_velocity.y = 0.0f;
		m_isGrounded = true;
		return true;
	}
	else if (hit == GroundHitType::Ceiling)
	{
		m_velocity.y = 0.0f;
		return true;
	}

	return false;
}

//壁の衝突結果に応じた水平速度のリセット
bool Character::ResolveWallCollision(const Rect& wall)
{
	if (::ResolveWallCollision(m_position.x, m_position.y, m_halfWidth, m_halfHeight, wall))
	{
		m_velocity.x = 0.0f;
		return true;
	}

	return false;
}