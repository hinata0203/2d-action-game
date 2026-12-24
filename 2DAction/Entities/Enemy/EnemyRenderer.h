#pragma once
#include "EnemyState.h"
#include "Vector2D.h"
#include "Collision.h"
#include <vector>
#include <unordered_map>

struct EnemyRenderData
{
	Vector2D position = { 0.0f, 0.0f };
	EnemyState state = EnemyState::Idle;
	float facingDirection = -1.0f;
	int hp = 0;
	int maxHp = 1;
	Rect collisionRect = { 0.0f, 0.0f, 0.0f, 0.0f };
	float cameraX = 0.0f;
	float cameraY = 0.0f;
};

class EnemyRenderer
{
public:
	void UpdateAnimation(float deltaTime, EnemyState state);
	void Render(const EnemyRenderData& data);
	void SetStateHandles(EnemyState state, const std::vector<int>& handles) { m_stateGraphHandles[state] = handles; }
	void ResetAnimation() { m_animFrame = 0; m_animTimer = 0; }

	void SetRageVisual(bool inEnraged, bool isFlashing)
	{
		m_isEnraged = inEnraged;
		m_isFlashing = isFlashing;
	}
private:
	int m_animFrame = 0;
	float m_animTimer = 0.0f;
	float m_animSpeed = 0.12f;
	std::unordered_map<EnemyState, std::vector<int>> m_stateGraphHandles;

	bool m_isEnraged = false;
	bool m_isFlashing = false;
};