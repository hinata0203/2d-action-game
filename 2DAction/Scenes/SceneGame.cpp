#include "DxLib.h"
#include "SceneGame.h"
#include "SceneClear.h"
#include "BossEnemy.h"
#include "GameConfig.h"
#include "SceneManager.h"
#include "SoundManager.h"
#include "WaveManager.h"
#include "Color.h"
#include "Input.h"

namespace
{
	//キャラクタースプライト分割サイズ
	constexpr int CHARA_SPRITE_WIDTH = 128;
	constexpr int CHARA_SPRITE_HEIGHT = 128;

	//プレイヤーアニメーションフレーム数
	constexpr int PLAYER_IDLE_FRAMES = 6;
	constexpr int PLAYER_MOVE_FRAMES = 8;
	constexpr int PLAYER_JUMP_FRAMES = 12;
	constexpr int PLAYER_ATTACK_1_FRAMES = 6;
	constexpr int PLAYER_ATTACK_2_FRAMES = 4;
	constexpr int PLAYER_ATTACK_3_FRAMES = 3;
	constexpr int PLAYER_DAMAGE_FRAMES = 2;
	constexpr int PLAYER_DEAD_FRAMES = 3;
	constexpr int PLAYER_GUARD_FRAMES = 2;


	constexpr int COMBO_STEP_1 = 1;
	constexpr int COMBO_STEP_2 = 2;
	constexpr int COMBO_STEP_3 = 3;

	//タイルセット分割設定
	constexpr int TILE_TOTAL_COUNT = 36;
	constexpr int TILE_DIV_X = 6;
	constexpr int TILE_DIV_Y = 6;
	constexpr int TILE_SIZE_PX = 32;

	//ザコ敵アニメーションフレーム数
	constexpr int ENEMY_IDLE_FRAMES = 8;
	constexpr int ENEMY_PATROL_FRAMES = 11;
	constexpr int ENEMY_CHASE_FRAMES = 9;
	constexpr int ENEMY_ATTACK_FRAMES = 6;
	constexpr int ENEMY_DAMAGE_FRAMES = 2;
	constexpr int ENEMY_DEAD_FRAMES = 2;

	//ザコ敵スポーン位置オフセット・初期配置座標
	constexpr float ENEMY_SPAWN_OFFSET_Y = 16.0f;
	constexpr float ENEMY_SPAWN_GROUND_Y = 7.0f;
	constexpr float ENEMY_SPAWN_TILES_X[] = { 10.0f, 17.0f, 25.0f, 40.0f };

	//ボスアニメーションフレーム数
	constexpr int BOSS_IDLE_FRAMES = 7;
	constexpr int BOSS_PATROL_FRAMES = 13;
	constexpr int BOSS_CHASE_FRAMES = 7;
	constexpr int BOSS_ATTACK_FRAMES = 16;
	constexpr int BOSS_DAMAGE_FRAMES = 3;
	constexpr int BOSS_DEAD_FRAMES = 3;
	constexpr int BOSS_ROAR_FRAMES = 5;

	//ゲーム進行・遷移パラメータ
	constexpr float ARENA_LEFT_WALL_MARGIN = 24.0f;
	constexpr float GAMEOVER_TRANSITION_TIME = 1.0f;  
	constexpr float CLEAR_TRANSITION_TIME = 1.5f; 

	//デバッグ表示用の色(R, G, B)
	constexpr ColorRGB COLOR_DEBUG_BODY = { 0, 255, 0 };
	constexpr ColorRGB COLOR_DEBUG_ATTACK = { 255, 0, 0 };
	constexpr ColorRGB COLOR_DEBUG_TEXT = { 255, 255, 255 };


	//ワールド座標の矩形を、カメラ位置を考慮して画面上に枠線で描画する
	void DrawDebugRect(const Rect& rect, float CameraX, float CameraY, unsigned int color)
	{
		int left = static_cast<int>(rect.left - CameraX);
		int top = static_cast<int>(rect.top - CameraY);
		int right = static_cast<int>(rect.right - CameraX);
		int bottom = static_cast<int>(rect.bottom - CameraY);
		DrawBox(left, top, right, bottom, color, 0);
	}
}

