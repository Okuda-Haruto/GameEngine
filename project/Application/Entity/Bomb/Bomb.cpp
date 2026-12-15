#include "Bomb.h"
#include "Operation/Operation.h"
#include <numbers>

constexpr float kFPS = 1.0f / 60.0f;

std::weak_ptr<Camera> Bomb::camera_;
std::weak_ptr<DirectionalLight> Bomb::directionalLight_;
std::weak_ptr<PointLight> Bomb::pointLight_;

void Bomb::Initialize() {

	object_ = std::make_unique<Object>();
	object_->SetCamera(camera_.lock());
	object_->SetDirectionalLight(directionalLight_.lock());
	object_->SetPointLight(pointLight_.lock());

	isDead_ = true;

	BaseEntity::Initialize();
}

void Bomb::Reset(SRT transform, float range, float maxLifeTime, CollisionID id, std::weak_ptr<Model> model, std::unique_ptr<BaseEvent> event) {

	range_ = range;
	maxLifeTime_ = maxLifeTime;

	object_->Initialize(model);

	transform_ = transform;

	deadEvent_ = move(event);

	lifeTime_ = 0.0f;
	isDead_ = false;

	BaseEntity::Reset(1.0f, id);
}

void Bomb::Update() {

	if (lifeTime_ < maxLifeTime_) {
		lifeTime_ += kFPS;
		if (lifeTime_ >= maxLifeTime_) {
			deadEvent_->Play(transform_);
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