#include "Explosion.h"
#include "Operation/Operation.h"
#include <numbers>
#include "Easing.h"
#include "GameEngine.h"

std::weak_ptr<Camera> Explosion::camera_;

void Explosion::Initialize() {

	object_ = std::make_unique<Object>();
	object_->SetCamera(camera_.lock());

	isDead = true;

	BaseEntity::Initialize();
}

void Explosion::Reset(SRT transform, float range, float maxLifeTime, CollisionID id, std::weak_ptr<Model> model) {

	range_ = range;
	maxLifeTime_ = maxLifeTime;
	transform_ = transform;

	object_->Initialize(model);
	object_->SetReflection(REFLECTION_None);
	object_->SetTransform(transform_);

	lifeTime_ = 0.0f;

	isDead = false;

	BaseEntity::Reset(transform_.scale.x, id);
}

void Explosion::Update() {

	if (lifeTime_ < maxLifeTime_) {
		lifeTime_ += GameEngine::GetDeltaTime();
		if (lifeTime_ >= maxLifeTime_) {
			isDead = true;
		}
	}

	object_->SetColor({ 1.0f,1.0f,1.0f, 1.0f - (lifeTime_ / maxLifeTime_) });

	float scale = Easing::EaseOut(0.0f, range_, lifeTime_ / maxLifeTime_);

	transform_.scale = { scale ,scale,scale };
	transform_.rotate.y += 0.1f;

	object_->SetTransform(transform_);

	BaseEntity::Update();
}

void Explosion::Draw() {
	object_->Draw3D();
}

void Explosion::IsCollision(uint8_t targetId) {

}