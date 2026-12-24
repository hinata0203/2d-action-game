#include "WaveManager.h"
#include "Enemy.h"
#include "Camera.h"
#include "Stage.h"
#include "BossEnemy.h"
#include "SoundManager.h"
#include "DxLib.h"
#include "GameConfig.h"
#include "Color.h"
#include <algorithm>

namespace
{
	//ボス初期配置設定
	constexpr float BOSS_SPAWN_TILE_X = 68.0f;
	constexpr float BOSS_SPAWN_GROUND_OFFSET = 40.0f;
	constexpr float BOSS_FALLBACK_SPAWN_Y = 200.0f;

	//ボス登場・演出タイマー設定
	constexpr float BOSS_INTRO_DURATION = 1.3f;
	constexpr float BOSS_HP_FILL_DURATION = 1.0f;

	//進行ガイドのレイアウト・点滅設定
	constexpr int   GUIDE_BLINK_INTERVAL_MS = 400;
	constexpr int   GUIDE_BLINK_CYCLE = 2;
	constexpr int   GUIDE_RIGHT_MARGIN = 140;
	constexpr int   GUIDE_POS_Y = 80;

	//ボスHPバーのレイアウト設定
	constexpr int   BOSS_BAR_WIDTH = 400;
	constexpr int   BOSS_BAR_HEIGHT = 16;
	constexpr int   BOSS_BAR_Y = 30;
	constexpr int   BOSS_BAR_BORDER_THICK = 2;
	constexpr int   BOSS_LABEL_OFFSET_X = -40;
	constexpr int   BOSS_LABEL_OFFSET_Y = -20;

	//カラー定義（R, G, B）
	struct ColorRGB { int r, g, b; };
	constexpr ColorRGB COLOR_GUIDE_TEXT = { 255, 225,   0 }; 
	constexpr ColorRGB COLOR_BOSS_LABEL = { 255,  80,  80 }; 
	constexpr ColorRGB COLOR_BAR_OUTER_BORDER = { 0,   0,   0 }; 
	constexpr ColorRGB COLOR_BAR_BG = { 60,  20,  20 }; 
	constexpr ColorRGB COLOR_BAR_FILL = { 230,  40,  40 }; 
	constexpr ColorRGB COLOR_BAR_INNER_BORDER = { 255, 255, 255 }; 

	unsigned int ToDxColor(const ColorRGB& c)
	{
		return GetColor(c.r, c.g, c.b);
	}
}

WaveManager::~WaveManager() = default;

//ボスの生成と、ステージ、カメラなどの参照を設定する
void WaveManager::Initialize(Stage* stage, Camera* camera)
{
	//最初は雑魚敵のフェーズから始まる
	m_phase = GamePhase::WaveEnemies;

	auto boss = std::make_unique<BossEnemy>();
	boss->Initialize();
	if (stage)  boss->SetStage(stage);
	if (camera) boss->SetCamera(camera);

	//タイル座標をワールド座標に変換し、ボスの初期位置を決定する
	float spawnX = BOSS_SPAWN_TILE_X * Stage::TileSize;
	float spawnY = stage ? (stage->GetGroundTopY() - BOSS_SPAWN_GROUND_OFFSET) : BOSS_FALLBACK_SPAWN_Y;
	boss->SetPosition(Vector2D(spawnX, spawnY));

	//unique_ptrの所有権をwaveManagerに渡す
	m_boss = std::move(boss);
}

//敵の討伐状況とプレイヤーの位置に応じて、ゲーム進行フェーズを進行する
void WaveManager::Update(float deltaTime, const Vector2D& playerPos, const std::vector<std::unique_ptr<Enemy>>& enemies)
{

	//ボスが生存している間は、プレイヤーの位置を渡して行動を更新する
	if (m_boss && !m_boss->IsDead())
	{
		m_boss->Update(deltaTime, playerPos);
	}

	switch (m_phase)
	{
	case GamePhase::WaveEnemies:
	{
		//生存しているザコ敵が残っているか確認する
		bool allDead = true;
		for (const auto& enemy : enemies)
		{
			if (enemy && !enemy->IsDead())
			{
				allDead = false;
				break;
			}
		}

		//敵が1体以上存在し、全員倒されたらボスへの進行フェーズに移る
		if (allDead && !enemies.empty())
		{
			m_phase = GamePhase::GoToBoss;
			SoundManager::PlaySE(SoundID::Decide);
		}
	}
	break;

	case GamePhase::GoToBoss:
		//プレイヤーがボス出現地点まで進むと、ボスの登場演出を行う
		if (playerPos.x >= m_bossTriggerX)
		{
			m_phase = GamePhase::BossIntro;
			m_introTimer = 0.0f;


			//ボス登場に合わせて通常BGMを停止する
			SoundManager::StopBGM();

			if (auto* boss = dynamic_cast<BossEnemy*>(m_boss.get()))
			{
				boss->StartRoar();
			}
		}
		break;

	case GamePhase::BossIntro:

		//登場演出の経過時間を計測する
		m_introTimer += deltaTime;
		if (m_introTimer >= BOSS_INTRO_DURATION)
		{
			m_phase = GamePhase::BossBattle;

			//SoundManager側で設定済みのBGM音量を維持するため引数を省略して再生
			SoundManager::PlayBGM(SoundID::BossBGM);
		}
		break;

	case GamePhase::BossBattle:
		//ボス戦中の進行管理は、ボスの更新処理に任せる
		break;
	}
}

