#include "BossStep.h"
#include "../Boss.h"
#include "Entity/Bullet/Bullet.h"
#include "Operation/Operation.h"
#include "GameEngine.h"

constexpr float kFPS = 1.0f / 60.0f;

void Step_WaitTime::Activate(BossAction* action) {
	action->SetWaitTime(time_);
}

void Step_WaitStep::Activate(BossAction* action) {
	action->SetWaitStep(true);
}

void Step_WaitAnimation::Activate(BossAction* action) {
	action->SetWaitAnimation(true);
}

void Step_MoveFixedPositionTime::Activate(BossAction* action) {
	LerpPositionState state{};
	state.startVector = action->GetBoss()->GetTransform().translate;
	state.endVector = position_;
	state.time = time_;
	state.type = 0;
	action->SetLerpPosition(state);
}

void Step_MoveFixedPositionSpeed::Activate(BossAction* action) {
	//距離
	Vector3 diff = position_ - action->GetBoss()->GetTransform().translate;
	//その距離移動するににかかる時間
	float lerpTime = Length(diff) / speed_;

	LerpPositionState state{};
	state.startVector = action->GetBoss()->GetTransform().translate;
	state.endVector = position_;
	state.time = lerpTime;
	state.type = 0;
	action->SetLerpPosition(state);
}

void Step_MoveFixedVelocity::Activate(BossAction* action) {
	VelocityState state{};
	state.velocity = velocity_;
	state.time = time_;
	action->SetVelocityState(state);
}

void Step_MoveFront::Activate(BossAction* action) {
	VelocityState state{};
	state.velocity = Vector3{ 0,0,speed_ } * MakeRotateXMatrix(action->GetBoss()->GetTransform().rotate.x) * MakeRotateYMatrix(action->GetBoss()->GetTransform().rotate.y);
	state.time = time_;
	action->SetVelocityState(state);
}

void Step_MoveToLockOn::Activate(BossAction* action) {
	Vector3 diff = Normalize(action->GetBoss()->GetPlayerTransform()->translate - action->GetBoss()->GetTransform().translate);

	VelocityState state{};
	state.velocity = diff * speed_;
	state.time = time_;
	action->SetVelocityState(state);
}

void Step_LockOnPlayer::Activate(BossAction* action) {
	action->SetIsLockOnPlayer(true);
}

void Step_LockOnRelease::Activate(BossAction* action) {
	action->SetIsLockOnPlayer(false);
}

void Step_ShotBulletToFront::Activate(BossAction* action) {
	bulletType_ = int32_t(Bullet::BulletMove::NormalBullet);

	Vector3 bulletSpread{};
	if (spread_ > 0.0f) {
		bulletSpread = Vector3{ 0,GameEngine::RandomFloat(0.0f,spread_),0 } * MakeRotateZMatrix(GameEngine::RandomFloat(0.0f, std::numbers::pi_v<float> * 2));
	}

	action->GetBoss()->ShotBullet(
		action->GetBoss()->GetTransform().translate,
		action->GetBoss()->GetTransform().rotate + bulletSpread, 
		speed_,
		lifeTime_,
		Bullet::BulletMove(bulletType_));
};

void Step_ShotBulletToTarget::Activate(BossAction* action) {
	bulletType_ = int32_t(Bullet::BulletMove::NormalBullet);

	Vector3 bulletSpread{};
	if (spread_ > 0.0f) {
		bulletSpread = Vector3{ 0,GameEngine::RandomFloat(0.0f,spread_),0 } * MakeRotateZMatrix(GameEngine::RandomFloat(0.0f, std::numbers::pi_v<float> * 2));
	}

	Vector3 diff = Normalize(action->GetBoss()->GetPlayerTransform()->translate - action->GetBoss()->GetTransform().translate);

	Vector3 rotate{};
	rotate.y = std::atan2(diff.x, diff.z);
	float length = Length(Vector3{ diff.x, 0.0f, diff.z });
	rotate.x = std::atan2(-diff.y, length);

	action->GetBoss()->ShotBullet(
		action->GetBoss()->GetTransform().translate,
		rotate + bulletSpread,
		speed_,
		lifeTime_,
		Bullet::BulletMove(bulletType_));
};

void Step_ThrowBombToTarget::Activate(BossAction* action) {
	bulletType_ = int32_t(Bullet::BulletMove::FallingBullet);

	float frame = lifeTime_ / kFPS;

	Vector3 diff = action->GetBoss()->GetPlayerTransform()->translate - action->GetBoss()->GetTransform().translate;
	Vector3 bulletSpeed{};
	bulletSpeed.x = diff.x / frame;
	bulletSpeed.z = diff.z / frame;
	bulletSpeed.y = 0.5f * 0.05f * frame;

	float speed = Length(bulletSpeed);

	Vector3 rotate{};
	rotate.y = std::atan2(bulletSpeed.x, bulletSpeed.z);
	float length = Length(Vector3{ bulletSpeed.x, 0.0f, bulletSpeed.z });
	rotate.x = std::atan2(-bulletSpeed.y, length);

	action->GetBoss()->ShotBomb(
		action->GetBoss()->GetTransform().translate,
		rotate,
		speed,
		lifeTime_,
		10.0f,
		1.0f,
		0.5f,
		Bullet::BulletMove(bulletType_));
}


void Step_ThrowBoxToTarget::Activate(BossAction* action) {
	bulletType_ = int32_t(Bullet::BulletMove::FallingBullet);

	float frame = lifeTime_ / kFPS;

	Vector3 diff = action->GetBoss()->GetPlayerTransform()->translate - action->GetBoss()->GetTransform().translate;
	Vector3 bulletSpeed{};
	bulletSpeed.x = diff.x / frame;
	bulletSpeed.z = diff.z / frame;
	bulletSpeed.y = 0.5f * 0.05f * frame;

	float speed = Length(bulletSpeed);

	Vector3 rotate{};
	rotate.y = std::atan2(bulletSpeed.x, bulletSpeed.z);
	float length = Length(Vector3{ bulletSpeed.x, 0.0f, bulletSpeed.z });
	rotate.x = std::atan2(-bulletSpeed.y, length);

	action->GetBoss()->ShotBox(
		action->GetBoss()->GetTransform().translate,
		rotate,
		speed,
		lifeTime_,
		2.0f,
		Bullet::BulletMove(bulletType_));
}

void Step_ShockWave::Activate(BossAction* action) {
	Vector3 bulletSpread{};
	action->GetBoss()->ShotShockWave(
		action->GetBoss()->GetTransform().translate,
		length_,
		maxLifeTime_);
};