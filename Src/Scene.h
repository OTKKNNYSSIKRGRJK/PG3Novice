#pragma once

#include<memory>

#include"Player.h"
#include"InputHandler.h"

namespace PG3 {
	class Scene {
	public:
		void Update();
		void Draw();

	public:
		void Initialize();

	private:
		std::unique_ptr<Player> Player_{ nullptr };
		std::unique_ptr<InputHandler> InputHandler_{ nullptr };
	};
}