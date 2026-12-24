#pragma once
#include <vector>

struct BackgroundLayer
{
	int handle = -1;
	float scrollRateX = 0.0f;
	float scrollRateY = 0.0f;
};

class Background
{
public:
	void Initialize();
	void Render(float cameraX, float cameraY);
	void Finalize();

private:
	std::vector<BackgroundLayer> m_layers;
	int BackgroundLayerCount = 5;
};