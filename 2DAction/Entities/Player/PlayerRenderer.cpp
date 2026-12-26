#include "PlayerRenderer.h"
#include "DxLib.h"
#include "GameConfig.h"
#include "Color.h"

namespace
{
	//スプライト描画設定
	constexpr double SPRITE_SCALE = 1.0;
	constexpr double SPRITE_ANGLE = 0.0;

	//被弾時の無敵点滅設定
	constexpr float BLINK_FREQUENCY = 10.0f; 
	constexpr int   BLINK_CYCLE = 2;    

	//画像未設定時（フォールバック矩形描画）のカラー定義
	constexpr ColorRGB COLOR_FALLBACK_NORMAL = { 100, 200, 255 }; // 通常時の水色
	constexpr ColorRGB COLOR_FALLBACK_JUST_DODGE = { 255, 255,   0 }; // ジャスト回避中の黄色
	constexpr ColorRGB COLOR_FALLBACK_BORDER = { 255, 255, 255 }; // 枠線の白


}

//ステートとコンボ段階に対応するアニメーション画像を取得する
const std::vector<int>* PlayerRenderer::FindFrameHandles(PlayerState state, int comboIndex) const
{
	if (state == PlayerState::Attack)
	{
		//攻撃中はコンボ段階に対応した画像を優先する
		auto it = m_comboGraphHandles.find(comboIndex);
		if (it != m_comboGraphHandles.end() && !it->second.empty())
		{
			return &(it->second);
		}
	}

	//コンボ専用の画像がない場合、ステート共通の画像を使用する
	auto it = m_stateGraphHandles.find(state);
	if (it != m_stateGraphHandles.end() && !it->second.empty())
	{
		return &(it->second);
	}

	return nullptr;
}

//現在のステートに対応するアニメーションフレームを時間経過に合わせて更新する
void PlayerRenderer::UpdateAnimation(float deltaTime, PlayerState state, int comboIndex)
{
	const std::vector<int>* currentHandles = FindFrameHandles(state, comboIndex);
	if (!currentHandles) return;

	int totalFrames = static_cast<int>(currentHandles->size());

	m_animTimer += deltaTime;
	if (m_animTimer >= m_animSpeed)
	{
		m_animTimer = 0.0f;

		//攻撃、ジャンプ、死亡、被ダメージは最後のフレームで停止させる
		if (state == PlayerState::Attack || state == PlayerState::Jump || state == PlayerState::Dead || state == PlayerState::Damage || state == PlayerState::Dodge)
		{
			if (m_animFrame < totalFrames - 1)
			{
				m_animFrame++;
			}
		}
		//待機や移動などのアニメーションは最後まで再生したら先頭に戻す
		else
		{
			m_animFrame = (m_animFrame + 1) % totalFrames;
		}
	}
}

//現在のステートとコンボ段階に対応する描画用ハンドルを取得する
int PlayerRenderer::GetCurrentFrameHandle(PlayerState state, int comboIndex) const
{
	const std::vector<int>* currentHandles = FindFrameHandles(state, comboIndex);
	if (!currentHandles) return -1;

	//フレーム番号が要素数を超えないようにする
	int frameCount = static_cast<int>(currentHandles->size());
	int safeFrame = (m_animFrame >= frameCount) ? (frameCount - 1) : m_animFrame;
	return (*currentHandles)[safeFrame];
}

void PlayerRenderer::Render(const PlayerRenderData& data)
{
	//被弾時の無敵点滅。ジャスト回避中は残像で表現するため点滅させない
	if (data.invincibleTimer > 0.0f && !data.isJustDodge)
	{
		int blink = static_cast<int>(data.invincibleTimer * BLINK_FREQUENCY) % BLINK_CYCLE;
		if (blink == 0) return;
	}

	//ワールド座標からカメラ位置を引いて画面座標に変換する
	int screenX = static_cast<int>(data.position.x - data.cameraX);
	int screenY = static_cast<int>(data.position.y - data.cameraY) - GameConfig::CHARA_SPRITE_OFFSET_Y;
	int turnFlag = (data.facingDirection < 0.0f) ? TRUE : FALSE;

	int frameHandle = GetCurrentFrameHandle(data.state, data.comboIndex);

	if (frameHandle != -1)
	{
		//取得した画像を向きに合わせて反転して描画する
		DrawRotaGraph(screenX, screenY, SPRITE_SCALE, SPRITE_ANGLE, frameHandle, TRUE, turnFlag);
	}
}