void SceneGame::Initialize()
{
	//プレイヤーを初期化し、各ステートとコンボ攻撃の画像を登録する
	m_player = std::make_unique<Player>();
	m_player->Initialize();

	//スプライトシートを指定した枚数に分割して画像ハンドルを取得する
	auto LoadAnim = [this](const TCHAR* path, int count) -> std::vector<int> {
		std::vector<int> handles(count);
		if (LoadDivGraph(path, count, count, 1, CHARA_SPRITE_WIDTH, CHARA_SPRITE_HEIGHT, handles.data()) == 0)
		{
			m_graphHandles.insert(m_graphHandles.end(), handles.begin(), handles.end());
			return handles;
		}
		return {};
		};

	

	m_player->SetStateGraphHandles(PlayerState::Idle, LoadAnim(TEXT("Images/Samurai/Idle.png"), PLAYER_IDLE_FRAMES));
	m_player->SetStateGraphHandles(PlayerState::Move, LoadAnim(TEXT("Images/Samurai/Move.png"), PLAYER_MOVE_FRAMES));
	m_player->SetStateGraphHandles(PlayerState::Jump, LoadAnim(TEXT("Images/Samurai/Jump.png"), PLAYER_JUMP_FRAMES));
	m_player->SetComboGraphHandle(COMBO_STEP_1, LoadAnim(TEXT("Images/Samurai/Attack_1.png"), PLAYER_ATTACK_1_FRAMES));
	m_player->SetComboGraphHandle(COMBO_STEP_2, LoadAnim(TEXT("Images/Samurai/Attack_2.png"), PLAYER_ATTACK_2_FRAMES));
	m_player->SetComboGraphHandle(COMBO_STEP_3, LoadAnim(TEXT("Images/Samurai/Attack_3.png"), PLAYER_ATTACK_3_FRAMES));
	m_player->SetStateGraphHandles(PlayerState::Damage, LoadAnim(TEXT("Images/Samurai/Damage.png"), PLAYER_DAMAGE_FRAMES));
	m_player->SetStateGraphHandles(PlayerState::Dead, LoadAnim(TEXT("Images/Samurai/Dead.png"), PLAYER_DEAD_FRAMES));
	m_player->SetStateGraphHandles(PlayerState::Dodge, LoadAnim(TEXT("Images/Samurai/Shield.png"), PLAYER_GUARD_FRAMES));

	//ステージを初期化し、タイルセットを読み込む
	m_stage = std::make_unique<Stage>();
	m_stage->Initialize();

	std::vector<int> tileHandles(TILE_TOTAL_COUNT);
	if (LoadDivGraph(TEXT("1 Tiles/Tileset.png"), TILE_TOTAL_COUNT, TILE_DIV_X, TILE_DIV_Y, TILE_SIZE_PX, TILE_SIZE_PX, tileHandles.data()) == 0)
	{
		m_stage->SetTileGraphs(tileHandles);
		m_graphHandles.insert(m_graphHandles.end(), tileHandles.begin(), tileHandles.end());
	}

	//背景オブジェクトを初期化して読み込む
	m_background = std::make_unique<Background>();
	m_background->Initialize();

	//タイル座標をワールド座標に変換して敵を配置する
	m_enemies.clear();

	//ザコ敵の画像は全員で共有するため、ここで1回だけ読み込む
	const std::vector<int> enemyIdle = LoadAnim(TEXT("Images/Black_Werewolf/Idle.png"), ENEMY_IDLE_FRAMES);
	const std::vector<int> enemyPatrol = LoadAnim(TEXT("Images/Black_Werewolf/walk.png"), ENEMY_PATROL_FRAMES);
	const std::vector<int> enemyChase = LoadAnim(TEXT("Images/Black_Werewolf/Run.png"), ENEMY_CHASE_FRAMES);
	const std::vector<int> enemyAttack = LoadAnim(TEXT("Images/Black_Werewolf/Attack_1.png"), ENEMY_ATTACK_FRAMES);
	const std::vector<int> enemyDamage = LoadAnim(TEXT("Images/Black_Werewolf/Damage.png"), ENEMY_DAMAGE_FRAMES);
	const std::vector<int> enemyDead = LoadAnim(TEXT("Images/Black_Werewolf/Dead.png"), ENEMY_DEAD_FRAMES);

	auto CreateEnemyAtTile = [&](float tileX, float tileY) {
		auto enemy = std::make_unique<Enemy>();
		enemy->Initialize();

		float posX = tileX * Stage::TileSize + (Stage::TileSize * 0.5f);
		float posY = (GameConfig::SCREEN_HEIGHT_F - (Stage::MapHeight * Stage::TileSize))
			+ (tileY * Stage::TileSize) - ENEMY_SPAWN_OFFSET_Y;

		enemy->SetPosition(Vector2D(posX, posY));
		enemy->SetStage(m_stage.get());

		//読み込み済みの画像を、全員で共有して使う
		enemy->SetStateGraphHandles(EnemyState::Idle, enemyIdle);
		enemy->SetStateGraphHandles(EnemyState::Patrol, enemyPatrol);
		enemy->SetStateGraphHandles(EnemyState::Chase, enemyChase);
		enemy->SetStateGraphHandles(EnemyState::Attack, enemyAttack);
		enemy->SetStateGraphHandles(EnemyState::Damage, enemyDamage);
		enemy->SetStateGraphHandles(EnemyState::Dead, enemyDead);

		return enemy;
		};

	//定義した位置に敵を配置する
	for (float spawnTileX : ENEMY_SPAWN_TILES_X)
	{
		m_enemies.push_back(CreateEnemyAtTile(spawnTileX, ENEMY_SPAWN_GROUND_Y));
	}

	//ウェーブ進行管理を初期化し、ボスのアニメーションを登録する
	m_waveManager.Initialize(m_stage.get(), &m_camera);

	if (Enemy* boss = m_waveManager.GetBoss())
	{
		boss->SetStateGraphHandles(EnemyState::Idle, LoadAnim(TEXT("Images/Gorgon_2/Idle.png"), BOSS_IDLE_FRAMES));
		boss->SetStateGraphHandles(EnemyState::Patrol, LoadAnim(TEXT("Images/Gorgon_2/walk.png"), BOSS_PATROL_FRAMES));
		boss->SetStateGraphHandles(EnemyState::Chase, LoadAnim(TEXT("Images/Gorgon_2/Run.png"), BOSS_CHASE_FRAMES));
		boss->SetStateGraphHandles(EnemyState::Attack, LoadAnim(TEXT("Images/Gorgon_2/Attack_1.png"), BOSS_ATTACK_FRAMES));
		boss->SetStateGraphHandles(EnemyState::Damage, LoadAnim(TEXT("Images/Gorgon_2/Damage.png"), BOSS_DAMAGE_FRAMES));
		boss->SetStateGraphHandles(EnemyState::Dead, LoadAnim(TEXT("Images/Gorgon_2/Dead.png"), BOSS_DEAD_FRAMES));
		boss->SetStateGraphHandles(EnemyState::Roar, LoadAnim(TEXT("Images/Gorgon_2/Special.png"), BOSS_ROAR_FRAMES));
	}

	//ゲーム進行に関するタイマー、記録、ポーズ状態を初期化する
	m_transitionTimer = 0.0f;
	m_isPaused = false;
	m_playTime = 0.0f;
	m_maxChain = 0;

	//SoundManager側で設定済みのBGM音量を維持してステージBGMを再生する
	SoundManager::PlayBGM(SoundID::StageBGM);
}

