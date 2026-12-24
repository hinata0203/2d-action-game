#include "GameConfig.h"

namespace GameConfig
{
	bool g_isDebugRender = false;

	float g_timeScale = 1.0f;
	float g_hitStopTimer = 0.0f;

	void RequestHitStop(float duration, float scale)
	{
		g_hitStopTimer = duration;
		g_timeScale = scale;
	}
}