#include "Stage.h"
#include "AudioHolder/AudioHolder.h"
#include "Math/Collision.h"
#include "GameEngine.h"
#include <numbers>
#include "Easing.h"
#include "PushOut/PushOut.h"

constexpr float kFPS = 1.0f / 60.0f;

Stage::~Stage() {
	bullets_.clear();

#ifdef USE_IMGUI
	backGround_->SaveBackGround("resources/CSV/BackGround.csv");
#endif
}

void Stage::Initialize(bool isTutorial, StageData stageData, std::shared_ptr<Input> input) {
	input_ = input;

	BreakObject::SetStage(this);

	//メインカメラ
	gameCamera_ = std::make_unique<GameCamera>();
	gameCamera_->Initialize(input_);
	gameCamera_->ChangeCamera(std::make_unique<LockOnCamera>(), 0.0f);
	Bullet::SetCamera(gameCamera_->GetCamera());
	BreakObject::SetGameCamera(gameCamera_);
	Item::SetCamera(gameCamera_->GetCamera());

	//HUD用カメラ
	hudCamera_ = std::make_shared<Camera>();
	hudCamera_->Initialize(GameEngine::GetDirectXCommon());

	//ロックオン照準
	target_ = std::make_unique<Target>();
	target_->Initialize(gameCamera_);

	directionalLight_ = std::make_unique<DirectionalLight>();
	directionalLight_->Initialize(GameEngine::GetDirectXCommon());
	directionalLightElement_.color = Vector4{ 1.0f,1.0f,1.0f,1.0f };
	directionalLightElement_.direction = Normalize(Vector3{ 0.0f,-1.0f,1.0f });
	directionalLightElement_.intensity = 1.0f;
	directionalLight_->SetDirectionalLightElement(directionalLightElement_);
	Bullet::SetDirectionalLight(directionalLight_);
	BreakObject::SetDirectionalLight(directionalLight_);
	Item::SetDirectionalLight(directionalLight_);

	pointLight_ = std::make_unique<PointLight>();
	pointLight_->Initialize(GameEngine::GetDirectXCommon());
	pointLightElement_.color = Vector4{ 1.0f,0.8f,0.6f,1.0f };
	pointLightElement_.intensity = 0.0f;
	pointLightElement_.radius = 4.0f;
	pointLightElement_.position = {};
	pointLightElement_.decay = 1.0f;
	pointLight_->SetPointLightElement(pointLightElement_);
	Bullet::SetPointLight(pointLight_);
	BreakObject::SetPointLight(pointLight_);
	Item::SetPointLight(pointLight_);

	ParticleManager::GetInstance()->CreateParticleGroup("Particle_Sandstorm", "resources/Particle/sand.png");
	particle_ = std::make_unique<ParticleEmitter>("Particle_Sandstorm");

	Emitter emitter;
	emitter.count = 2;
	emitter.lifeTime = 3.0f;
	emitter.frequency = 0.1f;
	emitter.frequencyTime = 0.0f;
	emitter.spawnRange.min = { -5.0f,-0.5f,-50.0f };
	emitter.spawnRange.max = { 5.0f,0.5f,50.0f };
	emitter.angleBase = { -1.0f,0.0f,0.0f };
	emitter.angleRange = { 0.0f,0.0f,0.1f };	//方向範囲
	emitter.speedBase = 0.7f;	//基礎速度
	emitter.speedRange = 0.4f;	//速度範囲
	emitter.beforeColor = { 1.0f,1.0f,1.0f,1.0f };
	emitter.afterColor = { 1.0f,1.0f,1.0f,0.0f };
	emitter.rotateVelocity = 0.0f;
	emitter.rotateRate = std::numbers::pi_v<float>;
	particle_->SetEmitter(emitter);
	SRT emitterTransform{};
	emitterTransform.scale = { 10.0f, 10.0f, 10.0f };
	emitterTransform.rotate = { 0, 0, 0 };
	emitterTransform.translate = { 50.0f, 0.0f, 0.0f };
	particle_->SetTransform(emitterTransform);

	ParticleManager::GetInstance()->CreateParticleGroup("Particle_Shot", "resources/Particle/particle.png");
	particle_2_ = std::make_unique<ParticleEmitter>("Particle_Shot");

	Emitter emitter_2;
	emitter_2.count = 16;
	emitter_2.lifeTime = 0.5f;
	emitter_2.frequency = 0.0f;
	emitter_2.frequencyTime = 0.0f;
	emitter_2.spawnRange.min = { 0.0f,0.0f,0.0f };
	emitter_2.spawnRange.max = { 0.0f,0.0f,0.0f };
	emitter_2.angleBase = { 0.0f,0.0f,1.0f };
	emitter_2.angleRange = { 0.1f,0.1f,0.1f };	//方向範囲
	emitter_2.speedBase = 0.1f;	//基礎速度
	emitter_2.speedRange = 0.05f;	//速度範囲
	emitter_2.beforeColor = { 240.0f / 256.0f,240.0f / 256.0f,240.0f / 256.0f,1.0f };
	emitter_2.afterColor = { 40.0f / 256.0f, 40.0f / 256.0f, 40.0f / 256.0f,0.0f };
	particle_2_->SetEmitter(emitter_2);
	SRT emitterTransform_2{};
	emitterTransform_2.scale = { 1.0f,1.0f,1.0f };
	emitterTransform_2.rotate = { 0.0f,0.0f,0.0f };
	emitterTransform_2.translate = { 0.0f,0.0f,0.0f };
	particle_2_->SetTransform(emitterTransform_2);

	//パーティクル
	ParticleManager::GetInstance()->CreateParticleGroup("Particle_PlayerDamage", "resources/Particle/particle.png");
	particle_3_ = std::make_unique<ParticleEmitter>("Particle_PlayerDamage");

	Emitter emitter_3;
	emitter_3.count = 16;
	emitter_3.lifeTime = 0.5f;
	emitter_3.frequency = 0.0f;
	emitter_3.frequencyTime = 0.0f;
	emitter_3.spawnRange.min = { 0.0f,0.0f,0.0f };
	emitter_3.spawnRange.max = { 0.0f,0.0f,0.0f };
	emitter_3.angleBase = { 0.0f,0.0f,0.0f };
	emitter_3.angleRange = { 1.0f,1.0f,1.0f };	//方向範囲
	emitter_3.speedBase = 0.5f;	//基礎速度
	emitter_3.speedRange = 0.2f;	//速度範囲
	emitter_3.beforeColor = { 1.0f,1.0f,0.6f,1.0f };
	emitter_3.afterColor = { 0.6f,0.2f,0.2f,0.0f };
	emitter_3.rotateVelocity = 0.0f;
	emitter_3.rotateRate = std::numbers::pi_v<float>;
	particle_3_->SetEmitter(emitter_3);
	SRT emitterTransform_3{};
	emitterTransform_3.scale = { 2.0f,0.1f,0.1f };
	emitterTransform_3.rotate = { 0.0f,0.0f,0.0f };
	emitterTransform_3.translate = { 0.0f,0.0f,0.0f };
	particle_3_->SetTransform(emitterTransform_3);

	//パーティクル
	ParticleManager::GetInstance()->CreateParticleGroup("Particle_Move", "resources/Particle/sand.png");
	particle_4_ = std::make_unique<ParticleEmitter>("Particle_Move");

	Emitter emitter_4;
	emitter_4.count = 1;
	emitter_4.lifeTime = 0.2f;
	emitter_4.frequency = 0.0f;
	emitter_4.frequencyTime = 0.0f;
	emitter_4.spawnRange.min = { 0.0f,0.0f,0.0f };
	emitter_4.spawnRange.max = { 0.0f,0.0f,0.0f };
	emitter_4.angleBase = { 0.0f,0.0f,1.0f };
	emitter_4.angleRange = { 0.2f,0.2f,0.2f };	//方向範囲
	emitter_4.speedBase = 0.2f;	//基礎速度
	emitter_4.speedRange = 0.1f;	//速度範囲
	emitter_4.beforeColor = { 1.0f,1.0f,1.0f,1.0f };
	emitter_4.afterColor = { 1.0f,1.0f,1.0f,0.0f };
	particle_4_->SetEmitter(emitter_4);
	SRT emitterTransform_4{};
	emitterTransform_4.scale = { 3.0f,3.0f,3.0f };
	emitterTransform_4.rotate = { 0.0f,0.0f,0.0f };
	emitterTransform_4.translate = { 0.0f,0.0f,0.0f };
	particle_4_->SetTransform(emitterTransform_4);

	//パーティクル
	ParticleManager::GetInstance()->CreateParticleGroup("Particle_BossDamage", "resources/Particle/particle.png");
	particle_5_ = std::make_unique<ParticleEmitter>("Particle_BossDamage");

	Emitter emitter_5;
	emitter_5.count = 16;
	emitter_5.lifeTime = 0.5f;
	emitter_5.frequency = 0.0f;
	emitter_5.frequencyTime = 0.0f;
	emitter_5.spawnRange.min = { 0.0f,0.0f,0.0f };
	emitter_5.spawnRange.max = { 0.0f,0.0f,0.0f };
	emitter_5.angleBase = { 0.0f,0.0f,0.0f };
	emitter_5.angleRange = { 1.0f,1.0f,1.0f };	//方向範囲
	emitter_5.speedBase = 0.5f;	//基礎速度
	emitter_5.speedRange = 0.2f;	//速度範囲
	emitter_5.beforeColor = { 1.0f,1.0f,0.6f,1.0f };
	emitter_5.afterColor = { 0.6f,0.2f,0.2f,0.0f };
	emitter_5.rotateVelocity = 0.0f;
	emitter_5.rotateRate = std::numbers::pi_v<float>;
	particle_5_->SetEmitter(emitter_5);
	SRT emitterTransform_5{};
	emitterTransform_5.scale = { 2.0f,0.1f,0.1f };
	emitterTransform_5.rotate = { 0.0f,0.0f,0.0f };
	emitterTransform_5.translate = { 0.0f,0.0f,0.0f };
	particle_5_->SetTransform(emitterTransform_5);

	//パーティクル
	ParticleManager::GetInstance()->CreateParticleGroup("Particle_PlayerHeal", "resources/Particle/particle.png");
	particle_6_ = std::make_unique<ParticleEmitter>("Particle_PlayerHeal");

	Emitter emitter_6;
	emitter_6.count = 16;
	emitter_6.lifeTime = 0.25f;
	emitter_6.frequency = 0.0f;
	emitter_6.frequencyTime = 0.0f;
	emitter_6.spawnRange.min = { -1.0f,-0.1f,-1.0f };
	emitter_6.spawnRange.max = { 1.0f,0.1f,1.0f };
	emitter_6.angleBase = { 0.0f,1.0f,0.0f };
	emitter_6.angleRange = { 0.0f,0.0f,0.0f };	//方向範囲
	emitter_6.speedBase = 0.4f;	//基礎速度
	emitter_6.speedRange = 0.1f;	//速度範囲
	emitter_6.beforeColor = { 0.4f,1.0f,0.4f,1.0f };
	emitter_6.afterColor = { 0.4f,1.0f,0.4f,0.0f };
	emitter_6.rotateVelocity = 0.0f;
	emitter_6.rotateRate = std::numbers::pi_v<float>;
	particle_6_->SetEmitter(emitter_6);
	SRT emitterTransform_6{};
	emitterTransform_6.scale = { 2.0f,0.1f,0.1f };
	emitterTransform_6.rotate = { 0.0f,0.0f,0.0f };
	emitterTransform_6.translate = { 0.0f,0.0f,0.0f };
	particle_6_->SetTransform(emitterTransform_6);

	//背景
	backGround_ = std::make_unique<BackGround>();
	backGround_->Initialize("resources/CSV/BackGround.csv",gameCamera_,directionalLight_,pointLight_);

	//プレイヤー
	player_ = std::make_unique<Player>();
	player_->Initialize(this, gameCamera_, input_, stageData.playerStartTransform);
	gameCamera_->SetObserverTransform(player_->GetTransform());
	player_->SetCameraTransform(gameCamera_->GetTransform());
	player_->SetCamera(gameCamera_->GetCamera());
	player_->SetDirectionalLight(directionalLight_);
	player_->SetPointLight(pointLight_);

	//ボス
	boss_ = std::make_unique<Boss>();
	boss_->Initialize(stageData.bossData.filePath, this, gameCamera_, player_.get(), stageData.bossData.startTransform);
	boss_->SetCamera(gameCamera_->GetCamera());
	boss_->SetDirectionalLight(directionalLight_);
	boss_->SetPointLight(pointLight_);

	//接触可能オブジェクト
	for (auto& object : stageData.colliderObjects) {
		std::unique_ptr<ColliderObject> colliderObject = std::make_unique<ColliderObject>();
		colliderObject->Initialize(ModelManager::GetInstance()->GetModel(object.directoryPath, object.fileName), directionalLight_, gameCamera_.get(), object.startTransform);
		colliderObjects_.push_back(move(colliderObject));
	}

	//破壊可能オブジェクト
	for (auto& object : stageData.breakObjects) {
		std::unique_ptr<BreakObject> breakObject = std::make_unique<BreakObject>();
		std::unique_ptr<Event_AddItem> addItem = std::make_unique<Event_AddItem>();
		addItem->Initialize(this);
		breakObject->Initialize(object.startTransform, 2, ModelManager::GetInstance()->GetModel(object.directoryPath, object.fileName), move(addItem));
		breakObjects_.push_back(move(breakObject));
	}
	voxelEffect_ = std::make_unique<VoxelEffect>();
	voxelEffect_->Initialize(ModelManager::GetInstance()->GetModel("resources/Object", "Box.obj"), gameCamera_->GetCamera(), directionalLight_, pointLight_);

	//情報表示
	hud_ = std::make_unique<HUD>();
	hud_->Initialize(true, input, hudCamera_, directionalLight_, player_.get());

	ring_ = std::make_unique<PrimitiveRing>();
	ring_->Initialize(TextureManager::GetInstance()->GetSrvIndex("resources/Particle/gradationLine.png"), gameCamera_->GetCamera(), GameEngine::GetDirectXCommon());
	ringTransform_ = {};
	ringTransform_.scale = { 4,4,4 };
	ringMaterial_.color = { 1.0f,1.0f,1.0f,0.0f };
	ringMaterial_.uvTransform = MakeTranslateMatrix({ 1.0f,1.0f,1.0f });

	cylinder_ = std::make_unique<PrimitiveCylinder>();
	cylinder_->Initialize(TextureManager::GetInstance()->GetSrvIndex("resources/DebugResources/gradationLine.png"), gameCamera_->GetCamera(), GameEngine::GetDirectXCommon());
	cylinderTime_ = kMaxCylinderTime_;

	menu_ = std::make_unique<Menu>();
	menu_->Initialize(input, this);

	isTutorial_ = isTutorial;
	tutorialNum_ = 0;
}

