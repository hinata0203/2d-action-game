#include "Character.h"
#include <algorithm>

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

//床や天井との衝突判定と押し戻し処理
bool Character::ResolveGroundCollision(const Rect& ground)
{
	Rect myRect = GetCollisionRect();

	//矩形同士が重なっていなければ判定終了
	if (myRect.right <= ground.left || myRect.left >= ground.right) return false;
	if (myRect.bottom <= ground.top || myRect.top >= ground.bottom) return false;

	//上辺と下辺へのめりこみ量を算出
	float overlapTop = myRect.bottom - ground.top;
	float overlapBottom = ground.bottom - myRect.top;

	//壁の側面を歩いている際に床判定へ誤爆するのを防ぐための許容量
	constexpr float TOLERANCE = 12.0f;

	//落下中に床の上面にのめりこんだ場合:床の上に押し戻して接地状態にする
	if (m_velocity.y >= 0.0f && overlapTop <= TOLERANCE)
	{
		m_position.y = ground.top - m_halfHeight;
		m_velocity.y = 0.0f;
		m_isGrounded = true;
		return true;
	}
	//上昇中に天井の下面に頭をぶつけた場合:天井の下に押し戻して上昇速度を止める
	else if (m_velocity.y < 0.0f && overlapBottom <= TOLERANCE)
	{
		m_position.y = ground.bottom + m_halfHeight;
		m_velocity.y = 0.0f;                       
		return true;
	}

	return false;
}

//左右の壁との衝突判定と押し戻し処理
bool Character::ResolveWallCollision(const Rect& wall)
{
	Rect myRect = GetCollisionRect();

	if (!CheckAABB(myRect, wall)) return false;

	//壁の左右面それぞれののめりこみ量を算出
	float overlapLeft = myRect.right - wall.left;
	float overlapRight = wall.right - myRect.left;

	//めり込み量が浅いほうへ押し戻し、水平速度をリセット
	if (overlapLeft < overlapRight)
	{
		m_position.x = wall.left - m_halfWidth;
		m_velocity.x = 0.0f;
	}
	else
	{
		m_position.x = wall.right + m_halfWidth;
		m_velocity.x = 0.0f;
	}

	return true;
}