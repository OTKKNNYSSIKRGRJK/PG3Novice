#include"InputHandler.h"

#include<Novice.h>

#include"Player.h"

namespace PG3 {
	class Command_PressKeyA : public ICommand {
	public:
		virtual void Execute(void* player_) override {
			Player& player{ *static_cast<Player*>(player_) };
			player.MoveX(-player.Speed());
		}
	};

	class Command_PressKeyD : public ICommand {
	public:
		virtual void Execute(void* player_) override {
			Player& player{ *static_cast<Player*>(player_) };
			player.MoveX(player.Speed());
		}
	};

	ICommand* InputHandler::Update() {
		if (Novice::CheckHitKey(DIK_A)) {
			return PressKeyA_.get();
		}

		if (Novice::CheckHitKey(DIK_D)) {
			return PressKeyD_.get();
		}

		return nullptr;
	}

	void InputHandler::Initialize() {
		PressKeyA_.reset(new Command_PressKeyA{});
		PressKeyD_.reset(new Command_PressKeyD{});
	}
}