void Stage::Update() {
	Keyboard keyboard = input_->GetKeyboard();
	Pad pad = input_->GetPad();

	backGround_->Update();
	hud_->Update();

	gameCamera_->Update();

	if (menu_->IsEnd()) {
		if (keyboard.keys[DIK_ESCAPE].trigger ||
			(pad.isConnected && pad.Button[PAD_BUTTON_START].trigger)) {
			menu_->Open();
		}

		target_->Update();

		voxelEffect_->Update();

		if (!boss_->IsStartAnimation()) {
			if (!debugCamera_) {
				player_->Update();
			}

			if (Option::GetInstance()->GetOptionContents().isChangeCameraButtonHold) {
				if ((keyboard.keys[DIK_LSHIFT].hold || keyboard.keys[DIK_RSHIFT].hold) ||
					(pad.isConnected && pad.Button[PAD_BUTTON_LT].hold)) {
					if (Option::GetInstance()->GetOptionContents().mainCameraType == GameCamera::CameraType::WideViewCamera) {
						gameCamera_->ChangeCamera(std::make_unique<LockOnCamera>(), 0.1f);
					} else {
						gameCamera_->ChangeCamera(std::make_unique<WideViewCamera>(), 0.1f);
					}
				}
				if ((keyboard.keys[DIK_LSHIFT].idle && keyboard.keys[DIK_RSHIFT].idle) &&
					!(pad.isConnected && pad.Button[PAD_BUTTON_LT].hold)) {
					if (Option::GetInstance()->GetOptionContents().mainCameraType == GameCamera::CameraType::WideViewCamera) {
						gameCamera_->ChangeCamera(std::make_unique<WideViewCamera>(), 0.1f);
					} else {
						gameCamera_->ChangeCamera(std::make_unique<LockOnCamera>(), 0.1f);
					}
				}
			} else {
				if ((keyboard.keys[DIK_LSHIFT].trigger || keyboard.keys[DIK_RSHIFT].trigger) ||
					(pad.isConnected && pad.Button[PAD_BUTTON_LT].trigger)) {
					if (isCameraChange_) {
						if (Option::GetInstance()->GetOptionContents().mainCameraType == GameCamera::CameraType::WideViewCamera) {
							gameCamera_->ChangeCamera(std::make_unique<LockOnCamera>(), 0.1f);
							isCameraChange_ = 1 - isCameraChange_;
						} else {
							gameCamera_->ChangeCamera(std::make_unique<WideViewCamera>(), 0.1f);
							isCameraChange_ = 1 - isCameraChange_;
						}
					} else {
						if (Option::GetInstance()->GetOptionContents().mainCameraType == GameCamera::CameraType::WideViewCamera) {
							gameCamera_->ChangeCamera(std::make_unique<WideViewCamera>(), 0.1f);
							isCameraChange_ = 1 - isCameraChange_;
						} else {
							gameCamera_->ChangeCamera(std::make_unique<LockOnCamera>(), 0.1f);
							isCameraChange_ = 1 - isCameraChange_;
						}
					}
				}
			}
		}

		if (!isClear_) {

			if (boss_->IsDead()) {
				isClear_ = true;
				ChangeScene("Clear");
			}
			if (player_->IsDead()) {
				isClear_ = false;
				ChangeScene("GameOver");
			}


			if (pointLightElement_.intensity > 0.0f) {
				pointLightElement_.intensity -= 0.05f;
				if (pointLightElement_.intensity < 0.0f)pointLightElement_.intensity = 0.0f;
				Matrix4x4 rotateMatrix = MakeRotateYMatrix(player_->GetTransform()->rotate.y);
				pointLightElement_.position = player_->GetTransform()->translate + rotateMatrix * Vector3(0.0f, 0.0f, 1.0f);
				pointLight_->SetPointLightElement(pointLightElement_);
			}

			for (auto& bullet : bullets_) {
				bullet->Update();
			}
			for (auto& shockWave : shockWaves_) {
				shockWave->Update();
			}
			for (auto& object : breakObjects_) {
				object->Update();
			}
			for (auto& object : colliderObjects_) {
				object->Update();
			}
			for (auto& item : items_) {
				item->Update();
			}

			if (!isTutorial_) {
				if (!debugCamera_) {
					boss_->Update();

					voxelEffect_->Collision(boss_->GetColliders());
				}
			}

			Collision();

			std::erase_if(bullets_, [](const auto& bullet) {
				return bullet->IsDead();
				});
			std::erase_if(shockWaves_, [](const auto& shockWave) {
				return shockWave->IsDead();
				});
			std::erase_if(breakObjects_, [](const auto& object) {
				return object->IsDead();
				});
			std::erase_if(items_, [](const auto& item) {
				return item->IsDead();
				});
		}

		particle_->Update();
		particle_2_->Update();
		particle_3_->Update();
		particle_4_->Update();
		particle_5_->Update();
		particle_6_->Update();

		ringTransform_.translate = boss_->GetTransform().translate + Vector3{ 0,0,1 } * MakeRotateYMatrix(boss_->GetTransform().rotate.y);
		if (ringMaterial_.color.w > 0.0f) {
			ringMaterial_.color.w -= kFPS * 2.0f;
			if (ringMaterial_.color.w < 0.0f) {
				ringMaterial_.color.w = 0.0f;
			}
		}

		if (cylinderTime_ < kMaxCylinderTime_) {
			cylinderTime_ += kFPS;
			if (cylinderTime_ > kMaxCylinderTime_) {
				cylinderTime_ = kMaxCylinderTime_;
			}
		}

		cylinderTransform_.scale = Easing::EaseOut(kCylinderStartScale, kCylinderEndScale, cylinderTime_ / kMaxCylinderTime_);
		cylinderMaterial_.color.w = Easing::EaseOut(0.0f, 1.0f, cylinderTime_ / kMaxCylinderTime_);
		cylinderMaterial_.uvTransform = MakeTranslateMatrix({ Easing::EaseOut(0.0f,1.0f,cylinderTime_ / kMaxCylinderTime_),0.0f,0.0f });

		gameCamera_->SetSepiaTone(player_->GetInvincibleTimeRate());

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
		}

		if (isTutorial_ &&
			((pad.Button[PAD_BUTTON_RT].hold && pad.Button[PAD_BUTTON_B].hold) ||
				((keyboard.keys[DIK_Z].trigger || keyboard.keys[DIK_X].trigger) && keyboard.keys[DIK_C].trigger)) &&
			tutorialNum_ >= 3) {

			isTutorial_ = false;

			gameCamera_->SetTargetSphere(boss_->GetTrackingSphere());

			cylinderTransform_ = boss_->GetTransform();
			cylinderTransform_.translate.y = 0.0f;
			cylinderTransform_.scale = { 1.5f,3.0f,1.5f };
			cylinderMaterial_.color = { 1.0f,1.0f,1.0f,1.0f };
			cylinderMaterial_.uvTransform = MakeIdentity4x4();
			cylinderTime_ = 0.0f;

			hud_->EndTutorial();
		}
	} else {
		menu_->Update();
	}
}

