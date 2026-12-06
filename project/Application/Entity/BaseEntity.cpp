#include "BaseEntity.h"
#include "Operation/Operation.h"

constexpr float kFPS = 1.0f / 60.0f;

void BaseEntity::Initialize(float radius, CollisionID id) {
	colliderParent_ = std::make_shared<Matrix4x4>();
	*colliderParent_ = MakeAffineMatrix(transform_.scale, transform_.rotate, transform_.translate);

	colliders_ = std::make_unique<Colliders>();
	colliders_->Initialize(this);

	Sphere sphere;
	sphere.center = { 0.0f,0.0f,0.0f };
	sphere.radius = radius;

	colliders_->AddSphereCollider(sphere, id, id, colliderParent_);
	colliders_->Update();

	invincibleTime_ = 0.0f;
}

void BaseEntity::Update() {

	if (invincibleTime_ > 0.0f) {
		invincibleTime_ -= kFPS;
		if (invincibleTime_ <= 0.0f) {
			invincibleTime_ = 0.0f;
		}
	}

	*colliderParent_ = MakeAffineMatrix(transform_.scale, transform_.rotate, transform_.translate);

	colliders_->SetIsIncibleTime(invincibleTime_ != 0.0f);
	colliders_->Update();
}

void BaseEntity::Draw() {

}