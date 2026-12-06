#include "BossStep.h"
#include "../Boss.h"
#include "Operation/Operation.h"
#include "GameEngine.h"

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
	Vector3 bulletSpread{};
	if (spread_ > 0.0f) {
		bulletSpread = Vector3{ 0,GameEngine::RandomFloat(0.0f,spread_),0 } * MakeRotateZMatrix(GameEngine::RandomFloat(0.0f, std::numbers::pi_v<float> *2));
	}
	action->GetBoss()->ShotBullet(
		action->GetBoss()->GetTransform().translate,
		action->GetBoss()->GetTransform().rotate + bulletSpread,
		speed_
	);
};

void Step_ShotBulletToTarget::Activate(BossAction* action) {
	Vector3 bulletSpread{};
	if (spread_ > 0.0f) {
		bulletSpread = Vector3{ 0,GameEngine::RandomFloat(0.0f,spread_),0 } * MakeRotateZMatrix(GameEngine::RandomFloat(0.0f, std::numbers::pi_v<float> *2));
	}
	Vector3 dir = action->GetBoss()->GetPlayerTransform()->translate - action->GetBoss()->GetTransform().translate;
	dir = Normalize(dir);

	Vector3 rotate{};
	rotate.x = atan2(-dir.y, sqrt(dir.x * dir.x + dir.z * dir.z)); // Pitch
	rotate.y = atan2(dir.x, dir.z);                                // Yaw
	rotate.z = 0.0f;                                               // Roll

	action->GetBoss()->ShotBullet(
		action->GetBoss()->GetTransform().translate,
		rotate + bulletSpread,
		speed_
	);
};

void Step_ShockWave::Activate(BossAction* action) {
	Vector3 bulletSpread{};
	action->GetBoss()->ShotShockWave(
		action->GetBoss()->GetTransform().translate,
		length_,
		maxLifeTime_
	);
};