void Stage::Draw() {

	player_->Draw();

	if (!isTutorial_) {
		boss_->Draw();
	}

	for (auto& bullet : bullets_) {
		bullet->Draw();
	}

	backGround_->Draw();

	for (auto& object : breakObjects_) {
		object->Draw();
	}

	for (auto& object : colliderObjects_) {
		object->Draw();
	}

	for (auto& item : items_) {
		item->Draw();
	}

	ring_->DrawBillBoard(ringTransform_, ringMaterial_);

	for (auto& shockWave : shockWaves_) {
		shockWave->Draw();
	}
	if(cylinderTime_ < kMaxCylinderTime_) {
		cylinder_->Draw(cylinderTransform_, cylinderMaterial_);
	}

	voxelEffect_->Draw();

	particle_->Draw();
	particle_2_->Draw();
	particle_3_->Draw();
	particle_4_->Draw();
	particle_5_->Draw();
	particle_6_->Draw();
}

void Stage::DrawHUD() {

	target_->Draw();

	hud_->Draw();

	if (!menu_->IsEnd()) {
		menu_->Draw();
	}

}

void Stage::Collision() {
	std::list<const Colliders*> colliders;
	colliders.push_back(player_.get()->GetColliders());
	if (!isTutorial_) {
		colliders.push_back(boss_.get()->GetColliders());
	}
	for (auto& bullet : bullets_) {
		colliders.push_back(bullet.get()->GetColliders());
	}
	for (auto& shockWave : shockWaves_) {
		colliders.push_back(shockWave.get()->GetColliders());
	}
	for (auto& object : breakObjects_) {
		colliders.push_back(object.get()->GetColliders());
	}
	for (auto& item : items_) {
		colliders.push_back(item.get()->GetColliders());
	}

	//障害物コライダー
	std::vector<OBBCollider> obbCollider;
	for (auto& colliderObject_ : colliderObjects_) {
		std::vector<OBBCollider> colliders = colliderObject_->GetCollider().lock()->GetOBBColliders();
		for (auto& collider : colliders) {
			obbCollider.push_back(collider);
		}
	}

	for (std::list<const Colliders*>::iterator iteratorA = colliders.begin();
		iteratorA != colliders.end(); iteratorA++) {

		//球接触判定
		std::vector<SphereCollider> sphereColliderA = (*iteratorA)->GetSphereColliders();

		for (std::list<const Colliders*>::iterator iteratorB = iteratorA;
			iteratorB != colliders.end(); iteratorB++) {

			if (iteratorA == iteratorB)continue;

			//球接触判定
			std::vector<SphereCollider> sphereColliderB = (*iteratorB)->GetSphereColliders();

			if (sphereColliderA.size() > 0 && sphereColliderB.size() > 0) {
				for (int a = 0; a < sphereColliderA.size(); a++) {
					for (int b = 0; b < sphereColliderB.size(); b++) {

						//同一のグループに属するなら抜ける
						if (sphereColliderA[a].sourceId & 0b01 && sphereColliderB[b].targetId & 0b01 ||
							sphereColliderA[a].sourceId & 0b10 && sphereColliderB[b].targetId & 0b10 ||
							sphereColliderA[a].sourceId & 0b00 && sphereColliderB[b].targetId & 0b00) {
							continue;
						}

						//対立するグループに属する
						if (sphereColliderA[a].sourceId & 0b01 && sphereColliderB[b].targetId & 0b10 ||
							sphereColliderA[a].sourceId & 0b10 && sphereColliderB[b].targetId & 0b01) {
							//どちらかが無敵時間なら抜ける
							if ((*iteratorA)->GetIsIncibleTime() || (*iteratorB)->GetIsIncibleTime()) {
								continue;
							}
						}

						if (IsCollision(sphereColliderA[a].colliderSphere, sphereColliderB[b].colliderSphere)) {
							(*iteratorA)->IsCollision(sphereColliderB[b].sourceId);
							(*iteratorB)->IsCollision(sphereColliderA[a].sourceId);
						}


					}
				}
			}
		}


		for (int a = 0; a < sphereColliderA.size(); a++) {
			for (int i = 0; i < obbCollider.size(); i++) {
				if (IsCollision(obbCollider[i].colliderOBB, (sphereColliderA[a].colliderSphere))) {
					(*iteratorA)->IsCollision(obbCollider[i].sourceId);
				}
			}

		}
	}
}

