#include "Bomb.h"
#include "Operation/Operation.h"
#include <numbers>

constexpr float kFPS = 1.0f / 60.0f;

std::weak_ptr<Camera> Bomb::camera_;
std::weak_ptr<DirectionalLight> Bomb::directionalLight_;
std::weak_ptr<PointLight> Bomb::pointLight_;

void Bomb::Initialize(SRT transform, float range, float maxLifeTime, CollisionID id, std::weak_ptr<Model> model) {

	range_ = range;
	maxLifeTime_ = maxLifeTime;

	object_ = std::make_unique<Object>();
	object_->Initialize(model);
	object_->SetCamera(camera_.lock());
	object_->SetDirectionalLight(directionalLight_.lock());
	object_->SetPointLight(pointLight_.lock());
	object_->SetCubeTextureIndex(TextureManager::GetInstance()->GetSrvIndex("resources/BackGround/minedump_flats_1k.dds"));
	std::vector<Parts> parts = object_->GetParts();
	parts[0].material->environmentCoefficient = 1.0f;
	object_->SetParts(parts[0], 0);
	transform_ = transform;

	lifeTime_ = 0.0f;
	isDead_ = false;

	BaseEntity::Initialize();
	BaseEntity::Reset(1.0f, id);
}

void Bomb::Update() {

	if (lifeTime_ < maxLifeTime_) {
		lifeTime_ += kFPS;
		if (lifeTime_ >= maxLifeTime_) {
			isDead_ = true;
		}
	}

	object_->SetTransform(transform_);
	BaseEntity::Update();
}

void Bomb::Draw() {
	if (!isDead_) {
		object_->Draw3D();
	}
}

void Bomb::IsCollision(uint8_t targetId) {
	
}