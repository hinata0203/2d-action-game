#pragma once
#include "Vector2D.h"

class Stage;

class Camera
{
public:
	void Update(float deltaTime, const Vector2D& targetPos, const Stage* stage, bool lockBossArea);
	void RequestShake(float duration, float intensity);

	float GetX() const { return m_x + m_shakeOffsetX; }
	float GetY() const { return m_y + m_shakeOffsetY; }

private:
	float m_x = 0.0f;
	float m_y = 0.0f;

	float m_shakeOffsetX = 0.0f;
	float m_shakeOffsetY = 0.0f;
	float m_shakeTimer = 0.0f;
	float m_shakeIntensity = 0.0f;
};