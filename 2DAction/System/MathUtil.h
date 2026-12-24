#pragma once
#include <cmath>

namespace MathUtil
{
	//減衰率を調整したときの基準フレームレート
	constexpr float REFERENCE_FPS = 60.0f;

	//60fpsで1フレーム当たりrate倍になる減衰を、フレームレートに依存しない形で計算する
	inline float DampingFactor(float rate, float deltaTime)
	{
		return std::pow(rate, deltaTime*REFERENCE_FPS);
	}
}