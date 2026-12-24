#include "SoundManager.h"
#include "DxLib.h"
#include <algorithm>

namespace
{
	//音量設定範囲
	constexpr int VOLUME_MIN = 0;
	constexpr int VOLUME_MAX = 255;

	//PauseMenuの音量設定と整合する初期値
	constexpr int DEFAULT_BGM_VOLUME = 175; 
	constexpr int DEFAULT_SE_VOLUME = 225; 

	//DxLibで無効なサウンドハンドルを表す値
	constexpr int INVALID_SOUND_HANDLE = -1;

	//IDに対応する有効なサウンドハンドルを取得する
	//未登録または読み込みに失敗している場合は無効値を返す
	int FindValidHandle(const std::unordered_map<SoundID, int>& handles, SoundID id)
	{
		auto it = handles.find(id);
		if (it != handles.end() && it->second != INVALID_SOUND_HANDLE)
		{
			return it->second;
		}
		return INVALID_SOUND_HANDLE;
	}
}

std::unordered_map<SoundID, int> SoundManager::s_soundHandles;
SoundID SoundManager::s_currentBGM = SoundID::StageBGM;
bool SoundManager::s_isPlayingBGM = false;
int SoundManager::s_bgmVolume = DEFAULT_BGM_VOLUME;
int SoundManager::s_seVolume = DEFAULT_SE_VOLUME;

void SoundManager::Initialize()
{
	//既存のサウンドを解放してから、使用する音声ファイルを読み込む
	Finalize();

	LoadSE(SoundID::Attack, TEXT("Sounds/attack.mp3"));
	LoadSE(SoundID::JustDodge, TEXT("Sounds/just_dodge.mp3"));
	LoadSE(SoundID::Damage, TEXT("Sounds/player_damage.mp3"));
	LoadSE(SoundID::EnemyDamage, TEXT("Sounds/enemy_damage.mp3"));
	LoadSE(SoundID::EnemyDead, TEXT("Sounds/enemy_dead.mp3"));

	LoadSE(SoundID::Select, TEXT("Sounds/select.mp3"));
	LoadSE(SoundID::Decide, TEXT("Sounds/decide.mp3"));

	LoadSE(SoundID::StageBGM, TEXT("Sounds/stage_bgm.mp3"));
	LoadSE(SoundID::BossBGM, TEXT("Sounds/boss_bgm.mp3"));
}

void SoundManager::LoadSE(SoundID id, const TCHAR* filePath)
{
	int handle = LoadSoundMem(filePath);
	if (handle != INVALID_SOUND_HANDLE)
	{
		//読み込みに成功したサウンドをIDと対応づけて管理する
		s_soundHandles[id] = handle;
	}
}

void SoundManager::PlaySE(SoundID id)
{
	int handle = FindValidHandle(s_soundHandles, id);
	if (handle != INVALID_SOUND_HANDLE)
	{
		//再生時に現在のSE音量を適用し、同じ音声の重複再生を許可する
		ChangeVolumeSoundMem(s_seVolume, handle);
		PlaySoundMem(handle, DX_PLAYTYPE_BACK, TRUE);
	}
}

void SoundManager::PlayBGM(SoundID id, int volume)
{
	//同じBGMが再生中なら、再生しなおさない
	if (s_isPlayingBGM && s_currentBGM == id) return;

	//別のBGMが再生中なら停止してから切り替える
	StopBGM();

	//volumeが負数の場合は、SoundManagerに保存されている音量設定を使用する
	int targetVolume = (volume >= VOLUME_MIN) ? (std::min)(volume, VOLUME_MAX) : s_bgmVolume;

	int handle = FindValidHandle(s_soundHandles, id);
	if (handle != INVALID_SOUND_HANDLE)
	{
		ChangeVolumeSoundMem(targetVolume, handle);
		PlaySoundMem(handle, DX_PLAYTYPE_LOOP, TRUE);

		//再生中のBGM情報を更新する
		s_currentBGM = id;
		s_isPlayingBGM = true;
	}
}

void SoundManager::SetBGMVolume(int volume)
{
	//音量をDxLibの設定範囲内に収める
	s_bgmVolume = (std::max)(VOLUME_MIN, (std::min)(volume, VOLUME_MAX));

	//再生中のBGMがあれば音量を変更する
	if (s_isPlayingBGM)
	{
		int handle = FindValidHandle(s_soundHandles, s_currentBGM);
		if (handle != INVALID_SOUND_HANDLE)
		{
			ChangeVolumeSoundMem(s_bgmVolume, handle);
		}
	}
}

void SoundManager::SetSEVolume(int volume)
{
	//音量をDxLibの設定範囲内に収める
	s_seVolume = (std::max)(VOLUME_MIN, (std::min)(volume, VOLUME_MAX));
}

void SoundManager::StopBGM()
{
	if (!s_isPlayingBGM) return;

	int handle = FindValidHandle(s_soundHandles, s_currentBGM);
	if (handle != INVALID_SOUND_HANDLE)
	{
		StopSoundMem(handle);
	}

	//再生状態を解除する
	s_isPlayingBGM = false;
}

void SoundManager::Finalize()
{
	//管理しているサウンドハンドルをすべて解放する
	for (auto& pair : s_soundHandles)
	{
		if (pair.second != INVALID_SOUND_HANDLE)
		{
			DeleteSoundMem(pair.second);
		}
	}

	//解放済みハンドルを管理対象から取り除く
	s_soundHandles.clear();
	s_isPlayingBGM = false;
}