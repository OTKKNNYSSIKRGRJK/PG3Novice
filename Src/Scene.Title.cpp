#include"Scene.Title.h"

#include<Novice.h>

extern int NextSceneNo;

void TitleScene::Update() {
	if (Novice::CheckHitKey(DIK_RETURN)) {
		NextSceneNo = 1;
	}
}

void TitleScene::Draw() {
	Novice::ScreenPrintf(200, 200, "Title Scene");
	Novice::ScreenPrintf(200, 300, "Press enter key to continue");
}

void TitleScene::Initialize() {}