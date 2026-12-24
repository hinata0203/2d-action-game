#include "Game.h"
#include "SoundManager.h"
#include <algorithm>

namespace
{
	//ˆ——‚¿‚É1ƒtƒŒ[ƒ€‚ÌˆÚ“®—Ê‚¤‚ª‘å‚«‚­‚È‚è‚·‚¬‚È‚¢‚æ‚¤AdeltaTime‚ÉãŒÀ‚ğİ‚¯‚é
	constexpr float MAX_DELTA_TIME = 1.0f / 60.0f;
}

void Game::Initialize()
{
	SoundManager::Initialize();
	m_sceneManager.Initialize();
}

void Game::Update(float deltaTime)
{
	deltaTime = (std::min)(deltaTime, MAX_DELTA_TIME);
	m_sceneManager.Update(deltaTime);
}

void Game::Render()
{
	m_sceneManager.Render();
}

void Game::Finalize()
{
	m_sceneManager.Finalize();
	SoundManager::Finalize();
}