bool Stage::BossObstructed(const Capsule& capsule) {
	std::list<const Colliders*> colliders;

	//今回は障害物だけで判定
	for (auto& object : breakObjects_) {
		colliders.push_back(object.get()->GetColliders());
	}

	//障害物コライダー
	std::vector<OBBCollider> obbCollider;
	for (auto& colliderObject_ : colliderObjects_) {
		std::vector<OBBCollider> colliders = colliderObject_->GetCollider().lock()->GetOBBColliders();
		for (auto& collider : colliders) {
			obbCollider.push_back(collider);
		}
	}

	for (std::list<const Colliders*>::iterator iteratorA = colliders.begin();
		iteratorA != colliders.end(); iteratorA++) {

		//球接触判定
		std::vector<SphereCollider> sphereColliderA = (*iteratorA)->GetSphereColliders();


		if (sphereColliderA.size() > 0) {
			for (int a = 0; a < sphereColliderA.size(); a++) {

				if (IsCollision(capsule, sphereColliderA[a].colliderSphere)) {
					return true;
				}
			}
		}


		for (int a = 0; a < sphereColliderA.size(); a++) {
			for (int i = 0; i < obbCollider.size(); i++) {
				if (IsCollision(capsule, obbCollider[i].colliderOBB)) {
					return true;
				}
			}

		}
	}
	return false;
}

