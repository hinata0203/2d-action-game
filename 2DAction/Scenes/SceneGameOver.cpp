#include "SceneGameOver.h"
#include "DxLib.h"
#include "Input.h"
#include "SceneManager.h"
#include "Color.h"
#include "GameConfig.h"

namespace
{
	//テキスト配置オフセット（画面中央基準）
	constexpr int TITLE_OFFSET_X = -50;
	constexpr int TITLE_OFFSET_Y = -30;
	constexpr int PROMPT_OFFSET_X = -110;
	constexpr int PROMPT_OFFSET_Y = 20;

	//カラー定義（R, G, B）
	constexpr ColorRGB COLOR_BG = { 0,   0,   0 }; 
	constexpr ColorRGB COLOR_TITLE_TEXT = { 255,  50,  50 }; 
	constexpr ColorRGB COLOR_PROMPT_TEXT = { 255, 255, 255 }; 

}

void SceneGameOver::Update(float deltaTime)
{
	//SPACEキーまたはENTERキーでゲーム画面へ戻り、リトライする
	if (Input::IsTrigger(VK_SPACE) || Input::IsTrigger(VK_RETURN))
	{
		if (m_sceneManager)
		{
			m_sceneManager->ChangeScene(SceneType::Game);
		}
	}
}

void SceneGameOver::Render()
{
	int centerX = static_cast<int>(GameConfig::SCREEN_CENTER_X);
	int centerY = static_cast<int>(GameConfig::SCREEN_CENTER_Y);

	//黒背景
	DrawBox(0, 0, GameConfig::SCREEN_WIDTH, GameConfig::SCREEN_HEIGHT, ToDxColor(COLOR_BG), TRUE);

	//ゲームオーバーの文字を画面中央付近に表示する
	DrawString(
		centerX + TITLE_OFFSET_X,
		centerY + TITLE_OFFSET_Y,
		TEXT("GAME OVER"),
		ToDxColor(COLOR_TITLE_TEXT)
	);

	//リトライ操作の案内を表示する
	DrawString(
		centerX + PROMPT_OFFSET_X,
		centerY + PROMPT_OFFSET_Y,
		TEXT("SPACEかENTERキーでリトライ"),
		ToDxColor(COLOR_PROMPT_TEXT)
	);
}