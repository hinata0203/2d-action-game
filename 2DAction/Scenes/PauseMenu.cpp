#include "PauseMenu.h"
#include "DxLib.h"
#include "Input.h"
#include "SoundManager.h"
#include "GameConfig.h"
#include "Color.h"
#include <algorithm>

namespace
{
	//メニュー項目のインデックス定義
	constexpr int MENU_INDEX_RESUME = 0;
	constexpr int MENU_INDEX_BGM = 1;
	constexpr int MENU_INDEX_SE = 2;
	constexpr int MENU_INDEX_CONTROLS = 3;
	constexpr int MENU_INDEX_RETRY = 4;
	constexpr int MENU_INDEX_TITLE = 5;

	//音量設定パラメータ
	constexpr int VOLUME_MIN = 0;
	constexpr int VOLUME_MAX = 250;
	constexpr int VOLUME_STEP = 25;
	constexpr int VOLUME_MAX_LEVEL = 10;

	//背景暗転パラメータ
	constexpr int OVERLAY_ALPHA = 180;

	//操作説明ウィンドウのレイアウト
	constexpr int CONTROLS_BOX_WIDTH = 540;
	constexpr int CONTROLS_BOX_HEIGHT = 340;
	constexpr int CONTROLS_TITLE_OFFSET_X = -50;
	constexpr int CONTROLS_TITLE_OFFSET_Y = 25;
	constexpr int CONTROLS_LINE_MARGIN_X = 30;
	constexpr int CONTROLS_LINE_OFFSET_Y = 55;
	constexpr int CONTROLS_TEXT_PADDING_X = 60;
	constexpr int CONTROLS_TEXT_START_Y = 80;
	constexpr int CONTROLS_LINE_HEIGHT = 38;
	constexpr int CONTROLS_DESC_OFFSET_X = 240;
	constexpr int CONTROLS_FOOTER_OFFSET_X = -85;
	constexpr int CONTROLS_FOOTER_OFFSET_Y = -40;

	//メインポーズメニューのレイアウト
	constexpr int MENU_TITLE_OFFSET_X = -65;
	constexpr int MENU_TITLE_OFFSET_Y = -140;
	constexpr int MENU_START_OFFSET_Y = -80;
	constexpr int MENU_ITEM_SPACING_Y = 40;
	constexpr int MENU_LABEL_OFFSET_X = -150;
	constexpr int MENU_CURSOR_OFFSET_X = -20;
	constexpr int MENU_FOOTER_OFFSET_X = -155;
	constexpr int MENU_FOOTER_OFFSET_Y = 185;

	//音量バーのレイアウト
	constexpr int VOL_BAR_OFFSET_X = 20;
	constexpr int VOL_BAR_OFFSET_Y = 2;
	constexpr int VOL_BAR_WIDTH = 140;
	constexpr int VOL_BAR_HEIGHT = 14;
	constexpr int VOL_VALUE_OFFSET_X = 15;

	//カラー定義（R, G, B）
	constexpr ColorRGB COLOR_BLACK = { 0,   0,   0 };
	constexpr ColorRGB COLOR_WHITE = { 255, 255, 255 };
	constexpr ColorRGB COLOR_YELLOW = { 255, 225,   0 };
	constexpr ColorRGB COLOR_GRAY_TEXT = { 180, 180, 180 };
	constexpr ColorRGB COLOR_LIGHT_GRAY = { 240, 240, 240 };
	constexpr ColorRGB COLOR_DARK_GRAY = { 50,  50,  50 };
	constexpr ColorRGB COLOR_BORDER_GRAY = { 200, 200, 200 };
	constexpr ColorRGB COLOR_PANEL_BG = { 20,  30,  45 };
	constexpr ColorRGB COLOR_PANEL_BORDER = { 100, 200, 255 };
	constexpr ColorRGB COLOR_KEY_TEXT = { 100, 230, 255 };
	constexpr ColorRGB COLOR_BAR_ACTIVE = { 100, 220, 255 };
	constexpr ColorRGB COLOR_BAR_INACTIVE = { 120, 160, 180 };
	constexpr ColorRGB COLOR_FOOTER_TEXT = { 140, 160, 180 };

}

//メニューの初期化
void PauseMenu::Initialize()
{
	Reset();
}

//メニューの選択位置と実行結果を初期状態に戻す
void PauseMenu::Reset()
{
	m_cursor = MENU_INDEX_RESUME;
	m_result = PauseResult::None;
	m_showControls = false;
}

