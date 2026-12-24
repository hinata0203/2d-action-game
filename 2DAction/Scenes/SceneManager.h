#pragma once

#include <memory>
#include "IScene.h"
#include "SceneTitle.h"
#include "SceneClear.h"
#include "SceneGameOver.h"
#include "SceneGame.h"

enum class SceneType
{
	Title,
	Game,
	GameOver,
	Clear
};

//シーン間で受け渡すクリア結果
struct GameResult
{
    float clearTime = 0.0f;
    int maxChain = 0;
};

class SceneManager
{
public:
	void Initialize();
	void Update(float deltaTime);
	void Render();
    void Finalize();

	void ChangeScene(SceneType nextScene);
    IScene* GetCurrentScene() const { return m_currentScene.get(); }

    void SetGameResult(const GameResult& result) { m_gameResult = result; }
    const GameResult& GetGameResult() const { return m_gameResult; }
private:
	std::unique_ptr<IScene> m_currentScene;

    //予約された次のシーン
    bool m_hasNextScene = false;
    SceneType m_nextSceneType = SceneType::Title;

    //予約されたシーンを切り替える
    void ApplySceneChange();

    GameResult m_gameResult;

    std::unique_ptr<IScene> CreateScene(SceneType type)
    {
        switch (type)
        {
        case SceneType::Title:
            return std::make_unique<SceneTitle>();

        case SceneType::Game:
            return std::make_unique<SceneGame>();

        case SceneType::GameOver:
            return std::make_unique<SceneGameOver>();

        case SceneType::Clear:
            return std::make_unique<SceneClear>();
        }

        return nullptr;
    }
};