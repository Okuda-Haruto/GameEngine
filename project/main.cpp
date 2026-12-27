#include "GameEngine.h"
#include "SampleScene/SampleScene.h"
#include "GameManager.h"
#include <iostream>
#include <fstream>
#include <nlohmann/json.hpp>

#include "Option/Option.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
	//ゲームエンジン
	GameEngine::Initialize(L"LE3A_03_オクダ_ハルト_GunKid", 1280, 720);

	TextureManager::GetInstance()->MakeRenderTexture("render");
	TextureManager::GetInstance()->MakeRenderTexture("Outline");
	TextureManager::GetInstance()->MakeRenderTexture("HUDOutline");
	TextureManager::GetInstance()->MakeRenderTexture("ColorChange");
	TextureManager::GetInstance()->MakeRenderTexture("BoxFilter");
	TextureManager::GetInstance()->MakeRenderTexture("Vignette");
	TextureManager::GetInstance()->MakeRenderTexture("RadialBlur");
	TextureManager::GetInstance()->MakeRenderTexture("Dissolve");

	TextureManager::GetInstance()->LoadTexture("resources/DebugResources/noise0.png");

	ModelManager::GetInstance()->LoadModel("resources/DebugResources/Human", "Template.gltf");

	//std::unique_ptr<SampleScene> gameManager = std::make_unique<SampleScene>();
	std::unique_ptr<GameManager> gameManager = std::make_unique<GameManager>();

	gameManager->Initialize();

	Option::GetInstance()->Initialize("resources/Option/Option.json");

#ifdef DEBUG
	//SceneManager::GetInstance()->ChangeScene("StageEditor");
#endif // DEBUG

	//ウィンドウの×ボタンが押されるまでループ
	while (GameEngine::WindowState()) {
		if (GameEngine::StartFlame()) {

			//
			//	更新処理
			//

			gameManager->Update();

			//
			//	描画処理
			//

			GameEngine::PreDraw();

			gameManager->Draw();

			GameEngine::PostDraw();

		}
	}

	gameManager.reset();
	GameEngine::Finalize();
	
	return 0;
}