#include "Camera.h"
#include "Stage.h"
#include "GameConfig.h"
#include "DxLib.h"
#include <algorithm>

namespace
{
	//カメラ追従の補間速度
	constexpr float CAMERA_SMOOTH_SPEED = 10.0f;

	//シェイク用乱数（0〜2000の乱数を1000.0fで割り、-1.0f〜+1.0fの小数へ正規化する）
	constexpr int   SHAKE_RAND_MAX = 2000;
	constexpr float SHAKE_RAND_HALF = 1000.0f;
}


void Camera::Update(float deltaTime, const Vector2D& targetPos, const Stage* stage, bool lockBossArea)
{
	if (!stage) return;

	//追従対象が画面中央に来るようにカメラの目標座標を算出
	float targetCameraX = targetPos.x - GameConfig::SCREEN_CENTER_X;
	float targetCameraY = targetPos.y - GameConfig::SCREEN_CENTER_Y;

	//ステージの端を超えないために最大スクロール量を算出
	float maxCameraX = stage->GetWidth() - GameConfig::SCREEN_WIDTH_F;
	float maxCameraY = stage->GetHeight() - GameConfig::SCREEN_HEIGHT_F;
	if (maxCameraX < 0.0f) maxCameraX = 0.0f;
	if (maxCameraY < 0.0f) maxCameraY = 0.0f;

	//ボス戦中はカメラをステージ最奥に固定
	if (lockBossArea)
	{
		targetCameraX = maxCameraX;
	}

	//ステージ外が映らないようにクランプ
	targetCameraX = Clamp(targetCameraX, 0.0f, maxCameraX);
	targetCameraY = Clamp(targetCameraY, 0.0f, maxCameraY);


	m_x += (targetCameraX - m_x) * CAMERA_SMOOTH_SPEED * deltaTime;
	m_y += (targetCameraY - m_y) * CAMERA_SMOOTH_SPEED * deltaTime;

	m_x = Clamp(m_x, 0.0f, maxCameraX);
	m_y = Clamp(m_y, 0.0f, maxCameraY);

	m_shakeOffsetX = 0.0f;
	m_shakeOffsetY = 0.0f;

	//画面シェイクの揺れ量を計算する
	if (m_shakeTimer > 0.0f)
	{
		m_shakeTimer -= deltaTime;
		float offsetX = ((GetRand(SHAKE_RAND_MAX) / SHAKE_RAND_HALF) - 1.0f) * m_shakeIntensity;
		float offsetY = ((GetRand(SHAKE_RAND_MAX) / SHAKE_RAND_HALF) - 1.0f) * m_shakeIntensity;
		
		if (m_x + offsetX < 0.0f || m_x + offsetX > maxCameraX) offsetX = -offsetX;
		if (m_y + offsetY > maxCameraY) offsetY = -offsetY;

		m_shakeOffsetX = Clamp(m_x + offsetX, 0.0f, maxCameraX) - m_x;
		m_shakeOffsetY = Clamp(m_y + offsetY, 0.0f, maxCameraY) - m_y;

		if (m_shakeTimer <= 0.0f)
		{
			m_shakeTimer = 0.0f;
			m_shakeIntensity = 0.0f;
		}
	}
}

//画面シェイクを開始する(duration: 揺れる秒数, intensity: 最大揺れ幅)
void Camera::RequestShake(float duration, float intensity)
{
	m_shakeTimer = duration;
	m_shakeIntensity = intensity;
}