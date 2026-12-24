#pragma once
#include <vector>
#include <algorithm>

class Enemy;

class HitHistoryManager
{
public:
	void Clear() { m_hitEnemies.clear(); }
	void Add(Enemy* enemy)
	{
		if (enemy && !HasHit(enemy)) m_hitEnemies.push_back(enemy);
	}

	bool HasHit(const Enemy* enemy) const
	{
		return std::find(m_hitEnemies.begin(), m_hitEnemies.end(), enemy) != m_hitEnemies.end();
	}

private:
	std::vector<Enemy*> m_hitEnemies;
};