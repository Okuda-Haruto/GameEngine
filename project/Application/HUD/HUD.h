#pragma once
#include "Object/Object.h"
#include "Sprite/Sprite.h"
#include "Input/Input.h"

class Player;

class HUD {
private:
	//装弾数
	std::unique_ptr<Object> cylinder_;
	SRT cylinderTransform_;
	//体力
	std::unique_ptr<Object> hat_;
	std::array<SRT,5> hatTransform_;
	std::array<Vector3, 5> hatVelocity_;
	//ハット用アニメーション時間
	const float kMaxAnimationTime = 2.0f;
	float animationTime_ = 0.0f;
	const Vector3 kBaseHatTranslate = { -7.5f,3.5f,10.0f };

	//操作説明
	std::array<std::unique_ptr<Sprite>, 4> sprite_;

	//チュートリアル
	std::unique_ptr<Sprite> tutorialSprite_;
	int tutorialNum_;
	bool isTutorial_;

	//HUD用カメラ
	std::unique_ptr<Camera> camera_;

	std::shared_ptr<Input> input_;

	Player* player_;
public:

	void Initialize(bool isTutorial, std::shared_ptr<Input> input, std::shared_ptr<Camera> hudCamera, std::shared_ptr<DirectionalLight> directionalLight, Player* player);

	void Update();

	void Draw();

	void EndTutorial() { isTutorial_ = false; }
};