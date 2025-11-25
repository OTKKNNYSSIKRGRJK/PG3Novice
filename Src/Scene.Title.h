#pragma once

#include"Scene.h"

class TitleScene : public Scene {
public:
	virtual void Update() override;
	virtual void Draw() override;

	virtual void Initialize() override;

	virtual ~TitleScene() = default;
};