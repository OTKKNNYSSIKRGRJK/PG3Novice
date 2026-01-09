#pragma once

namespace PG3 {
	class Player {
	public:
		float Speed();

	public:
		void MoveX(float x_);

	public:
		void Update();
		void Draw();

	public:
		void Initialize();

	private:
		float PosX_{};
		float PosY_{};

		float ScaleX_{};
		float ScaleY_{};

		float Speed_{};
	};
}