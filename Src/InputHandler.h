#pragma once

#include<memory>

#include"Command.h"

namespace PG3 {
	class InputHandler {
	public:
		ICommand* Update();

	public:
		void Initialize();

	private:
		std::unique_ptr<ICommand> PressKeyA_{ nullptr };
		std::unique_ptr<ICommand> PressKeyD_{ nullptr };
	};
}