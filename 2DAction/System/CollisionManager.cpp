#include "CollisionManager.h"
#include "Player.h"
#include "Enemy.h"
#include "Stage.h"
#include "Camera.h"
#include "Collision.h"
#include "GameConfig.h"

namespace
{
	// コンボ段数・ダメージ設定
	constexpr int FINISHER_COMBO_STEP = 3;  //フィニッシュ攻撃となるコンボ段数
	constexpr int NORMAL_ATTACK_DAMAGE = 15; //1・2段目のダメージ
	constexpr int FINISHER_DAMAGE = 30; //3段目のダメージ

	//プレイヤー攻撃ヒット時の演出パラメータ
	constexpr float NORMAL_HITSTOP_DURATION = 0.05f;
	constexpr float NORMAL_HITSTOP_TIMESCALE = 0.1f;

	constexpr float FINISHER_HITSTOP_DURATION = 0.12f;
	constexpr float FINISHER_HITSTOP_TIMESCALE = 0.02f;
	constexpr float FINISHER_SHAKE_DURATION = 0.12f;
	constexpr float FINISHER_SHAKE_INTENSITY = 3.5f;

	//ジャスト回避・被弾時のカメラシェイクパラメータ
	constexpr float JUST_DODGE_SHAKE_DURATION = 0.1f;
	constexpr float JUST_DODGE_SHAKE_INTENSITY = 2.0f;

	constexpr float PLAYER_DAMAGE_SHAKE_DURATION = 0.15f;
	constexpr float PLAYER_DAMAGE_SHAKE_INTENSITY = 2.0f;
}

void CollisionManager::Process(Player* player, std::vector<std::unique_ptr<Enemy>>& enemies, Enemy* boss, Stage* stage, Camera* camera)
{
	if (!player) return;

	//地形との衝突判定
	if (stage)
	{
		player->SetGrounded(false);
		for (auto& enemy : enemies)
		{
			if (enemy && !enemy->IsDead()) enemy->SetGrounded(false);
		}
		if (boss && !boss->IsDead())
		{
			boss->SetGrounded(false);
		}

		for (const auto& terrain : stage->GetTerrains())
		{
			player->ResolveGroundCollision(terrain.collision);
			player->ResolveWallCollision(terrain.collision);

			for (auto& enemy : enemies)
			{
				if (enemy && !enemy->IsDead())
				{
					enemy->ResolveGroundCollision(terrain.collision);
					enemy->ResolveWallCollision(terrain.collision);
				}
			}

			if (boss && !boss->IsDead())
			{
				boss->ResolveGroundCollision(terrain.collision);
				boss->ResolveWallCollision(terrain.collision);
			}
		}
	}

	if (player->IsDead()) return;

	Rect pRect = player->GetCollisionRect();

	//プレイヤー攻撃判定 ＆ 被弾判定関数
	auto processEnemyCollision = [&](Enemy* enemy)
		{
			if (!enemy || enemy->IsDead()) return;

			Rect eRect = enemy->GetCollisionRect();

			//キャラ同士の押し出し
			ResolveCharacterCollision(*player, *enemy);

			//プレイヤー攻撃と敵
			if (player->IsAttacking() && enemy->IsDamageable() && !player->HasHitEnemy(enemy))
			{
				Rect attackRect = player->GetAttackRect();

				if (player->CheckJustDodge(&eRect))
				{
					if (camera) camera->RequestShake(JUST_DODGE_SHAKE_DURATION, JUST_DODGE_SHAKE_INTENSITY);
				}

				if (CheckAABB(attackRect, eRect))
				{
		
					bool isFinisher = player->IsFinisherAttack();
					enemy->TakeDamage(player->GetAttackDamage(), player->GetPosition().x);
					player->AddHitEnemy(enemy);

					//コンボごとのヒットストップ ＆ シェイク演出
					if (isFinisher)
					{
						GameConfig::RequestHitStop(FINISHER_HITSTOP_DURATION, FINISHER_HITSTOP_TIMESCALE);
						if (camera) camera->RequestShake(FINISHER_SHAKE_DURATION, FINISHER_SHAKE_INTENSITY);
					}
					else
					{
						GameConfig::RequestHitStop(NORMAL_HITSTOP_DURATION, NORMAL_HITSTOP_TIMESCALE);
					}

					if (enemy->IsDead())
					{
						player->AddChain();
					}
				}
			}

			//敵の攻撃とプレイヤー
			if (enemy->IsAttacking())
			{
				Rect eAttackRect = enemy->GetAttackRect();
				if (player->CheckJustDodge(&eAttackRect))
				{
					if (camera) camera->RequestShake(JUST_DODGE_SHAKE_DURATION, JUST_DODGE_SHAKE_INTENSITY);
				}
				else if (CheckAABB(eAttackRect, pRect))
				{
					//ダメージが入ったときだけ画面を揺らす
					if (player->TakeDamage(enemy->GetAttackDamage(), enemy->GetPosition().x) && camera)
					{
						camera->RequestShake(PLAYER_DAMAGE_SHAKE_DURATION, PLAYER_DAMAGE_SHAKE_INTENSITY);
					}
				}
			}

			//敵本体との接触
			if (CheckAABB(pRect, eRect))
			{
				player->TakeDamage(enemy->GetContactDamage(), enemy->GetPosition().x);
			}
		};

	//ザコ敵全員と判定
	for (auto& enemy : enemies)
	{
		processEnemyCollision(enemy.get());
	}

	//ボスと判定
	if (boss)
	{
		processEnemyCollision(boss);
	}
}