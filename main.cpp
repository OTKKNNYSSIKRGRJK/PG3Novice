#include <Novice.h>

#include<string>

#include"Src/Scene.h"
#include"Src/Scene.Title.h"
#include"Src/Scene.Stage.h"
#include"Src/Scene.Clear.h"

#include<memory>

constexpr std::string_view kWindowTitle = "PG3";

int CurrentSceneNo = 0;
extern int NextSceneNo = 0;

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle.data(), 1280, 720);

	// キー入力結果を受け取る箱
	char keys[256] = {0};
	char preKeys[256] = {0};

	std::unique_ptr<Scene> scene{ nullptr };
	scene.reset(new TitleScene{});
	scene->Initialize();

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		if (CurrentSceneNo != NextSceneNo) {
			if (NextSceneNo == 0) {
				scene.reset(new TitleScene{});
				scene->Initialize();
			}
			else if (NextSceneNo == 1) {
				scene.reset(new StageScene{});
				scene->Initialize();
			}
			else if (NextSceneNo == 2) {
				scene.reset(new ClearScene{});
				scene->Initialize();
			}

			CurrentSceneNo = NextSceneNo;
		}

		///
		/// ↓更新処理ここから
		///

		scene->Update();

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		scene->Draw();

		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}
