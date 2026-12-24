#include "SceneTitle.h"
#include "DxLib.h"
#include "Input.h"
#include "SceneManager.h"
#include "GameConfig.h"
#include "Color.h"
#include <Windows.h>

namespace
{
	// 画面装飾ラインのレイアウト
	constexpr int DECOR_LINE_MARGIN_X = 40;
	constexpr int DECOR_TOP_LINE_Y = 40;
	constexpr int DECOR_BOTTOM_LINE_OFFSET = 60; // 画面下端からの距離

	// テキスト配置オフセット
	constexpr int TITLE_OFFSET_X = -120;
	constexpr int TITLE_OFFSET_Y = -80;
	constexpr int PROMPT_OFFSET_X = -110;
	constexpr int PROMPT_OFFSET_Y = 60;
	constexpr int CONTROLS_X = 20;
	constexpr int CONTROLS_BOTTOM_OFFSET = 40; // 画面下端からの距離

	// 点滅アニメーション設定
	constexpr float PROMPT_BLINK_SPEED = 2.0f; // 1秒あたりの点滅切り替え回数
	constexpr int   PROMPT_BLINK_CYCLE = 2;

	// カラー定義（R, G, B）
	constexpr ColorRGB COLOR_BG = { 15,  20,  35 }; // 背景の濃紺
	constexpr ColorRGB COLOR_DECOR_LINE = { 80, 140, 200 }; // 上下装飾ラインの青
	constexpr ColorRGB COLOR_TITLE_TEXT = { 100, 200, 255 }; // タイトルロゴの水色
	constexpr ColorRGB COLOR_PROMPT_TEXT = { 255, 255, 255 }; // 開始案内の白
	constexpr ColorRGB COLOR_CONTROLS_TEXT = { 120, 150, 180 }; // 操作説明の薄青灰

}

void SceneTitle::Initialize()
{
	m_blinkTimer = 0.0f;
}

void SceneTitle::Update(float deltaTime)
{
	// 点滅タイマー更新
	m_blinkTimer += deltaTime;

	// SPACEキーかENTERキーでゲーム開始
	if (Input::IsTrigger(VK_SPACE) || Input::IsTrigger(VK_RETURN))
	{
		if (m_sceneManager)
		{
			m_sceneManager->ChangeScene(SceneType::Game);
		}
	}
}

void SceneTitle::Render()
{
	int centerX = static_cast<int>(GameConfig::SCREEN_CENTER_X);
	int centerY = static_cast<int>(GameConfig::SCREEN_CENTER_Y);

	// 画面全体の背景描画
	DrawBox(0, 0, GameConfig::SCREEN_WIDTH, GameConfig::SCREEN_HEIGHT, ToDxColor(COLOR_BG), TRUE);

	// 上下の装飾ライン
	unsigned int lineColor = ToDxColor(COLOR_DECOR_LINE);
	DrawLine(DECOR_LINE_MARGIN_X, DECOR_TOP_LINE_Y, GameConfig::SCREEN_WIDTH - DECOR_LINE_MARGIN_X, DECOR_TOP_LINE_Y, lineColor);
	DrawLine(
		DECOR_LINE_MARGIN_X, GameConfig::SCREEN_HEIGHT - DECOR_BOTTOM_LINE_OFFSET,
		GameConfig::SCREEN_WIDTH - DECOR_LINE_MARGIN_X, GameConfig::SCREEN_HEIGHT - DECOR_BOTTOM_LINE_OFFSET,
		lineColor
	);

	// タイトルロゴテキスト
	DrawString(
		centerX + TITLE_OFFSET_X,
		centerY + TITLE_OFFSET_Y,
		TEXT("2D Action Game"),
		ToDxColor(COLOR_TITLE_TEXT)
	);

	// 点滅する開始案内
	if (static_cast<int>(m_blinkTimer * PROMPT_BLINK_SPEED) % PROMPT_BLINK_CYCLE == 0)
	{
		DrawString(
			centerX + PROMPT_OFFSET_X,
			centerY + PROMPT_OFFSET_Y,
			TEXT("スペースキーでゲームを始める"),
			ToDxColor(COLOR_PROMPT_TEXT)
		);
	}

	// 操作説明
	DrawString(
		CONTROLS_X,
		GameConfig::SCREEN_HEIGHT - CONTROLS_BOTTOM_OFFSET,
		TEXT("移動:[A]/[D] or ←/→ | ジャンプ:[SPACE] | 攻撃:[Z] or [J] | 回避:[SHIFT]"),
		ToDxColor(COLOR_CONTROLS_TEXT)
	);
}