void SceneGame::Update(float deltaTime)
{
	//ポーズメニュー切り替え
	if (Input::IsTrigger(VK_TAB) || Input::IsTrigger('P'))
	{
		m_isPaused = !m_isPaused;
		if (m_isPaused)
		{
			m_pauseMenu.Reset();
		}
	}

	//ポーズ中はメニューだけを更新し、通常のゲーム進行を停止する
	if (m_isPaused)
	{
		m_pauseMenu.Update();

		switch (m_pauseMenu.GetResult())
		{
		case PauseResult::Resume:
			m_isPaused = false;
			break;
		case PauseResult::Retry:
			if (m_sceneManager) m_sceneManager->ChangeScene(SceneType::Game);
			break;
		case PauseResult::Title:
			if (m_sceneManager) m_sceneManager->ChangeScene(SceneType::Title);
			break;
		}
		return;
	}

	Enemy* boss = m_waveManager.GetBoss();

	//ステージをクリアするまでの間、プレイ時間と最大チェイン数を記録する
	if (!m_waveManager.IsStageClear())
	{
		m_playTime += deltaTime;

		if (m_player)
		{
			int currentChain = m_player->GetChainCount();
			if (currentChain > m_maxChain)
			{
				m_maxChain = currentChain;
			}
		}
	}

	//ヒットストップの残り時間を更新し、終了したら時間倍率を通常に戻す
	if (GameConfig::g_hitStopTimer > 0.0f)
	{
		GameConfig::g_hitStopTimer -= deltaTime;
		if (GameConfig::g_hitStopTimer <= 0.0f)
		{
			GameConfig::g_hitStopTimer = 0.0f;
			GameConfig::g_timeScale = 1.0f;
		}
	}

	//ヒットストップ中の時間倍率を反映したデルタタイムを各処理に渡す
	float scaledDeltaTime = deltaTime * GameConfig::g_timeScale;

	//F1キーでデバッグ描画の有効・無効を切り替える
	if (Input::IsTrigger(VK_F1))
	{
		GameConfig::g_isDebugRender = !GameConfig::g_isDebugRender;
	}

	//イベント演出中はプレイヤー操作を停止する
	if (m_player && !m_waveManager.IsEventPlaying())
	{
		m_player->Update(scaledDeltaTime);
	}

	//敵とウェーブ進行を更新する
	UpdateEnemies(scaledDeltaTime);

	Vector2D playerPos = m_player ? m_player->GetPosition() : Vector2D(0.0f, 0.0f);
	m_waveManager.Update(scaledDeltaTime, playerPos, m_enemies);

	//プレイヤー、敵、ボス、ステージ間の衝突判定をまとめて処理する
	CollisionManager::Process(m_player.get(), m_enemies, m_waveManager.GetBoss(), m_stage.get(), &m_camera);

	//ボス戦の進行状況に応じてカメラの追従、固定を切り替える
	GamePhase phase = m_waveManager.GetPhase();
	bool lockBossCamera = (phase == GamePhase::BossIntro || phase == GamePhase::BossBattle);
	m_camera.Update(scaledDeltaTime, playerPos, m_stage.get(), lockBossCamera);

	//ボス戦中はカメラ左端より後ろへ戻れないようプレイヤー位置を制限
	if (lockBossCamera && m_player)
	{
		float arenaLeftWall = m_camera.GetX() + ARENA_LEFT_WALL_MARGIN;
		if (m_player->GetPosition().x < arenaLeftWall)
		{
			Vector2D clampedPos = m_player->GetPosition();
			clampedPos.x = arenaLeftWall;
			m_player->SetPosition(clampedPos);
		}
	}

	//プレイヤー死亡でゲームオーバー遷移
	if (m_player && m_player->IsDead())
	{
		m_transitionTimer += deltaTime;
		if (m_sceneManager && m_transitionTimer >= GAMEOVER_TRANSITION_TIME)
		{
			m_sceneManager->ChangeScene(SceneType::GameOver);
			return;
		}
	}

	//ステージクリア後、一定時間経過してからクリア画面へ遷移する
	if (m_waveManager.IsStageClear())
	{
		m_transitionTimer += deltaTime;
		if (m_sceneManager && m_transitionTimer >= CLEAR_TRANSITION_TIME)
		{

			m_sceneManager->SetGameResult({m_playTime, m_maxChain});
			m_sceneManager->ChangeScene(SceneType::Clear);
			return;
		}
	}

	//ステージ下端より下に落下したら即死させる
	if (m_player && !m_player->IsDead())
	{
		if (m_player->GetPosition().y > GameConfig::SCREEN_HEIGHT_F + 100.0f)
		{
			m_player->Kill();
		}
	}
}

