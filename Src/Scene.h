#pragma once

class Scene {
public:
	virtual void Update() = 0;
	virtual void Draw() = 0;

	virtual void Initialize() = 0;

	Scene() = default;
	virtual ~Scene() = default;
};