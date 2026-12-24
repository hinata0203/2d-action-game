#include "Collision.h"
#include "Character.h"
#include <algorithm>

bool CheckAABB(const Rect& a, const Rect& b)
{
	if (a.right <= b.left)   return false;
	if (a.left >= b.right)   return false;
	if (a.bottom <= b.top)   return false;
	if (a.top >= b.bottom)   return false;
	return true;
}

// キャラクター同士の接触判定と位置補正
void ResolveCharacterCollision(Character& a, Character& b)
{
	Rect rA = a.GetCollisionRect();
	Rect rB = b.GetCollisionRect();

	if (!CheckAABB(rA, rB)) return;

	float overlapLeft = rA.right - rB.left;
	float overlapRight = rB.right - rA.left;

	if (overlapLeft < overlapRight)
	{
		float push = overlapLeft * 0.5f;
		Vector2D posA = a.GetPosition();
		Vector2D posB = b.GetPosition();
		a.SetPosition(Vector2D(posA.x - push, posA.y));
		b.SetPosition(Vector2D(posB.x + push, posB.y));
	}
	else
	{
		float push = overlapRight * 0.5f;
		Vector2D posA = a.GetPosition();
		Vector2D posB = b.GetPosition();
		a.SetPosition(Vector2D(posA.x + push, posA.y));
		b.SetPosition(Vector2D(posB.x - push, posB.y));
	}
}

//床・天井との重なり量計算と位置補正（速度方向 velY は侵入面の判定にのみ使用）
GroundHitType ResolveGroundCollision(float posX, float &posY, float velY, float halfWidth, float halfHeight, const Rect& ground)
{
	Rect myRect;
	myRect.left = posX - halfWidth;
	myRect.right = posX + halfWidth;
	myRect.top = posY - halfHeight;
	myRect.bottom = posY + halfHeight;

	if (!CheckAABB(myRect, ground)) return GroundHitType::None;

	//床と天井へのめり込み量を計算
	float overlapTop = myRect.bottom - ground.top;
	float overlapBottom = ground.bottom - myRect.top;

	constexpr float TOLERANCE = 12.0f;

	// 床に衝突した場合：床の上へ位置を補正
	if (velY >= 0.0f && overlapTop <= TOLERANCE)
	{
		posY = ground.top - halfHeight;
		return GroundHitType::Floor;
	}
	//天井に衝突した場合：天井の下へ位置を補正
	else if (velY < 0.0f && overlapBottom <= TOLERANCE)
	{
		posY = ground.bottom + halfHeight;
		return GroundHitType::Ceiling;
	}

	return GroundHitType::None;
}

//壁との重なり量の計算と位置補正
bool ResolveWallCollision(float& posX, float posY, float halfWidth, float halfHeight, const Rect& wall)
{
	Rect myRect;
	myRect.left = posX - halfWidth;
	myRect.right = posX + halfWidth;
	myRect.top = posY - halfHeight;
	myRect.bottom = posY + halfHeight;

	if (!CheckAABB(myRect, wall)) return false;

	//左右のめり込み量を計算
	float overlapLeft = myRect.right - wall.left;
	float overlapRight = wall.right - myRect.left;

	//重なりが少ない方向へ位置を補正
	if (overlapLeft < overlapRight)
	{
		posX = wall.left - halfWidth;
	}
	else
	{
		posX = wall.right + halfWidth;
	}

	return true;
}