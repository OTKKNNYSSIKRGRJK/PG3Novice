#pragma once

#include<memory>
#include<array>
#include<vector>
#include<utility>

#include"Command.h"

namespace PG3 {
	class Cursor;
	class Scene;

	class InputHandler {
	public:
		ICommand* Update();

	public:
		void Initialize(Cursor* cursor_, Scene* scene_);

	private:
		std::vector<std::pair<int, std::unique_ptr<ICommand>>> TriggerKeyCommands_{};
		std::unique_ptr<ICommand> Command_Select_{};
		std::unique_ptr<ICommand> Command_Undo_{};

		std::array<char, 256LLU> Keys_Current_{};
		std::array<char, 256LLU> Keys_Previous_{};
	};
}