//ポーズメニューの入力処理と状態更新
void PauseMenu::Update()
{
	m_result = PauseResult::None;


	//操作説明画面を表示中は決定キーでメニューに戻る
	if (m_showControls)
	{
		if (Input::IsTrigger(VK_RETURN) || Input::IsTrigger(VK_SPACE))
		{
			m_showControls = false;
			SoundManager::PlaySE(SoundID::Select);
		}
		return;
	}

	//上下キーで選択項目を変更する
	if (Input::IsTrigger(VK_UP) || Input::IsTrigger('W'))
	{
		m_cursor = (m_cursor - 1 + MENU_ITEM_COUNT) % MENU_ITEM_COUNT;
		SoundManager::PlaySE(SoundID::Select);
	}

	if (Input::IsTrigger(VK_DOWN) || Input::IsTrigger('S'))
	{
		m_cursor = (m_cursor + 1) % MENU_ITEM_COUNT;
		SoundManager::PlaySE(SoundID::Select);
	}

	//左右キーによる音量の変更量を取得する
	int delta = 0;
	if (Input::IsTrigger(VK_LEFT) || Input::IsTrigger('A'))  delta = -VOLUME_STEP;
	if (Input::IsTrigger(VK_RIGHT) || Input::IsTrigger('D')) delta = VOLUME_STEP;

	//設定中の項目に応じてBGMやSEの音量を変更する
	if (delta != 0)
	{
		if (m_cursor == MENU_INDEX_BGM)
		{
			int vol = Clamp(SoundManager::GetBGMVolume() + delta, VOLUME_MIN, VOLUME_MAX);
			SoundManager::SetBGMVolume(vol);
			SoundManager::PlaySE(SoundID::Select);
		} 
		else if (m_cursor == MENU_INDEX_SE)
		{
			int vol = Clamp(SoundManager::GetSEVolume() + delta, VOLUME_MIN, VOLUME_MAX);
			SoundManager::SetSEVolume(vol);
			SoundManager::PlaySE(SoundID::Select);
		}
	}

	//決定キーで選択中のメニュー項目を実行する
	if (Input::IsTrigger(VK_RETURN) || Input::IsTrigger(VK_SPACE))
	{
		switch (m_cursor)
		{
		case MENU_INDEX_RESUME:
			SoundManager::PlaySE(SoundID::Decide);
			m_result = PauseResult::Resume;
			break;
		case MENU_INDEX_CONTROLS:
			SoundManager::PlaySE(SoundID::Decide);
			m_showControls = true;
			break;
		case MENU_INDEX_RETRY:
			SoundManager::PlaySE(SoundID::Decide);
			m_result = PauseResult::Retry;
			break;
		case MENU_INDEX_TITLE:
			SoundManager::PlaySE(SoundID::Decide);
			m_result = PauseResult::Title;
			break;
		}
	}
}

