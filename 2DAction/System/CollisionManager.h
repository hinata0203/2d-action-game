#pragma once
#include <vector>
#include <memory>

class Player;
class Enemy;
class Stage;
class Camera;

class CollisionManager
{
public:
	static void Process(Player* player, std::vector<std::unique_ptr<Enemy>>& enemies, Enemy* boss, Stage* stage, Camera* camera);
};