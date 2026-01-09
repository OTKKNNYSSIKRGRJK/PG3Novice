#pragma once

namespace PG3 {
	class Cursor {
	public:
		constexpr int X() const noexcept { return X_; }
		constexpr int Y() const noexcept { return Y_; }
		constexpr int PrevX() const noexcept { return PrevX_; }
		constexpr int PrevY() const noexcept { return PrevY_; }

	public:
		void Move(int x_, int y_);

		void Select(int itemID_);
		void Unselect();

		bool IsOccupied();
		int SelectedItemID();

	public:
		void Draw();

	private:
		int X_{ 3 };
		int Y_{ 3 };

		int PrevX_{ 3 };
		int PrevY_{ 3 };

		int SelectedItemID_{ -1 };
	};
}