//ゲーム進行状況に応じて、画面上のガイドやボスHPバーを描画する
void WaveManager::RenderUI() const
{
	int centerX = static_cast<int>(GameConfig::SCREEN_CENTER_X);

	if (m_phase == GamePhase::GoToBoss)
	{
		//ボス出現地点へ誘導するメッセージを一定間隔で点滅させる
		if (static_cast<int>(GetNowCount() / GUIDE_BLINK_INTERVAL_MS) % GUIDE_BLINK_CYCLE == 0)
		{
			DrawString(GameConfig::SCREEN_WIDTH - GUIDE_RIGHT_MARGIN, GUIDE_POS_Y, TEXT("GO RIGHT >>"), ToDxColor(COLOR_GUIDE_TEXT));
		}
	}
	else if ((m_phase == GamePhase::BossIntro || m_phase == GamePhase::BossBattle) && m_boss && !m_boss->IsDead())
	{
		int barLeft = centerX - (BOSS_BAR_WIDTH / 2);

		//ボス名をHPバーの上に表示する
		DrawString(centerX + BOSS_LABEL_OFFSET_X, BOSS_BAR_Y + BOSS_LABEL_OFFSET_Y, TEXT("- BOSS -"), ToDxColor(COLOR_BOSS_LABEL));

		//現在のHPの割合から、HPバーの表示幅を計算する
		int maxHp = m_boss->GetMaxHp();
		float hpRate = (maxHp > 0) ? (static_cast<float>(m_boss->GetHp()) / static_cast<float>(maxHp)) : 0.0f;

		if (m_phase == GamePhase::BossIntro)
		{
			//登場演出中は、タイマーに合わせてHPバーを徐々に表示する
			float fillRate = (std::min)(m_introTimer / BOSS_HP_FILL_DURATION, 1.0f);
			hpRate *= fillRate;
		}

		int currentBarWidth = static_cast<int>(BOSS_BAR_WIDTH * hpRate);

		//HPバーの外枠・背景を描画する
		DrawBox(
			barLeft - BOSS_BAR_BORDER_THICK, BOSS_BAR_Y - BOSS_BAR_BORDER_THICK,
			barLeft + BOSS_BAR_WIDTH + BOSS_BAR_BORDER_THICK, BOSS_BAR_Y + BOSS_BAR_HEIGHT + BOSS_BAR_BORDER_THICK,
			ToDxColor(COLOR_BAR_OUTER_BORDER), TRUE
		);
		DrawBox(barLeft, BOSS_BAR_Y, barLeft + BOSS_BAR_WIDTH, BOSS_BAR_Y + BOSS_BAR_HEIGHT, ToDxColor(COLOR_BAR_BG), TRUE);

		//HPが残っている場合のみ、現在HPに応じたゲージを描画する
		if (currentBarWidth > 0)
		{
			DrawBox(barLeft, BOSS_BAR_Y, barLeft + currentBarWidth, BOSS_BAR_Y + BOSS_BAR_HEIGHT, ToDxColor(COLOR_BAR_FILL), TRUE);
		}

		//HPバー全体を囲む内枠を描画する
		DrawBox(barLeft, BOSS_BAR_Y, barLeft + BOSS_BAR_WIDTH, BOSS_BAR_Y + BOSS_BAR_HEIGHT, ToDxColor(COLOR_BAR_INNER_BORDER), FALSE);
	}
}

//ボス戦フェーズ中にボスが倒された場合、ステージクリアと判定する
bool WaveManager::IsStageClear() const
{
	return (m_phase == GamePhase::BossBattle && m_boss && m_boss->IsDead());
}