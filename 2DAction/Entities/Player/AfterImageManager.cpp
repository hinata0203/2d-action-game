#include "AfterImageManager.h"
#include "DxLib.h"

namespace
{
	//残像のフェードアウト・描画設定
	constexpr float ALPHA_DECAY_SPEED = 600.0f; 
	constexpr double AFTERIMAGE_SCALE = 1.0;
	constexpr double AFTERIMAGE_ANGLE = 0.0;
	constexpr int   INVALID_GRAPH_HANDLE = -1;
}


void AfterImageManager::Update(float deltaTime)
{
	//残像の透明度を時間経過で減らし、完全に透明になったものから削除する
	for (auto it = m_afterImages.begin(); it != m_afterImages.end();)
	{
		it->alpha -= ALPHA_DECAY_SPEED * deltaTime;
		if (it->alpha <= 0.0f)
		{
			it = m_afterImages.erase(it);
		}
		else
		{
			++it;
		}
	}
}

void AfterImageManager::Render(float cameraX, float cameraY, int offsetY)
{
	if (m_afterImages.empty()) return;

	//新しい残像ほど手前に重なるよう、古い残像から順に半透明で描画する
	for (const auto& img : m_afterImages)
	{
		int screenX = static_cast<int>(img.position.x - cameraX);
		int screenY = static_cast<int>(img.position.y - cameraY) - offsetY;
		int turnFlag = (img.facingDirection < 0.0f) ? TRUE : FALSE;

		SetDrawBlendMode(DX_BLENDMODE_ALPHA, static_cast<int>(img.alpha));
		DrawRotaGraph(screenX, screenY, AFTERIMAGE_SCALE, AFTERIMAGE_ANGLE, img.graphHandle, TRUE, turnFlag);
	}

	//以降の通常描画に影響しないようブレンドモードを元に戻す
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void AfterImageManager::Spawn(const Vector2D& pos, int handle, float direction, float alpha)
{
	if (handle <= INVALID_GRAPH_HANDLE) return;
	m_afterImages.push_back({ pos, handle, direction, alpha });
}

void AfterImageManager::Clear()
{
	m_afterImages.clear();
}