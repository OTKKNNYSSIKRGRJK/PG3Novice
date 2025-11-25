#pragma once

#include"Scene.h"

class ClearScene : public Scene {
public:
	virtual void Update() override;
	virtual void Draw() override;

	virtual void Initialize() override;

	virtual ~ClearScene() = default;
};