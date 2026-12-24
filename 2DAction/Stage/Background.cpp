#include "Background.h"
#include "DxLib.h"
#include "GameConfig.h"
#include <cmath>

//背景の初期化と画像リソースの読み込み
void Background::Initialize()
{
	m_layers.clear();

	//奥から手前の順にレイヤー画像を定義
	const TCHAR* paths[] = {
		TEXT("2 Background/Day/1.png"),
		TEXT("2 Background/Day/2.png"),
		TEXT("2 Background/Day/3.png"),
		TEXT("2 Background/Day/4.png"),
		TEXT("2 Background/Day/5.png")
	};

	//手前のレイヤーほどスクロール倍率を高く設定
	//ゲーム内での遠近法を演出するため
	float scrollRates[] = { 0.05f, 0.2f, 0.4f, 0.6f, 0.8f };

	for (int i = 0; i < BackgroundLayerCount; i++)
	{
		int handle = LoadGraph(paths[i]);
		if (handle != -1)
		{
			BackgroundLayer layer;
			layer.handle = handle;
			layer.scrollRateX = scrollRates[i];
			layer.scrollRateY = 0.05f;
			m_layers.push_back(layer);
		}
	}
}

//カメラの移動量に応じて背景をスクロールさせて描画する
void Background::Render(float cameraX, float cameraY)
{
	for (const auto& layer : m_layers)
	{
		if (layer.handle == -1) continue;

		
		int imgWidth = 0, imgHeight = 0;
		GetGraphSize(layer.handle, &imgWidth, &imgHeight);

		if (imgWidth <= 0 || imgHeight <= 0) continue;

		//画面の高さに収まるように拡大率と描画幅を取得
		float scale = static_cast<float>(GameConfig::SCREEN_HEIGHT) / static_cast<float>(imgHeight);
		float renderWidth = imgWidth * scale;

		//カメラ移動量とレイヤーごとの倍率からスクロール量を計算
		float offsetX = cameraX * layer.scrollRateX;

		//背景画像の幅を基準にスクロールの位置を循環させる
		//画像を繰り返し描画することで、背景が途切れないようにする
		float drawX = -fmodf(offsetX, renderWidth);
		if (drawX > 0.0f) drawX -= renderWidth;

		int drawY = static_cast<int>(-cameraY * layer.scrollRateY);


		//画面の右端が埋まるまで背景画像を横に並べて描画
		while (drawX < GameConfig::SCREEN_WIDTH)
		{
			int left = static_cast<int>(drawX);
			int top = drawY;
			int right = static_cast<int>(drawX + renderWidth);
			int bottom = drawY + GameConfig::SCREEN_HEIGHT;

			DrawExtendGraph(left, top, right, bottom, layer.handle, TRUE);
			drawX += renderWidth;
		}
	}
}

//読み込んだ背景画像のグラフィックメモリを解放する
void Background::Finalize()
{
	for (auto& layer : m_layers)
	{
		if (layer.handle != -1)
		{
			DeleteGraph(layer.handle);
			layer.handle = -1;
		}
	}
	m_layers.clear();
}