//ポーズメニューと操作説明画面を描画する
void PauseMenu::Render() const
{
	//背景を半透明の黒で覆って、ゲーム画面を暗転させる
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, OVERLAY_ALPHA);
	DrawBox(0, 0, GameConfig::SCREEN_WIDTH, GameConfig::SCREEN_HEIGHT, ToDxColor(COLOR_BLACK), TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	int centerX = static_cast<int>(GameConfig::SCREEN_CENTER_X);
	int centerY = static_cast<int>(GameConfig::SCREEN_CENTER_Y);

	
	//操作説明の画面を表示している場合には、説明画面を表示して終了
	if (m_showControls)
	{
		int left = centerX - CONTROLS_BOX_WIDTH / 2;
		int top = centerY - CONTROLS_BOX_HEIGHT / 2;

		DrawBox(left, top, left + CONTROLS_BOX_WIDTH, top + CONTROLS_BOX_HEIGHT, ToDxColor(COLOR_PANEL_BG), TRUE);
		DrawBox(left, top, left + CONTROLS_BOX_WIDTH, top + CONTROLS_BOX_HEIGHT, ToDxColor(COLOR_PANEL_BORDER), FALSE);

		DrawString(centerX + CONTROLS_TITLE_OFFSET_X, top + CONTROLS_TITLE_OFFSET_Y, TEXT("- 操作説明 -"), ToDxColor(COLOR_YELLOW));
		DrawLine(
			left + CONTROLS_LINE_MARGIN_X, top + CONTROLS_LINE_OFFSET_Y,
			left + CONTROLS_BOX_WIDTH - CONTROLS_LINE_MARGIN_X, top + CONTROLS_LINE_OFFSET_Y,
			ToDxColor(COLOR_PANEL_BORDER)
		);

		//操作キーと対応するアクションの一覧
		struct ControlEntry
		{
			const TCHAR* keyText;
			const TCHAR* descText;
		};

		constexpr ControlEntry controlList[] = {
			{ TEXT("[A] / [D] or [←] / [→]"), TEXT(": 移動") },
			{ TEXT("[SPACE]"),                 TEXT(": ジャンプ") },
			{ TEXT("[Z] or [J] (連打で3段)"), TEXT(": 斬撃コンボ") },
			{ TEXT("[SHIFT] (攻撃引きつけ)"), TEXT(": ジャスト回避") },
			{ TEXT("[TAB] or [P]"),            TEXT(": ポーズ / 設定") }
		};

		int textX = left + CONTROLS_TEXT_PADDING_X;
		int startY = top + CONTROLS_TEXT_START_Y;
		unsigned int keyCol = ToDxColor(COLOR_KEY_TEXT);
		unsigned int descCol = ToDxColor(COLOR_LIGHT_GRAY);

		//操作説明の各行を描画する
		int row = 0;
		for (const auto& entry : controlList)
		{
			int y = startY + (CONTROLS_LINE_HEIGHT * row);
			DrawString(textX, y, entry.keyText, keyCol);
			DrawString(textX + CONTROLS_DESC_OFFSET_X, y, entry.descText, descCol);
			row++;
		}

		DrawString(
			centerX + CONTROLS_FOOTER_OFFSET_X,
			top + CONTROLS_BOX_HEIGHT + CONTROLS_FOOTER_OFFSET_Y,
			TEXT("ENTERキーでメニューへ"),
			ToDxColor(COLOR_GRAY_TEXT)
		);
		return;
	}

	//メインのポーズ＆設定メニュー描画
	DrawString(centerX + MENU_TITLE_OFFSET_X, centerY + MENU_TITLE_OFFSET_Y, TEXT("PAUSED / SETTINGS"), ToDxColor(COLOR_WHITE));

	const TCHAR* menuItems[MENU_ITEM_COUNT] = {
		TEXT("ゲームを再開する"),
		TEXT("BGM音量"),
		TEXT("SE音量"),
		TEXT("操作説明"),
		TEXT("最初から"),
		TEXT("タイトルに戻る")
	};

	for (int i = 0; i < MENU_ITEM_COUNT; i++)
	{
		int itemY = centerY + MENU_START_OFFSET_Y + (i * MENU_ITEM_SPACING_Y);
		bool isSelected = (i == m_cursor);
		unsigned int textColor = isSelected ? ToDxColor(COLOR_YELLOW) : ToDxColor(COLOR_GRAY_TEXT);

		int labelX = centerX + MENU_LABEL_OFFSET_X;
		if (isSelected)
		{
			DrawFormatString(labelX + MENU_CURSOR_OFFSET_X, itemY, textColor, TEXT("> %s"), menuItems[i]);
		}
		else
		{
			DrawFormatString(labelX, itemY, textColor, TEXT("%s"), menuItems[i]);
		}

		//音量項目の場合は、現在の音量をバーで表示する
		if (i == MENU_INDEX_BGM || i == MENU_INDEX_SE)
		{
			int rawVol = (i == MENU_INDEX_BGM) ? SoundManager::GetBGMVolume() : SoundManager::GetSEVolume();
			int level = (std::min)(rawVol / VOLUME_STEP, VOLUME_MAX_LEVEL);

			int barLeft = centerX + VOL_BAR_OFFSET_X;
			int barTop = itemY + VOL_BAR_OFFSET_Y;

			DrawBox(barLeft, barTop, barLeft + VOL_BAR_WIDTH, barTop + VOL_BAR_HEIGHT, ToDxColor(COLOR_DARK_GRAY), TRUE);
			if (level > 0)
			{
				int fillW = (VOL_BAR_WIDTH * level) / VOLUME_MAX_LEVEL;
				unsigned int barCol = isSelected ? ToDxColor(COLOR_BAR_ACTIVE) : ToDxColor(COLOR_BAR_INACTIVE);
				DrawBox(barLeft, barTop, barLeft + fillW, barTop + VOL_BAR_HEIGHT, barCol, TRUE);
			}
			DrawBox(barLeft, barTop, barLeft + VOL_BAR_WIDTH, barTop + VOL_BAR_HEIGHT, ToDxColor(COLOR_BORDER_GRAY), FALSE);

			//現在の音量レベルと調整可能であることを表示する
			DrawFormatString(barLeft + VOL_BAR_WIDTH + VOL_VALUE_OFFSET_X, itemY, textColor, TEXT("< %d >"), level);
		}
	}

	DrawString(
		centerX + MENU_FOOTER_OFFSET_X,
		centerY + MENU_FOOTER_OFFSET_Y,
		TEXT("[↑/↓] 選択   [←/→] 音量調整   [ENTER] 決定"),
		ToDxColor(COLOR_FOOTER_TEXT)
	);
}