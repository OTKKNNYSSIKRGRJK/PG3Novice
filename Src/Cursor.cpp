#include"Cursor.h"

#include<algorithm>

#include<Novice.h>

namespace PG3 {
	void Cursor::Move(int x_, int y_) {
		int const x = std::clamp(X_ + x_, 0, 63);
		int const y = std::clamp(Y_ + y_, 0, 35);
		if (X_ != x || Y_ != y) {
			PrevX_ = X_;
			PrevY_ = Y_;
		}
		X_ = x;
		Y_ = y;
	}

	void Cursor::Select(int itemID_) {
		SelectedItemID_ = itemID_;
	}
	void Cursor::Unselect() {
		SelectedItemID_ = -1;
	}

	bool Cursor::IsOccupied() {
		return (SelectedItemID_ != -1);
	}

	int Cursor::SelectedItemID() {
		return SelectedItemID_;
	}

	void Cursor::Draw() {
		Novice::DrawBox(
			X_ * 20,
			Y_ * 20,
			20, 20,
			0.0f,
			0xFF2F2FEF,
			kFillModeWireFrame
		);
	}
}