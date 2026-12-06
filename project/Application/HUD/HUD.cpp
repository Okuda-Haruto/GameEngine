#include "HUD.h"
#include "ModelHolder/ModelHolder.h"
#include "Entity/Player/Player.h"
#include "Operation/Operation.h"
#include <numbers>

#ifdef USE_IMGUI
#include <imgui.h>
#endif

constexpr float kFPS = 1.0f / 60.0f;

void HUD::Initialize(bool isTutorial, std::shared_ptr<Input> input, std::shared_ptr<Camera> hudCamera, std::shared_ptr<DirectionalLight> directionalLight, Player* player) {
	player_ = player;
	input_ = input;

	cylinder_ = std::make_unique<Object>();
	cylinder_->Initialize(ModelHolder::GetInstance()->GetModel(ModelIndex::Cylinder));
	cylinder_->SetCamera(hudCamera);
	cylinder_->SetDirectionalLight(directionalLight);
	cylinderTransform_.scale = { 1.0f, 1.0f, 1.0f };
	cylinderTransform_.rotate.x = std::numbers::pi_v<float> / 180 * 10;
	cylinderTransform_.rotate.y = std::numbers::pi_v<float> / 180 * -20;
	cylinderTransform_.translate = { -6.5f,-3.0f,10.0f };
	cylinder_->SetTransform(cylinderTransform_);

	hat_ = std::make_unique<Object>();
	hat_->Initialize(ModelHolder::GetInstance()->GetModel(ModelIndex::Hat));
	hat_->SetCamera(hudCamera);
	hat_->SetDirectionalLight(directionalLight);
	for (int i = 0; i < 5; i++) {
		hatTransform_[i].scale = {0.75f,0.75f,0.75f};
		hatTransform_[i].rotate.x = std::numbers::pi_v<float> / 180 * -25;
		hatTransform_[i].translate = kBaseHatTranslate + Vector3{i * hatTransform_[i].scale.x * 2, 0.0f, 0.0f};
		hatVelocity_[i] = {};
	}
	hat_->SetTransform(hatTransform_[0]);
	animationTime_ = 0.0f;

	sprite_[0] = std::make_unique<Sprite>();
	sprite_[0]->Initialize("resources/Sprite/LT.png");
	sprite_[0]->SetPosition(Vector2{ 1280 - 148 * 4,720 - 148 });
	sprite_[0]->SetSize(Vector2{ 128,128 });
	sprite_[1] = std::make_unique<Sprite>();
	sprite_[1]->Initialize("resources/Sprite/RT.png");
	sprite_[1]->SetPosition(Vector2{ 1280 - 148 * 3,720 - 148 });
	sprite_[1]->SetSize(Vector2{ 128,128 });
	sprite_[2] = std::make_unique<Sprite>();
	sprite_[2]->Initialize("resources/Sprite/B.png");
	sprite_[2]->SetPosition(Vector2{ 1280 - 148 * 2,720 - 148 });
	sprite_[2]->SetSize(Vector2{ 128,128 });
	sprite_[3] = std::make_unique<Sprite>();
	sprite_[3]->Initialize("resources/Sprite/Reload_UI.png");
	sprite_[3]->SetPosition(Vector2{ 1280 - 148,720 - 148 });
	sprite_[3]->SetSize(Vector2{ 128,128 });

	isTutorial_ = isTutorial;
	tutorialNum_ = 0;
	tutorialSprite_ = std::make_unique<Sprite>();
	tutorialSprite_->Initialize("resources/Sprite/tutorial.png");
	tutorialSprite_->SetAnchorPoint({ 0.5f,0.5f });
	tutorialSprite_->SetPosition(Vector2{ 1280 / 2,128 + 20 });
	tutorialSprite_->SetSize(Vector2{ 417 * 2,64 * 2 });
	tutorialSprite_->SetTextureSize({ 417,64 });
}

