#include"Item.h"

#include<Novice.h>

namespace PG3 {
	void Item::SetIsSelected(int isSelected_) { IsSelected_ = !!isSelected_; }
	int Item::IsSelected() { return IsSelected_; }

	void Item::Draw() {
		Novice::DrawQuad(
			X_ * 20 + 5,
			Y_ * 20 + 5,
			X_ * 20 + 15,
			Y_ * 20 + 5,
			X_ * 20 + 5,
			Y_ * 20 + 15,
			X_ * 20 + 15,
			Y_ * 20 + 15,
			0, 0, 1, 1, 0, IsSelected_ ? (0xFF7F7FFF) : (0xFFFFFFBF)
		);
	}
}