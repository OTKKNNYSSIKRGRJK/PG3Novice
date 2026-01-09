#include"InputHandler.h"

#include<Novice.h>

#include"Cursor.h"
#include"Scene.h"

#include"CommandID.h"

namespace PG3 {
	namespace {
		template<int KeyCode, int MoveX, int MoveY>
		class Command_PressKey : public ICommand {
		public:
			virtual void Execute() override {
				Cursor_->Move(MoveX, MoveY);
			}

			virtual constexpr int ID() const noexcept override { return CommandID::MOVE; }

		public:
			Command_PressKey(Cursor* cursor_) : Cursor_{ cursor_ } {}
			virtual ~Command_PressKey() noexcept = default;

		private:
			Cursor* Cursor_{ nullptr };
		};

		class Command_Select : public ICommand {
		public:
		public:
			virtual void Execute() override {
				Scene_->TrySelect();
			}

			virtual constexpr int ID() const noexcept override { return CommandID::SELECT; }

		public:
			Command_Select(Scene* scene_) : Scene_{ scene_ } {}
			virtual ~Command_Select() noexcept = default;

		private:
			Scene* Scene_{ nullptr };
		};

		class Command_Undo : public ICommand {
		public:
			virtual void Execute() override {
				Scene_->Undo();
			}

			virtual constexpr int ID() const noexcept override { return CommandID::UNDO; }

		public:
			Command_Undo(Scene* scene_) : Scene_{ scene_ } {}
			virtual ~Command_Undo() noexcept = default;

		private:
			Scene* Scene_{ nullptr };
		};
	}

	ICommand* InputHandler::Update() {
		Keys_Current_.swap(Keys_Previous_);
		Novice::GetHitKeyStateAll(Keys_Current_.data());

		auto isKeyTriggered{
			[this] (int keyCode_) {
				return (Keys_Current_[keyCode_] && !Keys_Previous_[keyCode_]);
			}
		};

		for (auto const& triggerKeyCmd : TriggerKeyCommands_) {
			int keyCode{ triggerKeyCmd.first };
			if (isKeyTriggered(keyCode)) {
				return triggerKeyCmd.second.get();
			}
		}

		if (isKeyTriggered(DIK_SPACE)) {
			return Command_Select_.get();
		}

		if ((Keys_Current_[DIK_LCONTROL] || Keys_Current_[DIK_RCONTROL]) && isKeyTriggered(DIK_Z)) {
			return Command_Undo_.get();
		}

		return nullptr;
	}

	void InputHandler::Initialize(Cursor* cursor_, Scene* scene_) {
		TriggerKeyCommands_.emplace_back(std::make_pair(DIK_W, new Command_PressKey<DIK_A, 0, -1>{ cursor_ }));
		TriggerKeyCommands_.emplace_back(std::make_pair(DIK_S, new Command_PressKey<DIK_A, 0, 1>{ cursor_ }));
		TriggerKeyCommands_.emplace_back(std::make_pair(DIK_A, new Command_PressKey<DIK_A, -1, 0>{ cursor_ }));
		TriggerKeyCommands_.emplace_back(std::make_pair(DIK_D, new Command_PressKey<DIK_A, 1, 0>{ cursor_ }));

		TriggerKeyCommands_.emplace_back(std::make_pair(DIK_UP, new Command_PressKey<DIK_A, 0, -1>{ cursor_ }));
		TriggerKeyCommands_.emplace_back(std::make_pair(DIK_DOWN, new Command_PressKey<DIK_A, 0, 1>{ cursor_ }));
		TriggerKeyCommands_.emplace_back(std::make_pair(DIK_LEFT, new Command_PressKey<DIK_A, -1, 0>{ cursor_ }));
		TriggerKeyCommands_.emplace_back(std::make_pair(DIK_RIGHT, new Command_PressKey<DIK_A, 1, 0>{ cursor_ }));

		Command_Select_.reset(new Command_Select{ scene_ });
		Command_Undo_.reset(new Command_Undo{ scene_ });

		Keys_Current_.fill(0);
	}
}