Vector3 Stage::MoveWithCollision(SphereCollider& collider, Vector3 velocity) {
	std::list<const Colliders*> colliders;
	colliders.push_back(player_.get()->GetColliders());
	if (!isTutorial_) {
		colliders.push_back(boss_.get()->GetColliders());
	}
	for (auto& bullet : bullets_) {
		colliders.push_back(bullet.get()->GetColliders());
	}
	for (auto& object : breakObjects_) {
		colliders.push_back(object.get()->GetColliders());
	}

	//障害物コライダー
	std::vector<OBBCollider> obbCollider;
	for (auto& colliderObject_ : colliderObjects_) {
		std::vector<OBBCollider> colliders = colliderObject_->GetCollider().lock()->GetOBBColliders();
		for (auto& collider : colliders) {
			obbCollider.push_back(collider);
		}
	}

	for (std::list<const Colliders*>::iterator iteratorA = colliders.begin();
		iteratorA != colliders.end(); iteratorA++) {

		//接触判定
		std::vector<OBBCollider> obbColliderA = (*iteratorA)->GetOBBColliders();

		if (obbColliderA.size() > 0) {
			for (int a = 0; a < obbColliderA.size(); a++) {

				if (IsCollision(obbColliderA[a].colliderOBB, collider.colliderSphere)) {
					return PushOut(collider.colliderSphere, velocity, obbColliderA[a].colliderOBB);
				}
			}
		}

		for (int i = 0; i < obbCollider.size(); i++) {
			if (IsCollision(obbCollider[i].colliderOBB, collider.colliderSphere)) {
				return PushOut(collider.colliderSphere, velocity, obbCollider[i].colliderOBB);
			}
		}
	}

	return velocity;
}

