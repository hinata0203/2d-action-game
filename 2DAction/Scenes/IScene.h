#pragma once

class SceneManager;

class IScene
{
public:
	virtual ~IScene() = default;
	virtual void Initialize() {}
	virtual void Update(float deltaTime) = 0;
	virtual void Render() = 0;
	virtual void Finalize() {}

	void SetSceneManager(SceneManager* manager) { m_sceneManager = manager; }

protected:
	SceneManager* m_sceneManager = nullptr;
};