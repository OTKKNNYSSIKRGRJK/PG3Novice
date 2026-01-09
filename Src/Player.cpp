#include"Player.h"

#include<Novice.h>

namespace PG3 {
	float Player::Speed() { return Speed_; }

	void Player::MoveX(float x_) {
		PosX_ += x_;
	}

	void Player::Update() {}

	void Player::Draw() {
		Novice::DrawQuad(
			static_cast<int>(PosX_ - ScaleX_ * 0.5f),
			static_cast<int>(PosY_ - ScaleY_ * 0.5f),
			static_cast<int>(PosX_ + ScaleX_ * 0.5f),
			static_cast<int>(PosY_ - ScaleY_ * 0.5f),
			static_cast<int>(PosX_ - ScaleX_ * 0.5f),
			static_cast<int>(PosY_ + ScaleY_ * 0.5f),
			static_cast<int>(PosX_ + ScaleX_ * 0.5f),
			static_cast<int>(PosY_ + ScaleY_ * 0.5f),
			0, 0, 1, 1, 0, 0xFFFFFFFF
		);
	}

	void Player::Initialize() {
		PosX_ = 100.0f;
		PosY_ = 100.0f;

		ScaleX_ = 50.0f;
		ScaleY_ = 50.0f;

		Speed_ = 5.0f;
	}
}