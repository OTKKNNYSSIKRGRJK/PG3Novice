#pragma once

#include"Scene.h"

struct Bullet {
	float PosX;
	float PosY;
	float VelX;
	float VelY;

	int IsActive;
};

class StageScene : public Scene {
public:
	virtual void Update();
	virtual void Draw();

	virtual void Initialize();

	virtual ~StageScene() = default;

private:
	float PlayerPosX_;
	float PlayerPosY_;
	float PlayerSpeed_;

	float EnemyInitPosX_{ 600.0f };
	float EnemyInitPosY_{ 100.0f };
	float EnemyPosX_;
	float EnemyPosY_;
	float EnemyHP_;

	Bullet Bullets_[256];

	float PlayerSize_{ 20.0f };
	float EnemySize_{ 40.0f };
	float BulletSize_{ 5.0f };

	float TimeFactor_{ 0.0f };
};