void SceneGame::UpdateEnemies(float deltaTime)
{
	if (!m_player) return;
	Vector2D playerPos = m_player->GetPosition();

	//プレイヤーが存在し、死亡していない敵だけを更新する
	for (auto& enemy : m_enemies)
	{
		if (enemy && !enemy->IsDead())
		{
			enemy->Update(deltaTime, playerPos);
		}
	}
}

void SceneGame::Render()
{
	float camX = m_camera.GetX();
	float camY = m_camera.GetY();

	//カメラ位置を基準に背景、ステージを描画する
	if (m_background) m_background->Render(camX, camY);
	if (m_stage) m_stage->Render(camX, camY);

	//生存しているザコ敵を描画する
	for (const auto& enemy : m_enemies)
	{
		if (enemy && !enemy->IsDead())
		{
			enemy->Render(camX, camY);
		}
	}

	//ボスを描画する
	Enemy* boss = m_waveManager.GetBoss();
	if (boss)
	{
		boss->Render(camX, camY);
	}

	//プレイヤー描画
	if (m_player) m_player->Render(camX, camY);

	//デバッグ表示が有効な時は、当たり判定を重ねて描画する
	if (GameConfig::g_isDebugRender) RenderDebug(camX, camY);

	//プレイヤーUI描画（HPバー、チェイン数等）
	if (m_player) m_player->RenderUI();

	//進行ガイド ＆ ボスHPバー描画
	m_waveManager.RenderUI();

	//ポーズ中はゲーム画面の上にポーズメニューを重ねて表示する
	if (m_isPaused)
	{
		m_pauseMenu.Render();
	}
}

