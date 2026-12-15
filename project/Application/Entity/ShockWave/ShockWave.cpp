#include "ShockWave.h"
#include "Operation/Operation.h"
#include <numbers>
#include "Easing.h"
#include "GameEngine.h"

std::weak_ptr<Camera> ShockWave::camera_;
std::weak_ptr<DirectionalLight> ShockWave::directionalLight_;
std::weak_ptr<PointLight> ShockWave::pointLight_;

void ShockWave::Initialize() {

	cylinder_ = std::make_unique<PrimitiveCylinder>();
	cylinder_->Initialize(camera_, GameEngine::GetDirectXCommon());

	isDead = true;

	BaseEntity::Initialize();
}

void ShockWave::Reset(SRT transform, float range, float maxLifeTime, CollisionID id, int32_t textureIndex) {

	range_ = range;
	maxLifeTime_ = maxLifeTime;
	transform_ = transform;

	cylinder_->SetTextureIndex(textureIndex);

	lifeTime_ = 0.0f;
	cylinderMaterial_.color = { 1.0f,1.0f,1.0f,1.0f };
	cylinderMaterial_.uvTransform = MakeIdentity4x4();

	isDead = false;

	BaseEntity::Reset(transform_.scale.x, id);
}

void ShockWave::Update() {

	if (lifeTime_ < maxLifeTime_) {
		lifeTime_ += GameEngine::GetDeltaTime();
		if (lifeTime_ >= maxLifeTime_) {
			isDead = true;
		}
	}


	float scale = Easing::EaseOut(1.0f,range_,lifeTime_ / maxLifeTime_);
	float height = Easing::EaseIn(3.0f, 0.0f, lifeTime_ / maxLifeTime_);

	transform_.scale = { scale ,height,scale };
	transform_.rotate.y += 0.1f;

	BaseEntity::Update();
}

void ShockWave::Draw() {
	cylinder_->Draw(transform_, cylinderMaterial_);
}

void ShockWave::IsCollision(uint8_t targetId) {

}