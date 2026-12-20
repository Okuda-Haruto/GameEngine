#include "Bullet.h"
#include "Operation/Operation.h"
#include <numbers>

constexpr float kFPS = 1.0f / 60.0f;

std::weak_ptr<Camera> Bullet::camera_;
std::weak_ptr<DirectionalLight> Bullet::directionalLight_;
std::weak_ptr<PointLight> Bullet::pointLight_;

void Bullet::Initialize() {
	object_ = std::make_unique<Object>();
	object_->SetCamera(camera_.lock());
	object_->SetDirectionalLight(directionalLight_.lock());
	object_->SetPointLight(pointLight_.lock());
	object_->SetCubeTextureIndex(TextureManager::GetInstance()->GetSrvIndex("resources/BackGround/minedump_flats_1k.dds"));

	isDead_ = true;

	BaseEntity::Initialize();
}

void Bullet::Reset(SRT transform, float speed, int32_t HP, float lifeTime, CollisionID id, Bullet::BulletMove bulletMove, std::weak_ptr<Model> model, std::unique_ptr<BaseEvent> event) {
	transform_ = transform;
	speed_ = speed;
	HP_ = HP;
	maxLifeTime_ = lifeTime;
	collisionId_ = id;
	bulletMove_ = bulletMove;
	deadEvent_ = move(event);

	object_->Initialize(model);
	std::vector<Parts> parts = object_->GetParts();
	parts[0].material->environmentCoefficient = 1.0f;
	object_->SetParts(parts[0], 0);

	Matrix4x4 rotateMatrix = MakeRotateMatrix(transform_.rotate);
	velocity_ = Normalize(rotateMatrix * Vector3{ 0.0f,0.0f,1.0f }) * speed_;

	lifeTime_ = 0.0f;
	isDead_ = false;

	BaseEntity::Reset(transform_.scale.x, id);
}

void Bullet::Update() {

	if (lifeTime_ < maxLifeTime_) {
		lifeTime_ += kFPS;
		if (lifeTime_ >= maxLifeTime_) {
			isDead_ = true;
		}
	}

	Vector3 rotate{};
	rotate.y = std::atan2(velocity_.x, velocity_.z);
	float length = Length(Vector3{ velocity_.x, 0.0f, velocity_.z });
	rotate.x = std::atan2(-velocity_.y, length);

	if (!isDead_) {
		switch (bulletMove_)
		{
		case Bullet::BulletMove::NormalBullet:
			transform_.translate += velocity_;
			break;
		case Bullet::BulletMove::FallingBullet:
			velocity_.y -= 0.05f;
			transform_.translate += velocity_;
			break;
		case Bullet::BulletMove::HomingBullet:
			break;
		default:
			break;
		}
	}

	if (transform_.translate.y < transform_.scale.y) {
		isDead_ = true;
	}

	if (isDead_ && deadEvent_) {
		deadEvent_->Play(transform_);
	}

	object_->SetTransform(transform_);
	BaseEntity::Update();
}

void Bullet::Draw() {
	if (!isDead_) {
		object_->Draw3D();
	}
}

void Bullet::IsCollision(uint8_t targetId) {

	//IDがプレイヤーと敵の場合
	if (collisionId_ & 0b01 && targetId & 0b10 ||
		collisionId_ & 0b10 && targetId & 0b01) {
		HP_--;
	//衝突する対象かつ同じグループに属さない場合
	} else if(targetId & 0b1000 &&
		!(collisionId_ & 0b01 && targetId & 0b01 ||
		collisionId_ & 0b01 && targetId & 0b01)){
		HP_ = 0;
	}

	if (HP_ <= 0) {
		isDead_ = true;
	}

	if (isDead_ && deadEvent_) {
		deadEvent_->Play(transform_);
	}
}

void Bullet::IsCollisionGround(OBB obb) {

	isDead_ = true;

}