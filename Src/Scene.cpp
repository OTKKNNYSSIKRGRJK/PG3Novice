#include"Scene.h"

#include<random>

#include<Novice.h>

#include"CommandID.h"

//#include<imgui.h>

namespace PG3 {
	void Scene::TrySelect() {
		int cursorX = Cursor_->X();
		int cursorY = Cursor_->Y();

		if(Cursor_->IsOccupied()){
			Grid_[cursorY * 64 + cursorX] = Cursor_->SelectedItemID();
			Items_[Cursor_->SelectedItemID()]->SetIsSelected(0);
			Cursor_->Unselect();

			Stack_UndoData_.clear();
		}
		else {
			for (auto const& item : Items_) {
				if (item->X() == cursorX && item->Y() == cursorY) {
					Cursor_->Select(Grid_[cursorY * 64 + cursorX]);
					item->SetIsSelected(1);
					break;
				}
			}
		}
	}

	void Scene::Undo() {
		if (!Stack_UndoData_.empty()) {
			auto const& undoData{ Stack_UndoData_.back() };
			int const x{ Cursor_->X() };
			int const y{ Cursor_->Y() };

			Cursor_->Move(-undoData.OffsetX, -undoData.OffsetY);
			Stack_UndoData_.pop_back();

			Grid_[y * 64 + x] ^= Cursor_->SelectedItemID();
			Grid_[(y - undoData.OffsetY) * 64 + (x - undoData.OffsetX)] ^= Cursor_->SelectedItemID();
		}
	}

	void Scene::Update() {
		auto* cmd{ InputHandler_->Update() };
		if (cmd) {
			cmd->Execute();
		}

		int const cursorPrevX{ Cursor_->PrevX() };
		int const cursorPrevY{ Cursor_->PrevY() };
		int const cursorX{ Cursor_->X() };
		int const cursorY{ Cursor_->Y() };

		int const offsetX{ cursorX - cursorPrevX };
		int const offsetY{ cursorY - cursorPrevY };

		if (cmd && cmd->ID() == CommandID::MOVE && Cursor_->IsOccupied() && (offsetX || offsetY)) {
			auto selectedItemID = Cursor_->SelectedItemID();
			auto cellItemID = Grid_[cursorY * 64 + cursorX];
			if (cellItemID > -1 && cellItemID != selectedItemID) {
				Cursor_->Move(-offsetX, -offsetY);
			}
			else {
				Stack_UndoData_.emplace_back(offsetX, offsetY);

				if (Grid_[cursorPrevY * 64 + cursorPrevX] != Cursor_->SelectedItemID()) {
					Grid_[cursorPrevY * 64 + cursorPrevX] ^= Cursor_->SelectedItemID();
				}
				else {
					Grid_[cursorPrevY * 64 + cursorPrevX] = -1;
				}
				Grid_[cursorY * 64 + cursorX] ^= Cursor_->SelectedItemID();
			}
		}

		auto selectedItemID = Cursor_->SelectedItemID();
		if (selectedItemID > -1) {
			Items_[selectedItemID]->X(cursorX);
			Items_[selectedItemID]->Y(cursorY);
		}

		/*ImGui::Begin("Debug");
		ImGui::Text("SelectedID = %d", selectedItemID);
		ImGui::Text("cellItemID current = %d", Grid_[cursorY * 64 + cursorX]);
		ImGui::Text("cellItemID previous = %d", Grid_[cursorPrevY * 64 + cursorPrevX]);
		ImGui::End();*/
	}

	void Scene::Draw() {
		// Grid
		for (int i = 1; i < 64; ++i) {
			Novice::DrawLine(i * 20, 0, i * 20, 720, 0xFFFFFF7F);
		}
		for (int i = 1; i < 36; ++i) {
			Novice::DrawLine(0, i * 20, 1280, i * 20, 0xFFFFFF7F);
		}

		for (auto const& item : Items_) {
			item->Draw();
		}

		Cursor_->Draw();
	}

	void Scene::Initialize() {
		Cursor_.reset(new Cursor{});

		InputHandler_.reset(new InputHandler{});
		InputHandler_->Initialize(Cursor_.get(), this);

		Grid_.assign(64LLU * 36LLU, -1);

		auto rndEngine{ std::mt19937{ std::random_device{}() } };
		for (int i = 0; i < 36; ++i) {
			int x = rndEngine() % 64;
			int y = rndEngine() % 36;

			while (Grid_[y * 64 + x] != -1) {
				x = rndEngine() % 64;
				y = rndEngine() % 36;
			}

			auto& item{ Items_.emplace_back(new Item{}) };
			item->X(x);
			item->Y(y);
			Grid_[y * 64 + x] = i;
		}

		Stack_UndoData_.clear();
	}
}