void Stage::AddBullet(SRT transform, float speed, int32_t HP, CollisionID id, Bullet::BulletMove bulletMove, std::weak_ptr<Model> model, std::unique_ptr<BaseEvent> event){
	std::unique_ptr<Bullet> newBullet = std::make_unique<Bullet>();
	newBullet->Initialize(transform, speed, HP, id, Bullet::BulletMove::NormalBullet, model, move(event));
	bullets_.push_back(move(newBullet));

	Matrix4x4 rotateMatrix = MakeRotateYMatrix(transform.rotate.y);
	pointLightElement_.position = transform.translate + rotateMatrix * Vector3(0.0f, 0.0f, 1.0f);
	pointLight_->SetPointLightElement(pointLightElement_);

	pointLightElement_.intensity = 1.0f;

	SRT particleTransform = particle_2_->GetTransform();
	Emitter emitter = particle_2_->GetEmitter();
	particleTransform.translate = pointLightElement_.position;
	emitter.angleBase = Normalize(rotateMatrix * Vector3(0.0f, 0.0f, 0.8f) + Vector3(0.0f, 1.0f, 0.0f));
	particle_2_->SetTransform(particleTransform);
	particle_2_->SetEmitter(emitter);

	particle_2_->Emit();

	AudioHolder::GetInstance()->GetAudio(AudioIndex::Shot_SE).lock()->SoundPlayWave();
}

