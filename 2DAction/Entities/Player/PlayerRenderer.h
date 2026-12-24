#pragma once
#include "PlayerState.h"
#include "Vector2D.h"
#include "Collision.h"
#include <vector>
#include <unordered_map>

struct PlayerRenderData
{
	Vector2D position = { 0.0f, 0.0f };
	PlayerState state = PlayerState::Idle;
	int comboIndex = 0;
	float facingDirection = 1.0f;
	float invincibleTimer = 0.0f;
	bool isJustDodge = false;
	float cameraX = 0.0f;
	float cameraY = 0.0f;
};

class PlayerRenderer
{
public:
	void UpdateAnimation(float deltaTime, PlayerState state, int comboIndex);
	void Render(const PlayerRenderData& data);

	void SetStateHandles(PlayerState state, const std::vector<int>& handles) { m_stateGraphHandles[state] = handles; }
	void SetComboHandles(int comboIndex, const std::vector<int>& handles) { m_comboGraphHandles[comboIndex] = handles; }

	int GetCurrentFrameHandle(PlayerState state, int comboIndex) const;
	void ResetAnimation() { m_animFrame = 0; m_animTimer = 0.0f; }
private:
	const std::vector<int>* FindFrameHandles(PlayerState state, int comboIndex) const;

	int m_animFrame = 0;
	float m_animTimer = 0.0f;
	float m_animSpeed = 0.1f;
	std::unordered_map<PlayerState, std::vector<int>> m_stateGraphHandles;
	std::unordered_map<int, std::vector<int>> m_comboGraphHandles;
};