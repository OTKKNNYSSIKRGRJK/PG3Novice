#pragma once

namespace PG3 {
	class ICommand {
	public:
		virtual void Execute(void* arg_) = 0;

	public:
		ICommand() noexcept = default;
		virtual ~ICommand() noexcept = default;
	};
}