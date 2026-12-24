#include "SceneManager.h"
#include "SceneGame.h"
#include "SceneGameOver.h"
#include "SceneClear.h"
#include "SceneTitle.h"

void SceneManager::Initialize()
{
	//ゲーム開始時のシーンとしてタイトル画面を生成する
	ChangeScene(SceneType::Title);
	ApplySceneChange();
}

void SceneManager::Update(float deltaTime)
{
	if (m_currentScene)
	{
		m_currentScene->Update(deltaTime);
	}

	if (m_hasNextScene)
	{
		ApplySceneChange();
	}
}

void SceneManager::Render()
{
	if (m_currentScene)
	{
		m_currentScene->Render();
	}
}

void SceneManager::ChangeScene(SceneType nextScene)
{
	m_hasNextScene = true;
	m_nextSceneType = nextScene;

}

void SceneManager::ApplySceneChange()
{
	m_hasNextScene = false;

	auto nextScene = CreateScene(m_nextSceneType);
	if (!nextScene) return;

	//現在のシーンを終了し、使用しているリソースを解放する
	if (m_currentScene)
	{
		m_currentScene->Finalize();
		m_currentScene.reset();
	}

	//新しいシーンにSceneManagerを設定して初期化する
	nextScene->SetSceneManager(this);
	nextScene->Initialize();
	m_currentScene = std::move(nextScene);
}

void SceneManager::Finalize()
{
	if (m_currentScene)
	{
		m_currentScene->Finalize();
		m_currentScene.reset();
	}
}