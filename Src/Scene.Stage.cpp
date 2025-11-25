#include"Scene.Stage.h"

#include<Novice.h>

#include<cmath>

extern int NextSceneNo;

namespace {
	float const Sqrt_3{ std::sqrt(3.0f) };
}

void StageScene::Update() {
	EnemyPosX_ = EnemyInitPosX_ + 300.0f * std::sin(TimeFactor_ * 2.1f);
	EnemyPosY_ = EnemyInitPosY_ + 50.0f * std::sin(TimeFactor_ * 3.2f);

	for (auto& bullet : Bullets_) {
		if (bullet.IsActive) {
			float const dx = EnemyPosX_ - bullet.PosX;
			float const dy = EnemyPosY_ - bullet.PosY;
			float const d2 = dx * dx + dy * dy;

			if (d2 <= (EnemySize_ + BulletSize_) * (EnemySize_ + BulletSize_)) {
				EnemyHP_ -= 0.5f;
				bullet.IsActive = 0;
			}

			if (bullet.PosY < 0.0f || bullet.PosY > 720.0f || bullet.PosX < 0.0f || bullet.PosX > 1280.0f) {
				bullet.IsActive = 0;
			}

			float const invD2 = 1.0f / d2;
			float const accX = invD2 * dx * 500.0f;
			float const accY = invD2 * dy * 500.0f;
			bullet.VelX += accX;
			bullet.VelY += accY;
			bullet.PosX += bullet.VelX;
			bullet.PosY += bullet.VelY;
		}
	}

	if (Novice::CheckHitKey(DIK_W) || Novice::CheckHitKey(DIK_UP)) { PlayerPosY_ -= PlayerSpeed_; }
	if (Novice::CheckHitKey(DIK_S) || Novice::CheckHitKey(DIK_DOWN)) { PlayerPosY_ += PlayerSpeed_; }
	if (Novice::CheckHitKey(DIK_A) || Novice::CheckHitKey(DIK_LEFT)) { PlayerPosX_ -= PlayerSpeed_; }
	if (Novice::CheckHitKey(DIK_D) || Novice::CheckHitKey(DIK_RIGHT)) { PlayerPosX_ += PlayerSpeed_; }

	int cnt = 0;
	if (Novice::CheckHitKey(DIK_SPACE)) {
		for (auto& bullet : Bullets_) {
			if (!bullet.IsActive) {
				bullet.IsActive = 1;
				bullet.PosX = PlayerPosX_;
				bullet.PosY = PlayerPosY_;
				bullet.VelX = -5.0f + 2.5f * cnt;
				bullet.VelY = -20.0f;

				++cnt;
				if (cnt > 4) {
					break;
				}
			}
		}
	}

	TimeFactor_ += 0.1f;

	if (EnemyHP_ <= 0.0f) {
		NextSceneNo = 2;
	}
}

void StageScene::Draw() {
	Novice::ScreenPrintf(0, 0, "WASD / Arrow Keys : Move");
	Novice::ScreenPrintf(0, 20, "Space key : Shoot");
	Novice::ScreenPrintf(0, 40, "Enemy HP : %.2f", EnemyHP_);

	Novice::DrawTriangle(
		static_cast<int>(PlayerPosX_),
		static_cast<int>(PlayerPosY_ - PlayerSize_ * 2.0f),
		static_cast<int>(PlayerPosX_ + PlayerSize_ * Sqrt_3),
		static_cast<int>(PlayerPosY_ + PlayerSize_),
		static_cast<int>(PlayerPosX_ - PlayerSize_ * Sqrt_3),
		static_cast<int>(PlayerPosY_ + PlayerSize_),
		0x0000FFFF,
		kFillModeSolid
	);

	Novice::DrawEllipse(
		static_cast<int>(EnemyPosX_),
		static_cast<int>(EnemyPosY_),
		static_cast<int>(EnemySize_), static_cast<int>(EnemySize_), 0.0f,
		0xFF0000FF,
		kFillModeSolid
	);

	for (auto& bullet : Bullets_) {
		if (bullet.IsActive) {
			Novice::DrawQuad(
				static_cast<int>(bullet.PosX - BulletSize_),
				static_cast<int>(bullet.PosY - BulletSize_),
				static_cast<int>(bullet.PosX + BulletSize_),
				static_cast<int>(bullet.PosY - BulletSize_),
				static_cast<int>(bullet.PosX - BulletSize_),
				static_cast<int>(bullet.PosY + BulletSize_),
				static_cast<int>(bullet.PosX + BulletSize_),
				static_cast<int>(bullet.PosY + BulletSize_),
				0, 0, 1, 1, 0, 0xFFFFFFFF
			);
		}
	}
}

void StageScene::Initialize() {
	for (auto& bullet : Bullets_) {
		bullet.IsActive = 0;
	}

	PlayerPosX_ = 600.0f;
	PlayerPosY_ = 600.0f;
	PlayerSpeed_ = 10.0f;

	EnemyPosX_ = EnemyInitPosX_;
	EnemyPosY_ = EnemyInitPosY_;
	EnemyHP_ = 100.0f;

	TimeFactor_ = 0.0f;
}