#include "PlayerUI.h"
#include "DxLib.h"
#include "Color.h"
#include <algorithm>

namespace
{
	//HPバーの位置・サイズ設定
	constexpr int HP_BAR_X = 20;
	constexpr int HP_BAR_Y = 20;
	constexpr int HP_BAR_WIDTH = 200;
	constexpr int HP_BAR_HEIGHT = 20;
	constexpr int HP_BAR_BORDER_THICK = 2;

	//UIテキストの配置オフセット
	constexpr int HP_TEXT_OFFSET_X = 10;
	constexpr int HP_TEXT_OFFSET_Y = 2;
	constexpr int CHAIN_TEXT_OFFSET_Y = 30;
	constexpr int DODGE_TEXT_OFFSET_Y = 50;

	//カラー定義（R, G, B）
	constexpr ColorRGB COLOR_BORDER = { 0,   0,   0 }; // 外枠の黒
	constexpr ColorRGB COLOR_BAR_BG = { 60,  60,  60 }; // バー背景の暗灰色
	constexpr ColorRGB COLOR_HP_FILL = { 50, 220,  50 }; // HPゲージの緑
	constexpr ColorRGB COLOR_HP_TEXT = { 255, 255, 255 }; // HP数値の白
	constexpr ColorRGB COLOR_CHAIN_TEXT = { 255, 215,   0 }; // チェイン表示の金色
	constexpr ColorRGB COLOR_DODGE_TEXT = { 255, 255,   0 }; // ジャスト回避表示の黄色
}

void PlayerUI::Render(int hp, int maxHp, int chainCount, float chainTimer, bool isJustDodgeBoost)
{
	//HPバーの割合を計算し、ゲージ幅がバーの範囲を超えないようにする
	float hpRate = (maxHp > 0) ? (static_cast<float>(hp) / static_cast<float>(maxHp)) : 0.0f;
	hpRate = (std::max)(0.0f, (std::min)(1.0f, hpRate));
	int currentBarWidth = static_cast<int>(HP_BAR_WIDTH * hpRate);

	//HPバーの外枠と背景を描画する
	DrawBox(
		HP_BAR_X - HP_BAR_BORDER_THICK, HP_BAR_Y - HP_BAR_BORDER_THICK,
		HP_BAR_X + HP_BAR_WIDTH + HP_BAR_BORDER_THICK, HP_BAR_Y + HP_BAR_HEIGHT + HP_BAR_BORDER_THICK,
		ToDxColor(COLOR_BORDER), TRUE
	);
	DrawBox(HP_BAR_X, HP_BAR_Y, HP_BAR_X + HP_BAR_WIDTH, HP_BAR_Y + HP_BAR_HEIGHT, ToDxColor(COLOR_BAR_BG), TRUE);

	//現在のHP割合に応じたゲージを描画する
	if (currentBarWidth > 0)
	{
		DrawBox(HP_BAR_X, HP_BAR_Y, HP_BAR_X + currentBarWidth, HP_BAR_Y + HP_BAR_HEIGHT, ToDxColor(COLOR_HP_FILL), TRUE);
	}

	//現在のHPと最大HPを表示する
	DrawFormatString(HP_BAR_X + HP_TEXT_OFFSET_X, HP_BAR_Y + HP_TEXT_OFFSET_Y, ToDxColor(COLOR_HP_TEXT), TEXT("HP: %d / %d"), hp, maxHp);

	//チェインが発生しているときだけ、チェイン数と持続時間を表示する
	if (chainCount > 0)
	{
		DrawFormatString(HP_BAR_X, HP_BAR_Y + CHAIN_TEXT_OFFSET_Y, ToDxColor(COLOR_CHAIN_TEXT), TEXT("CHAIN: %d (Timer: %.1fs)"), chainCount, chainTimer);
	}

	//ジャスト回避ブースト状態表示
	if (isJustDodgeBoost)
	{
		DrawString(HP_BAR_X, HP_BAR_Y + DODGE_TEXT_OFFSET_Y, TEXT("JUST DODGE BOOST!"), ToDxColor(COLOR_DODGE_TEXT));
	}
}