void SceneGame::Finalize()
{
	//ボスが参照するステージ、カメラを解除してからシーンを終了する
	if (Enemy* boss = m_waveManager.GetBoss())
	{
		boss->SetStage(nullptr);
		if (auto* bossEnemy = dynamic_cast<BossEnemy*>(boss))
		{
			bossEnemy->SetCamera(nullptr);
		}
	}

	//背景の終了処理を行い、所有しているオブジェクトを解放する
	if (m_background)
	{
		m_background->Finalize();
		m_background.reset();
	}

	//シーンが所有している敵、プレイヤー、ステージを解放する
	m_enemies.clear();
	m_player.reset();
	m_stage.reset();

	for (int handle : m_graphHandles)
	{
		if (handle != -1) DeleteGraph(handle);
	}

	m_graphHandles.clear();

	//ステージBGMを解放する
	SoundManager::StopBGM();
}

void SceneGame::RequestScreenShake(float duration, float intensity)
{
	//指定した時間と強さでカメラの振動を要求する
	m_camera.RequestShake(duration, intensity);
}

void SceneGame::RenderDebug(float camX, float camY) const
{
	if (m_player && !m_player->IsDead())
	{
		DrawDebugRect(m_player->GetCollisionRect(), camX, camY, ToDxColor(COLOR_DEBUG_BODY));
		if (m_player->IsAttacking())
		{
			DrawDebugRect(m_player->GetAttackRect(), camX, camY, ToDxColor(COLOR_DEBUG_ATTACK));
		}
	}

	auto drawEnemyDebug = [&](const Enemy* enemy)
		{
			if (!enemy || enemy->IsDead()) return;
			DrawDebugRect(enemy->GetCollisionRect(), camX, camY, ToDxColor(COLOR_DEBUG_BODY));
			if (enemy->IsAttacking())
			{
				DrawDebugRect(m_player->GetAttackRect(), camX, camY, ToDxColor(COLOR_DEBUG_ATTACK));
			}
		};

	//ザコ敵とボス
	for (const auto& enemy : m_enemies)
	{
		drawEnemyDebug(enemy.get());
	}
	drawEnemyDebug(m_waveManager.GetBoss());

	//デバッグ表示中であることがわかるようにラベルを出す
	DrawString(20, 100, TEXT("DEBUG [F1]"), ToDxColor(COLOR_DEBUG_TEXT));
}