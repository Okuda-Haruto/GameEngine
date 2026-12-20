#include "BreakObject.h"
#include "StageManager/Stage/Stage.h"
#include "ModelManager/ModelManager.h"
#include "Operation/Operation.h"
#include "PrimitiveManager/PrimitiveManager.h"

std::weak_ptr<GameCamera> BreakObject::gameCamera_;
std::weak_ptr<DirectionalLight> BreakObject::directionalLight_;
std::weak_ptr<PointLight> BreakObject::pointLight_;
Stage* BreakObject:: stage_;

void BreakObject::Initialize() {

	//モデルの生成
	object_ = std::make_unique<Object>();
	object_->SetCamera(gameCamera_.lock()->GetCamera());
	object_->SetDirectionalLight(directionalLight_.lock());
	object_->SetPointLight(pointLight_.lock());

	isDead_ = true;

	BaseEntity::Initialize();
}

void BreakObject::Reset(SRT transform, float maxHP, std::weak_ptr<Model> model, std::unique_ptr<BaseEvent> event) {

	maxHP_ = maxHP;
	HP_ = maxHP_;
	deadEvent_ = move(event);

	object_->Initialize(model);
	transform_ = transform;
	object_->SetTransform(transform_);

	trackingSphere_ = std::make_shared<Sphere>();
	trackingSphere_->center = transform_.translate;
	trackingSphere_->radius = Length(transform_.scale);
	gameCamera_.lock()->SetTargetSphere(trackingSphere_);

	isDead_ = false;

	BaseEntity::Reset(trackingSphere_->radius, CollisionID_Anything_Body);

	OBB obb;
	obb.center = { 0,0,0 };
	obb.orientations[0] = { 1,0,0 };
	obb.orientations[1] = { 0,1,0 };
	obb.orientations[2] = { 0,0,1 };
	obb.size = transform_.scale;

	colliders_->AddOBBCollider(obb, CollisionID_Anything_Body, CollisionID_Anything_Body, colliderParent_);
	colliders_->Update();
}

void BreakObject::Update() {

	if (transform_.translate.y > transform_.scale.y) {
		velocity_.y -= 0.1f;
	} else {
		velocity_.y = 0.0f;
		transform_.translate.y = transform_.scale.y;
	}

	transform_.translate += velocity_;

	trackingSphere_->center = transform_.translate;
	trackingSphere_->radius = Length(transform_.scale);

	object_->SetTransform(transform_);

#ifdef USE_IMGUI
	PrimitiveManager::GetInstance()->AddSphere(*trackingSphere_);
#endif // USE_IMGUI
}

void BreakObject::Draw() {
	object_->Draw3D();
}

void BreakObject::IsCollision(uint8_t targetId) {
	if (targetId == CollisionID_Player_Attack) {	//プレイヤー攻撃
		HP_--;

		gameCamera_.lock()->SetShakeTime(0.05f);


		if (HP_ <= 0) {
			stage_->BoxBreakEffect(transform_.translate);
			if (deadEvent_) {
					SRT eventTransform = transform_;
			    eventTransform.rotate.x = std::numbers::pi_v<float> / 6;
			    deadEvent_->Play(eventTransform);
			}
			isDead_ = true;
			trackingSphere_.reset();
		}
	}
}

void BreakObject::IsCollisionGround(OBB obb) {

}