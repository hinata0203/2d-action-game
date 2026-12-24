#include "EnemyRenderer.h"
#include "DxLib.h"
#include "GameConfig.h"


namespace
{
	//スプライト描画設定
	constexpr double SPRITE_SCALE = 1.0;
	constexpr double SPRITE_ANGLE = 0.0;

	//フェーズ2（狂暴化）の明滅・輝度設定
	constexpr int FLASH_INTERVAL_MS = 50;  
	constexpr int FLASH_CYCLE_COUNT = 2;   

	constexpr int BRIGHT_MAX = 255;
	constexpr int FLASH_STRONG_GB = 60;  
	constexpr int FLASH_LIGHT_GB = 180; 
	constexpr int ENRAGED_NORMAL_GB = 130; 

	//頭上HPバー設定
	constexpr int HP_BAR_WIDTH = 32;
	constexpr int HP_BAR_HEIGHT = 4;
	constexpr int HP_BAR_OFFSET_Y = 10;

	constexpr int HP_BG_COLOR_RGB = 40;  
	constexpr int HP_FILL_COLOR_R = 230;
	constexpr int HP_FILL_COLOR_G = 50;
	constexpr int HP_FILL_COLOR_B = 50;
}

void EnemyRenderer::UpdateAnimation(float deltaTime, EnemyState state)
{
	auto it = m_stateGraphHandles.find(state);
	if (it == m_stateGraphHandles.end() || it->second.empty()) return;

	int totalFrames = static_cast<int>(it->second.size());

	m_animTimer += deltaTime;
	if (m_animTimer >= m_animSpeed)
	{
		m_animTimer = 0.0f;
		if (state == EnemyState::Attack || state == EnemyState::Damage || state == EnemyState::Dead || state == EnemyState::Roar)
		{
			if (m_animFrame < totalFrames - 1) m_animFrame++;
		}
		else
		{
			m_animFrame = (m_animFrame + 1) % totalFrames;
		}
	}
}

//敵のスプライトとHPバーを描画する
void EnemyRenderer::Render(const EnemyRenderData& data)
{

	//ワールド座標から画面座標への変換
	int screenX = static_cast<int>(data.position.x - data.cameraX);
	int screenY = static_cast<int>(data.position.y - data.cameraY) - GameConfig::CHARA_SPRITE_OFFSET_Y;

	//向きに応じてスプライトの左右反転を設定
	int turnFlag = (data.facingDirection < 0.0f) ? TRUE : FALSE;

	auto it = m_stateGraphHandles.find(data.state);
	if (it != m_stateGraphHandles.end() && !it->second.empty())
	{
		int frameCount = static_cast<int>(it->second.size());

		//現在のアニメーションフレームが範囲外にならないように補正
		int safeFrame = (m_animFrame >= frameCount) ? (frameCount - 1) : m_animFrame;

		//フェーズ2（狂暴化）した時の演出
		if (m_isFlashing)
		{
			int pulse = static_cast<int>(GetNowCount() / FLASH_INTERVAL_MS) % FLASH_CYCLE_COUNT;
			if (pulse == 0)
			{
				SetDrawBright(BRIGHT_MAX, FLASH_STRONG_GB, FLASH_STRONG_GB);
			}
			else
			{
				SetDrawBright(BRIGHT_MAX, FLASH_LIGHT_GB, FLASH_LIGHT_GB);
			}
		}
		else if (m_isEnraged)
		{
			SetDrawBright(BRIGHT_MAX, ENRAGED_NORMAL_GB, ENRAGED_NORMAL_GB);
		}

		//現在の状態、フレーム、向きに応じてスプライトを描画
		DrawRotaGraph(screenX, screenY, SPRITE_SCALE, SPRITE_ANGLE, it->second[safeFrame], TRUE, turnFlag);

		if (m_isFlashing || m_isEnraged)
		{
			SetDrawBright(BRIGHT_MAX, BRIGHT_MAX, BRIGHT_MAX);
		}
	}

	//敵の頭上HPバー描画
	if (data.hp < data.maxHp && data.maxHp > 0)
	{
		int barLeft = screenX - (HP_BAR_WIDTH / 2);
		int barTop = static_cast<int>(data.collisionRect.top - data.cameraY) - HP_BAR_OFFSET_Y;

		//現在のHP割合からゲージの幅を計算
		float hpRate = static_cast<float>(data.hp) / static_cast<float>(data.maxHp);
		int currentWidth = static_cast<int>(HP_BAR_WIDTH * hpRate);

		unsigned int bgColor = GetColor(HP_BG_COLOR_RGB, HP_BG_COLOR_RGB, HP_BG_COLOR_RGB);
		unsigned int fillColor = GetColor(HP_FILL_COLOR_R, HP_FILL_COLOR_G, HP_FILL_COLOR_B);

		//HPバーの背景と現在HPに応じたゲージを描画
		DrawBox(barLeft, barTop, barLeft + HP_BAR_WIDTH, barTop + HP_BAR_HEIGHT, bgColor, TRUE);
		if (currentWidth > 0)
		{
			DrawBox(barLeft, barTop, barLeft + currentWidth, barTop + HP_BAR_HEIGHT, fillColor, TRUE);
		}
	}
}