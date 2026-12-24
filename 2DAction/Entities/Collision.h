#pragma once
#include "Vector2D.h"


class Character;

struct Rect
{
	float left;
	float top;
	float right;
	float bottom;
};

enum class GroundHitType
{
	None,    //Õ“Ë‚È‚µ
	Floor,   //°‚ÉÕ“Ë‚µ‚Äã‚Ö‰Ÿ‚µ–ß‚µ‚½
	Ceiling  //“Vˆä‚ÉÕ“Ë‚µ‚Ä‰º‚Ö‰Ÿ‚µ–ß‚µ‚½
};

bool CheckAABB(const Rect& a, const Rect& b);
bool ResolveWallCollision(float& x, float y, float halfWidth, float halfHeight, const Rect& wall);

GroundHitType ResolveGroundCollision(float posX, float& posY, float velY, float halfWidth, float halfHeight, const Rect& ground); 
void ResolveCharacterCollision(Character& a, Character& b);