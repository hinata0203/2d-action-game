#pragma once

template <typename T>
inline T Clamp(T value, T minVal, T maxVal)
{
	if (value < minVal) return minVal;
	if (value > maxVal) return maxVal;
	return value;
}

namespace GameConfig
{
	//画面解像度設定（int型）
	constexpr int SCREEN_WIDTH = 1280;
	constexpr int SCREEN_HEIGHT = 720;

	//キャラクター描画設定
	//128pxのスプライトの足元を当たり判定の下端付近に合わせるため、描画位置を上にずらす量
	constexpr int CHARA_SPRITE_OFFSET_Y = 36;

	//画面解像度設定（float型：int型からキャスト生成して二重管理を防止）
	constexpr float SCREEN_WIDTH_F = static_cast<float>(SCREEN_WIDTH);
	constexpr float SCREEN_HEIGHT_F = static_cast<float>(SCREEN_HEIGHT);
	
	//カメラ注視用の画面中央オフセット
	constexpr float SCREEN_CENTER_X = SCREEN_WIDTH_F * 0.5f; // 640.0f
	constexpr float SCREEN_CENTER_Y = SCREEN_HEIGHT_F * 0.5f; // 360.0f


	//物理パラメータ
	constexpr float DEFAULT_GRAVITY = 980.0f;

	extern bool g_isDebugRender;

	//タイムスケール制御
	extern float g_timeScale;
	extern float g_hitStopTimer;

	//ヒットストップ・タイムスローを発動する関数
	void RequestHitStop(float duration, float scale = 0.0f);
}