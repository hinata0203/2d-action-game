#pragma once
#include "Vector2D.h"
#include <vector>

struct AfterImage
{
	Vector2D position;
	int graphHandle = -1;
	float facingDirection = 1.0f;
	float alpha = 255.0f;
};

class AfterImageManager
{
public:
	void Update(float deltaTime);
	void Render(float cameraX, float cameraY, int offsetY);
	void Spawn(const Vector2D& pos, int handle, float direction, float alpha = 180.0f);
	void Clear();

private:
	std::vector<AfterImage> m_afterImages;
};