void Stage::AddBomb(SRT transform, float range, float maxLifeTime, CollisionID id, std::weak_ptr<Model> model) {
	std::unique_ptr<Bomb> newBomb = std::make_unique<Bomb>();
	newBomb->Initialize(transform, range, maxLifeTime, id, model);
	bombs_.push_back(move(newBomb));
}

void Stage::AddShockWave(SRT transform, float range, float maxLifeTime, CollisionID id, std::unique_ptr<PrimitiveCylinder> cylinder) {
	std::unique_ptr<ShockWave> newShockWave = std::make_unique<ShockWave>();
	newShockWave->Initialize(transform, range, maxLifeTime, id, move(cylinder));
	shockWaves_.push_back(move(newShockWave));
}

void Stage::AddItem(SRT transform) {
	std::unique_ptr<Item> newItem = std::make_unique<Item>();
	newItem->Initialize(transform,player_.get());
	items_.push_back(move(newItem));
}

void Stage::AddBreakObject(SRT transform, float maxHP, std::weak_ptr<Model> model, std::unique_ptr<BaseEvent> event) {
	std::unique_ptr<BreakObject> newObject = std::make_unique<BreakObject>();
	newObject->Initialize(transform, maxHP, model, move(event));
	breakObjects_.push_back(move(newObject));
}

