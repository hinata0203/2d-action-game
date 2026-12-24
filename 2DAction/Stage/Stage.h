#pragma once
#include <vector>
#include <unordered_map>
#include "Collision.h"


struct Terrain
{
	Rect collision;
	int tileId = 0;
};

class Stage
{
public:
	static constexpr int MapWidth = 75;
	static constexpr int MapHeight = 10;
	static constexpr float TileSize = 48.0f;

	void Initialize();
	void Render(float cameraX, float cameraY);

	const std::vector<Terrain>& GetTerrains() const;

	float GetWidth() const;
	float GetHeight() const;

	float GetGroundTopY() const;

	void SetTileGraph(int tileId, int graphHandle);
	void SetTileGraphs(const std::vector<int>& handles);

	bool IsSolidTileAt(float worldX, float worldY) const;

private:
	std::vector<Terrain> m_terrains;
	std::unordered_map<int, int> m_tileHandles;
};