#pragma once
#include <unordered_map>
#include <string>
#include <tchar.h>

//効果音・BGMの識別用ID
enum class SoundID
{
	Attack,
	JustDodge,
	Damage,
	EnemyDamage,
	EnemyDead,
	Select,
	Decide,
	StageBGM, 
	BossBGM
};

class SoundManager
{
public:
	static void Initialize();
	static void PlaySE(SoundID id);

	static void PlayBGM(SoundID id, int volume = 180);
	static void StopBGM();

	//音量設定のゲッター・セッターを追加
	static void SetBGMVolume(int volume);
	static int GetBGMVolume() { return s_bgmVolume; }

	static void SetSEVolume(int volume);
	static int GetSEVolume() { return s_seVolume; }

	static void Finalize();

private:
	static void LoadSE(SoundID id, const TCHAR* filePath);

private:
	static std::unordered_map<SoundID, int> s_soundHandles;
	static SoundID s_currentBGM; 
	static bool s_isPlayingBGM;

	static int s_bgmVolume;
	static int s_seVolume;
};