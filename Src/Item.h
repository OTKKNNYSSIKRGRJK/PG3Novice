#pragma once

namespace PG3 {
	class Item {
	public:
		void X(int x_) { X_ = x_; }
		void Y(int y_) { Y_ = y_; }

		constexpr int X() const noexcept { return X_; }
		constexpr int Y() const noexcept { return Y_; }

		void SetIsSelected(int isSelected_);
		int IsSelected();

	public:
		void Draw();

	private:
		int X_{ 0 };
		int Y_{ 0 };

		int IsSelected_{ 0 };
	};
}