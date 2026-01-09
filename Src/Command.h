#pragma once

namespace PG3 {
	class ICommand {
	public:
		virtual constexpr int ID() const noexcept = 0;

	public:
		virtual void Execute() = 0;

	public:
		ICommand() noexcept = default;
		virtual ~ICommand() noexcept = default;
	};
}