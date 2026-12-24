#include "SceneManager.h"
#include "DxLib.h"
#include "Input.h"
#include "GameConfig.h"
#include "Color.h"
#include <Windows.h>

namespace
{
	//リザルトボードのレイアウト
	constexpr int BOARD_WIDTH = 360;
	constexpr int BOARD_HEIGHT = 220;
	constexpr int BOARD_OFFSET_Y = -90;

	constexpr int TITLE_OFFSET_X = -60;
	constexpr int TITLE_OFFSET_Y = 20;
	constexpr int LINE_MARGIN_X = 20;
	constexpr int LINE_OFFSET_Y = 50;

	constexpr int RESULT_PADDING_X = 40;
	constexpr int TIME_TEXT_OFFSET_Y = 75;
	constexpr int CHAIN_TEXT_OFFSET_Y = 110;

	constexpr int PROMPT_OFFSET_X = -100;
	constexpr int PROMPT_OFFSET_Y = 30;

	//時間変換・点滅アニメーション設定
	constexpr int   SECONDS_PER_MINUTE = 60;
	constexpr float PROMPT_BLINK_SPEED = 2.0f; 
	constexpr int   PROMPT_BLINK_CYCLE = 2;

	//カラー定義（R, G, B）
	struct ColorRGB { int r, g, b; };
	constexpr ColorRGB COLOR_BG = { 10,  25,  15 }; 
	constexpr ColorRGB COLOR_BOARD_BG = { 20,  45,  30 };
	constexpr ColorRGB COLOR_BOARD_BORDER = { 100, 255, 120 }; 
	constexpr ColorRGB COLOR_TITLE_TEXT = { 100, 255, 150 }; 
	constexpr ColorRGB COLOR_RESULT_TEXT = { 230, 250, 230 }; 
	constexpr ColorRGB COLOR_PROMPT_TEXT = { 255, 255, 255 }; 

	unsigned int ToDxColor(const ColorRGB& c)
	{
		return GetColor(c.r, c.g, c.b);
	}
}

void SceneClear::Initialize()
{
	//点滅タイマーを初期化する
	m_blinkTimer = 0.0f;

	//SceneManagerに預けられたクリア結果を受け取る
	if (m_sceneManager)
	{
		const GameResult& result = m_sceneManager->GetGameResult();
		m_clearTime = result.clearTime;
		m_maxChain = result.maxChain;

	}
}

void SceneClear::Update(float deltaTime)
{
	//経過時間に応じて案内テキストの点滅タイミングを進める
	m_blinkTimer += deltaTime;

	//SPACEキーかENTERキーを押すとタイトル画面に遷移
	if (Input::IsTrigger(VK_SPACE) || Input::IsTrigger(VK_RETURN))
	{
		if (m_sceneManager)
		{
			m_sceneManager->ChangeScene(SceneType::Title);
		}
	}
}

void SceneClear::Render()
{
	int centerX = static_cast<int>(GameConfig::SCREEN_CENTER_X);
	int centerY = static_cast<int>(GameConfig::SCREEN_CENTER_Y);

	//画面全体の背景を描画する
	DrawBox(0, 0, GameConfig::SCREEN_WIDTH, GameConfig::SCREEN_HEIGHT, ToDxColor(COLOR_BG), TRUE);

	//画面中央を基準にリザルトボードの配置を決める
	int boardLeft = centerX - (BOARD_WIDTH / 2);
	int boardTop = centerY + BOARD_OFFSET_Y;

	//リザルトボードの背景と枠線を描画する
	DrawBox(boardLeft, boardTop, boardLeft + BOARD_WIDTH, boardTop + BOARD_HEIGHT, ToDxColor(COLOR_BOARD_BG), TRUE);
	DrawBox(boardLeft, boardTop, boardLeft + BOARD_WIDTH, boardTop + BOARD_HEIGHT, ToDxColor(COLOR_BOARD_BORDER), FALSE);

	//タイトル・区切り線
	DrawString(centerX + TITLE_OFFSET_X, boardTop + TITLE_OFFSET_Y, TEXT("STAGE CLEAR!"), ToDxColor(COLOR_TITLE_TEXT));
	DrawLine(
		boardLeft + LINE_MARGIN_X, boardTop + LINE_OFFSET_Y,
		boardLeft + BOARD_WIDTH - LINE_MARGIN_X, boardTop + LINE_OFFSET_Y,
		ToDxColor(COLOR_BOARD_BORDER)
	);

	//クリアタイムを分と秒に分けて表示する
	int minutes = static_cast<int>(m_clearTime) / SECONDS_PER_MINUTE;
	float seconds = m_clearTime - static_cast<float>(minutes * SECONDS_PER_MINUTE);

	unsigned int resultColor = ToDxColor(COLOR_RESULT_TEXT);
	DrawFormatString(boardLeft + RESULT_PADDING_X, boardTop + TIME_TEXT_OFFSET_Y, resultColor, TEXT("CLEAR TIME : %02d:%05.2f"), minutes, seconds);
	DrawFormatString(boardLeft + RESULT_PADDING_X, boardTop + CHAIN_TEXT_OFFSET_Y, resultColor, TEXT("MAX CHAIN : %d CHAINS"), m_maxChain);

	//点滅タイマーに応じてタイトル画面への遷移案内を表示する
	if (static_cast<int>(m_blinkTimer * PROMPT_BLINK_SPEED) % PROMPT_BLINK_CYCLE == 0)
	{
		DrawString(centerX + PROMPT_OFFSET_X, boardTop + BOARD_HEIGHT + PROMPT_OFFSET_Y, TEXT("PRESS SPACE TO TITLE"), ToDxColor(COLOR_PROMPT_TEXT));
	}
}