void Stage::AddVoxelEffect(SRT transform, Vector3 velocity) {
	voxelEffect_->AddNewEffect(transform,velocity);
}

void Stage::Explosion(Vector3 position, float range, float maxLifeTime, CollisionID id, float damage) {

}

void Stage::BoxBreakEffect(Vector3 position) {
	SRT transform{};

	//大きめのエフェクトを頂点方向に飛ばす
	for (int x = 0; x < 2; x++) {
		for (int y = 0; y < 2; y++) {
			for (int z = 0; z < 2; z++) {
				transform.scale = { 1.0f,1.0f,1.0f };
				transform.translate = position;
				transform.translate += Vector3{
					-1.0f + 2.0f * x,
					-1.0f + 2.0f * y,
					-1.0f + 2.0f * z,
				};

				Vector3 diff = transform.translate - position;
				Vector3 rotate{};

				//  Y軸回り回転(θy)
				rotate.y = std::atan2(diff.x, diff.z);
				float length = Length(Vector3{ diff.x, 0.0f, diff.z });
				// X軸回り回転(θx)
				rotate.x = std::atan2(-diff.y, length);

				Matrix4x4 rotateMatrix = MakeRotateXMatrix(rotate.x) * MakeRotateYMatrix(rotate.y);
				Vector3 velocity = { 0.0f,0.0f,2.0f };
				AddVoxelEffect(transform, velocity * rotateMatrix);
			}
		}
	}

	//小さめのエフェクトをランダムな方向に飛ばす
	for (int x = 0; x < 16; x++) {
		float size = GameEngine::RandomFloat(0.25f, 0.5f);

		transform.scale = { size,size,size };
		transform.translate = position;

		Vector3 rotate = {
			GameEngine::RandomFloat(-1.0f,1.0f) * std::numbers::pi_v<float>,
			GameEngine::RandomFloat(-1.0f,1.0f) * std::numbers::pi_v<float> / 2,
			0.0f
		};
		Matrix4x4 rotateMatrix = MakeRotateXMatrix(rotate.x) * MakeRotateYMatrix(rotate.y);
		Vector3 velocity = { 0.0f,0.0f,GameEngine::RandomFloat(1.5f, 2.5f) };
		AddVoxelEffect(transform, velocity * rotateMatrix);
	}

	//小さめのエフェクトをボスのいる方向に飛ばす
	for (int x = 0; x < 2; x++) {
		float size = GameEngine::RandomFloat(0.25f, 0.5f);

		transform.scale = { size,size,size };
		transform.translate = position;

		Vector3 diff = boss_->GetTransform().translate - position;
		Vector3 rotate{};

		//  Y軸回り回転(θy)
		rotate.y = std::atan2(diff.x, diff.z) + GameEngine::RandomFloat(-0.01f, 0.01f);
		float length = Length(Vector3{ diff.x, 0.0f, diff.z });
		// X軸回り回転(θx)
		rotate.x = std::atan2(-diff.y, length) + GameEngine::RandomFloat(-0.01f, 0.01f);

		Matrix4x4 rotateMatrix = MakeRotateXMatrix(rotate.x) * MakeRotateYMatrix(rotate.y);
		Vector3 velocity = { 0.0f,0.0f,GameEngine::RandomFloat(2.5f, 3.0f) };
		AddVoxelEffect(transform, velocity * rotateMatrix);
	}

	AudioHolder::GetInstance()->GetAudio(AudioIndex::Box_Break_SE).lock()->SoundPlayWave();
}