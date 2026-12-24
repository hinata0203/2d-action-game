#include "Stage.h"
#include "DxLib.h"
#include "GameConfig.h"
#include "Color.h"

namespace
{
	//タイルID,マップ上の地表位置
	constexpr int EMPTY_TILE_ID = 0;  
	constexpr int GROUND_SURFACE_ROW = 8;

	//無効グラフィックハンドル
	constexpr int INVALID_GRAPH_HANDLE = -1;

	//タイル画像未設定時に使用するデバッグ描画用の色
	constexpr ColorRGB COLOR_GROUND = { 100, 180, 100 };
	constexpr ColorRGB COLOR_WALL = { 150, 100,  50 };
	constexpr ColorRGB COLOR_ONEWAY = { 200, 200, 100 }; 
	constexpr ColorRGB COLOR_DAMAGE_FLOOR = { 200,  50,  50 }; 
	constexpr ColorRGB COLOR_TILE_BORDER = { 40,  40,  40 }; 


	//マップの下端を画面下端に合わせるためのY座標オフセットを算出する
	float CalcMapOffsetY()
	{
		const float mapTotalHeight = Stage::MapHeight * Stage::TileSize;
		return GameConfig::SCREEN_HEIGHT_F - mapTotalHeight;
	}
}

void Stage::Initialize()
{
	m_terrains.clear();

	// ステージタイル配置データ
	//0: 空白, 2: 地表タイル, 8: 地中・壁タイル
	int map[MapHeight][MapWidth] = {
		//行0〜3:上部の空間と右端の壁
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2},

		//行4：空中足場と右端の壁
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8},
		//行5:空中足場と壁
		{0,0,0,0,0,0,0,0,0,0,2,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,8,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8},
		//行6:複数の足場と壁
		{0,0,0,0,0,0,2,2,0,0,0,0,0,0,0,0,0,0,2,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,0,0,0,8,8,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8},
		//行7：段差と壁
		{0,0,0,0,0,0,8,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,8,8,0,0,8,8,8,0,0,0,0,0, 0,8,8,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8},
		//行8：地表
		{2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,0,2,2,2,2,2,2,8,8,8,2,2,8,8,8,2,2,2,2,2, 2,8,8,8,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2},
		//行9：地下
		{8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,0,0,8,8,8,8,8,8,8,8,8,8,8,8,8,0,0,0,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8, 8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8}
	};

	//マップ全体の配置をワールド座標に変換するためのY座標オフセット
	const float offsetY = CalcMapOffsetY();

	for (int y = 0; y < MapHeight; y++)
	{
		for (int x = 0; x < MapWidth; x++)
		{
			int tileType = map[y][x];

			//空白タイルは地形として登録しない
			if (tileType == EMPTY_TILE_ID) continue;

			Terrain terrain;
			terrain.tileId = tileType;
	

			//タイルのマップ座標からワールド座標の当たり判定の矩形を登録する
			terrain.collision.left = x * TileSize;
			terrain.collision.right = (x + 1) * TileSize;
			terrain.collision.top = offsetY + (y * TileSize);
			terrain.collision.bottom = offsetY + ((y + 1) * TileSize);

			//空白以外のタイルを地形リストに登録する
			m_terrains.push_back(terrain);
		}
	}
}

void Stage::SetTileGraph(int tileId, int graphHandle)
{
	//タイルIDと描画に使用する画像ハンドルを対応付ける
	m_tileHandles[tileId] = graphHandle;
}

void Stage::Render(float cameraX, float cameraY)
{
	for (const Terrain& terrain : m_terrains)
	{
		//ワールド座標からカメラ座標を引き、画面上の描画座標に変換する
		int screenLeft = static_cast<int>(terrain.collision.left - cameraX);
		int screenTop = static_cast<int>(terrain.collision.top - cameraY);
		int screenRight = static_cast<int>(terrain.collision.right - cameraX);
		int screenBottom = static_cast<int>(terrain.collision.bottom - cameraY);

		//画面外のタイルは描画を省略する
		if (screenRight < 0 || screenLeft > GameConfig::SCREEN_WIDTH ||
			screenBottom < 0 || screenTop > GameConfig::SCREEN_HEIGHT)
		{
			continue;
		}

		auto it = m_tileHandles.find(terrain.tileId);
		if (it != m_tileHandles.end() && it->second != INVALID_GRAPH_HANDLE)
		{

			//対応する画像が登録されていれば、タイル画像を描画する
			DrawExtendGraph(screenLeft, screenTop, screenRight, screenBottom, it->second, TRUE);
		}
		else
		{
			//画像未設定時のフォールバック矩形描画
			DrawBox(screenLeft, screenTop, screenRight, screenBottom, ToDxColor(COLOR_GROUND), TRUE);

			//タイルの境界を表示して配置を確認しやすくなる
			DrawBox(screenLeft, screenTop, screenRight, screenBottom, ToDxColor(COLOR_TILE_BORDER), FALSE);
		}
	}
}

const std::vector<Terrain>& Stage::GetTerrains() const
{
	return m_terrains;
}

float Stage::GetWidth() const
{
	return MapWidth * TileSize;
}

float Stage::GetHeight() const
{
	return MapHeight * TileSize;
}

void Stage::SetTileGraphs(const std::vector<int>& handles)
{
	for (size_t i = 0; i < handles.size(); i++)
	{

		//配列の要素番号とタイルIDの開始番号の差を補正して登録する
		m_tileHandles[static_cast<int>(i + 1)] = handles[i];
	}
}

float Stage::GetGroundTopY() const
{
	//地表のマップ行番号からワールド座標上のY座標を求める
	return CalcMapOffsetY() + (GROUND_SURFACE_ROW * TileSize);
}

bool Stage::IsSolidTileAt(float worldX, float worldY) const
{
	const float offsetY = CalcMapOffsetY();

	//ワールド座標をタイル単位のマップ座標に変換する
	int tileX = static_cast<int>(worldX / TileSize);
	int tileY = static_cast<int>((worldY - offsetY) / TileSize);

	//マップの範囲外は地形として扱わない
	if (tileX < 0 || tileX >= Stage::MapWidth || tileY < 0 || tileY >= Stage::MapHeight)
	{
		return false;
	}


	//指定座標を含む地形が存在するか調べる
	for (const Terrain& terrain : m_terrains)
	{
		if (terrain.collision.left <= worldX && worldX < terrain.collision.right &&
			terrain.collision.top <= worldY && worldY < terrain.collision.bottom)
		{
			return true;
		}
	}
	return false;
}