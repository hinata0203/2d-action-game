#pragma once
#include "Vector2D.h"
#include "Collision.h"

class Character
{
public:
	virtual ~Character() = default;

	virtual void Initialize();
	virtual void Update(float deltaTime);
	virtual void Render(float cameraX, float cameraY) = 0;

	virtual bool ResolveGroundCollision(const Rect& ground);
	virtual bool ResolveWallCollision(const Rect& wall);

	Vector2D GetPosition() const { return m_position; }
	void SetPosition(const Vector2D& pos) { m_position = pos; }

	Vector2D GetVelocity() const { return m_velocity; }
	void SetVelocity(const Vector2D& vel) { m_velocity = vel; }

	Rect GetCollisionRect() const;
	bool IsGrounded() const { return m_isGrounded; }

	bool IsDead() const { return m_isDead; }
	void SetGrounded(bool grounded) { m_isGrounded = grounded; }


	virtual void TakeDamage(int damage) {}

protected:
	virtual void ApplyGravity(float deltaTime);

protected:
	Vector2D m_position = { 0.0f, 0.0f };
	Vector2D m_velocity = { 0.0f, 0.0f };

	float m_halfWidth = 16.0f;
	float m_halfHeight = 24.0f;

	float m_gravity = 980.0f;
	bool  m_isGrounded = false;
	bool  m_isDead = false;
};