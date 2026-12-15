#include "Item.h"
#include "Entity/Player/Player.h"
#include "ModelManager/ModelManager.h"
#include "Operation/Operation.h"
#include <numbers>

std::weak_ptr<Camera> Item::camera_;
std::weak_ptr<DirectionalLight> Item::directionalLight_;
std::weak_ptr<PointLight> Item::pointLight_;

void Item::Initialize() {
	object_ = std::make_unique<Object>();
	object_->SetCamera(camera_.lock());
	object_->SetDirectionalLight(directionalLight_.lock());
	object_->SetPointLight(pointLight_.lock());

	isDead_ = true;

	BaseEntity::Initialize();
}

void Item::Reset(SRT transform, Player* player, std::weak_ptr<Model> model) {
	player_ = player;

	object_->Initialize(model);
	transform_ = transform;

	Matrix4x4 rotateMatrix = MakeRotateMatrix(transform_.rotate);
	velocity_ = Normalize(rotateMatrix * Vector3{ 0.0f,0.0f,1.0f }) * speed_;

	lifeTime_ = 0.0f;
	isDead_ = false;

	BaseEntity::Reset(transform.scale.x / 2, CollisionID_Item_Attack);
}

void Item::Update() {

	if (!isDead_) {
		transform_.rotate.y += std::numbers::pi_v<float> / 90;

		if (transform_.rotate.x > std::numbers::pi_v<float> *2)transform_.rotate.x -= std::numbers::pi_v<float> *2;
		if (transform_.rotate.y > std::numbers::pi_v<float> *2)transform_.rotate.y -= std::numbers::pi_v<float> *2;
		if (transform_.rotate.z > std::numbers::pi_v<float> *2)transform_.rotate.z -= std::numbers::pi_v<float> *2;
	}

	object_->SetTransform(transform_);
	BaseEntity::Update();
}

void Item::Draw() {
	if (!isDead_) {
		object_->Draw3D();
	}
}

void Item::IsCollision(uint8_t targetId) {

	//プレイヤー本体だけが取得可能
	if (targetId == CollisionID_Player_Body) {

		isDead_ = true;
		player_->AddHP(1);
	}
}