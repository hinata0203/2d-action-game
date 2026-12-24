// 2DAction.cpp : アプリケーションのエントリ ポイントを定義します。
//

#include "framework.h"
#include "2DAction.h"
#include "DxLib.h"
#include "Game.h"
#include "Input.h"
#include "GameConfig.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    // 1. ウィンドウモードと画面解像度の設定（1280x720, 32bit）
    ChangeWindowMode(TRUE);
    SetGraphMode(GameConfig::SCREEN_WIDTH, GameConfig::SCREEN_HEIGHT, 32);
    SetOutApplicationLogValidFlag(FALSE);

    // 2. DxLibの初期化
    SetMainWindowText(TEXT("2D Action Game"));
    if (DxLib_Init() == -1) return -1;

    // 3. 描画先を裏画面（バックバッファ）に設定（画面のチラつき防止）
    SetDrawScreen(DX_SCREEN_BACK);

    // 4. ゲーム本体の初期化
    Game game;
    game.Initialize();

    LONGLONG lastTime = GetNowHiPerformanceCount();

    // 5. メインループ（ウィンドウが閉じられるか、ESCキーで終了）
    while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_ESCAPE) == 0)
    {
        // デルタタイム（前フレームからの経過時間：秒）の計算
        LONGLONG currentTime = GetNowHiPerformanceCount();
        float deltaTime = static_cast<float>(currentTime - lastTime) / 1000000.0f;
        lastTime = currentTime;

        // アプリ中断やラグによる急激な移動を防止（1フレーム最大 1/30秒 に制限）
        if (deltaTime > 0.033f) deltaTime = 0.033f;

        // 入力状態の更新（全キー判定の最新化）
        Input::Update();

        // ゲーム更新処理（シーン遷移・プレイヤー移動・当たり判定）
        game.Update(deltaTime);

        // 画面消去と描画
        ClearDrawScreen();
        game.Render();

      

        ScreenFlip(); // 裏画面を表画面に即座に反映
    }

    // 6. DxLibの終了処理
    DxLib_End();

    return 0;
}