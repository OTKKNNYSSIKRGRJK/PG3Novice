#include"Scene.h"

namespace PG3 {
	void Scene::Update() {
		auto* cmd{ InputHandler_->Update() };
		if (cmd) {
			cmd->Execute(Player_.get());
		}
	}

	void Scene::Draw() {
		Player_->Draw();
	}

	void Scene::Initialize() {
		Player_.reset(new Player{});
		Player_->Initialize();

		InputHandler_.reset(new InputHandler{});
		InputHandler_->Initialize();
	}
}