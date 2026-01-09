#pragma once

#include<memory>
#include<vector>

#include"Cursor.h"
#include"Item.h"
#include"InputHandler.h"

namespace PG3 {
	struct UndoData {
		int OffsetX;
		int OffsetY;
	};

	class Scene {
	public:
		void TrySelect();
		void Undo();

	public:
		void Update();
		void Draw();

	public:
		void Initialize();

	private:
		std::unique_ptr<Cursor> Cursor_{ nullptr };
		std::unique_ptr<InputHandler> InputHandler_{ nullptr };

		std::vector<int> Grid_{};
		std::vector<std::unique_ptr<Item>> Items_{};
		std::vector<UndoData> Stack_UndoData_{};
	};
}