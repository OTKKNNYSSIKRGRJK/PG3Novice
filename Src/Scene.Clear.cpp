#include"Scene.Clear.h"

#include<Novice.h>

extern int NextSceneNo;

void ClearScene::Update() {
	if (Novice::CheckHitKey(DIK_Z)) {
		NextSceneNo = 0;
	}
}

void ClearScene::Draw() {
	Novice::ScreenPrintf(200, 200, "Clear");
	Novice::ScreenPrintf(200, 300, "Press Z key to continue");
}

void ClearScene::Initialize() {}