void HUD::Update() {
	Keyboard keyboard = input_->GetKeyboard();
	Pad pad = input_->GetPad();

	if (animationTime_ < kMaxAnimationTime) {
		animationTime_ += kFPS;
		if (animationTime_ > kMaxAnimationTime) {
			animationTime_ -= kMaxAnimationTime;
		}
	}

	for (int i = 0; i <= 3; i++) {
		sprite_[i]->Update();
	}
	tutorialSprite_->Update();

	int32_t hp = player_->GetHP();
	for (int i = 0; i < 5; ++i) {
		if (hp > i) {
			hatTransform_[i].rotate.z = std::numbers::pi_v<float> / 180 * (-15 + 15 * cosf(std::numbers::pi_v<float> *2 * (animationTime_ / kMaxAnimationTime)));
			hatTransform_[i].translate = kBaseHatTranslate;
			hatTransform_[i].translate.x += i * hatTransform_[i].scale.x * 2;
			hatVelocity_[i] = {};
		} else {
			if (hatTransform_[i].translate.y > -10) {
				if (Length(hatVelocity_[i]) <= 0.0f) {
					hatVelocity_[i] = { -0.2f,0.2f,0.0f };
				} else {
					hatVelocity_[i].y -= 0.02f;
				}
				hatTransform_[i].translate += hatVelocity_[i];
				hatTransform_[i].rotate.z += std::numbers::pi_v<float> / 180 * 20;
			}
		}
		hat_->SetTransform(hatTransform_[i]);
	}
	SRT cylinderTransform = cylinderTransform_;
	if (player_->GetShotCoolTimeRate() >= 1.0f) {
		cylinderTransform.rotate = Vector3{ 0,0,std::numbers::pi_v<float> / 3 * player_->GetRemainingRounds() };
		cylinder_->SetTransform(cylinderTransform);
	} else if (player_->GetShotCoolTimeRate() >= 0.75f) {
		cylinderTransform.rotate = Vector3{ 0,0,std::numbers::pi_v<float> + std::numbers::pi_v<float> / 3 * (float(player_->GetRemainingRounds() + 1) - player_->GetShotCoolTimeRate() * 4) };
		cylinder_->SetTransform(cylinderTransform);
	} else {
		cylinderTransform.rotate = Vector3{ 0,0,std::numbers::pi_v<float> / 3 * (player_->GetRemainingRounds() + 1) };
		cylinder_->SetTransform(cylinderTransform);
	}

	if (isTutorial_) {
		switch (tutorialNum_)
		{
		case 0:
			if (pad.Button[PAD_BUTTON_RT].trigger || keyboard.keys[DIK_Z].trigger || keyboard.keys[DIK_X].trigger) {
				tutorialNum_++;
			}
			break;
		case 1:
			if (pad.Button[PAD_BUTTON_B].trigger || keyboard.keys[DIK_C].trigger) {
				tutorialNum_++;
			}
			break;
		case 2:
			if (pad.Button[PAD_BUTTON_LT].trigger || keyboard.keys[DIK_LSHIFT].trigger || keyboard.keys[DIK_RSHIFT].trigger) {
				tutorialNum_++;
			}
			break;
		default:
			break;
		}
		tutorialSprite_->SetTextureLeftTop({ 0.0f,64.0f * tutorialNum_ });
	}

#ifdef USE_IMGUI

	ImGui::Begin("シリンダー");
	ImGui::DragFloat3("scale", &cylinderTransform_.scale.x, 0.1f);
	static Vector3 cylinderRotate = cylinderTransform_.rotate * std::numbers::pi_v<float>;
	ImGui::DragFloat3("rotate", &cylinderRotate.x, 1.0f, -180.0f, 180.0f);
	ImGui::DragFloat3("translate", &cylinderTransform_.translate.x, 0.1f);
	ImGui::End();

#endif 
}

void HUD::Draw() {
	//シリンダー
	int32_t remainingRounds = player_->GetRemainingRounds();
	std::vector<Parts> parts = cylinder_->GetParts();
	for (int32_t i = 1; i <= 6; i++) {
		if (remainingRounds >= i) {
			parts[i].material->color = { 1.0f,1.0f,1.0f,1.0f };
		} else {
			parts[i].material->color = { 1.0f,1.0f,1.0f,0.0f };
		}
		cylinder_->SetParts(parts[i], i);
	}
	cylinder_->Draw3D();

	//体力(ハット)
	for (int32_t i = 0; i < 5; ++i) {
		hat_->SetTransform(hatTransform_[i]);
		hat_->Draw3D();
	}

	//操作説明
	for (auto& sprite : sprite_) {
		sprite->Draw2D();
	}
	//チュートリアル
	if (isTutorial_) {
		tutorialSprite_->Draw2D();
	}

}