#include "Boss.h"
#include "GameEngine.h"
#include "Vector3.h"
#include "Matrix4x4.h"
#include <numbers>
#include "Easing.h"
#include "StageManager/Stage/Stage.h"
#include "Operation/Operation.h"

constexpr float kFPS = 1.0f / 60.0f;

std::unique_ptr<BaseStep> ReadStepJson(const nlohmann::json_abi_v3_12_0::json& stepJson) {

	using StepCreator = std::function<std::unique_ptr<BaseStep>()>;

	static const std::unordered_map<std::string, StepCreator> creators =
	{
		{ "Step_WaitTime",   [] { return std::make_unique<Step_WaitTime>(); }},
		{ "Step_WaitStep", [] { return std::make_unique<Step_WaitStep>(); } },
		{ "Step_WaitAnimation",   [] { return std::make_unique<Step_WaitAnimation>(); } },
		{ "Step_MoveFixedPositionTime",   [] { return std::make_unique<Step_MoveFixedPositionTime>(); } },
		{ "Step_MoveFixedPositionSpeed",   [] { return std::make_unique<Step_MoveFixedPositionSpeed>(); } },
		{ "Step_MoveFixedVelocity",   [] { return std::make_unique<Step_MoveFixedVelocity>(); } },
		{ "Step_MoveFront",   [] { return std::make_unique<Step_MoveFront>(); } },
		{ "Step_MoveToLockOn",   [] { return std::make_unique<Step_MoveToLockOn>(); } },
		{ "Step_LockOnPlayer",   [] { return std::make_unique<Step_LockOnPlayer>(); } },
		{ "Step_LockOnRelease",   [] { return std::make_unique<Step_LockOnRelease>(); } },
		{ "Step_ShotBulletToFront",   [] { return std::make_unique<Step_ShotBulletToFront>(); } },
		{ "Step_ShotBulletToTarget",   [] { return std::make_unique<Step_ShotBulletToTarget>(); } },
		{ "Step_ThrowBombToTarget",   [] { return std::make_unique<Step_ThrowBombToTarget>(); } },
		{ "Step_ThrowBoxToTarget",   [] { return std::make_unique<Step_ThrowBoxToTarget>(); } },
		{ "Step_ShockWave",   [] { return std::make_unique<Step_ShockWave>(); } },
	};

	auto it = creators.find(stepJson["step"]);

	if (it == creators.end()) {
		return nullptr;
	}

	std::unique_ptr<BaseStep> step = it->second();
	step->ReadStep(stepJson);

	return step;
}

std::vector<std::string> GetStepNameList() {
	std::vector<std::string> stepList = {
		{ "Step_WaitTime" },
		{ "Step_WaitStep" },
		{ "Step_WaitAnimation" },
		{ "Step_MoveFixedPositionTime" },
		{ "Step_MoveFixedPositionSpeed" },
		{ "Step_MoveFixedVelocity" },
		{ "Step_MoveFront" },
		{ "Step_MoveToLockOn" },
		{ "Step_LockOnPlayer" },
		{ "Step_LockOnRelease" },
		{ "Step_ShotBulletToFront" },
		{ "Step_ShotBulletToTarget" },
		{ "Step_ThrowBombToTarget" },
		{ "Step_ThrowBoxToTarget" },
		{ "Step_ShockWave" },
	};

	return stepList;
}

std::unique_ptr<BaseStep> GetStep(std::string patternName) {
	using StepCreator = std::function<std::unique_ptr<BaseStep>()>;

	static const std::unordered_map<std::string, StepCreator> creators =
	{
		{ "Step_WaitTime",   [] { return std::make_unique<Step_WaitTime>(); }},
		{ "Step_WaitStep", [] { return std::make_unique<Step_WaitStep>(); } },
		{ "Step_WaitAnimation",   [] { return std::make_unique<Step_WaitAnimation>(); } },
		{ "Step_MoveFixedPositionTime",   [] { return std::make_unique<Step_MoveFixedPositionTime>(); } },
		{ "Step_MoveFixedPositionSpeed",   [] { return std::make_unique<Step_MoveFixedPositionSpeed>(); } },
		{ "Step_MoveFixedVelocity",   [] { return std::make_unique<Step_MoveFixedVelocity>(); } },
		{ "Step_MoveFront",   [] { return std::make_unique<Step_MoveFront>(); } },
		{ "Step_MoveToLockOn",   [] { return std::make_unique<Step_MoveToLockOn>(); } },
		{ "Step_LockOnPlayer",   [] { return std::make_unique<Step_LockOnPlayer>(); } },
		{ "Step_LockOnRelease",   [] { return std::make_unique<Step_LockOnRelease>(); } },
		{ "Step_ShotBulletToFront",   [] { return std::make_unique<Step_ShotBulletToFront>(); } },
		{ "Step_ShotBulletToTarget",   [] { return std::make_unique<Step_ShotBulletToTarget>(); } },
		{ "Step_ThrowBombToTarget",   [] { return std::make_unique<Step_ThrowBombToTarget>(); } },
		{ "Step_ThrowBoxToTarget",   [] { return std::make_unique<Step_ThrowBoxToTarget>(); } },
		{ "Step_ShockWave",   [] { return std::make_unique<Step_ShockWave>(); } },
	};

	auto it = creators.find(patternName);

	if (it == creators.end()) {
		return nullptr;
	}

	std::unique_ptr<BaseStep> step = it->second();

	return step;
}
void BossMoveState::Initialize(Boss* boss, Stage* stage) {
	boss_ = boss;
	stage_ = stage;

}

void BossMoveState::Update() {

	SRT transform = boss_->GetTransform();

	Player* player = stage_->GetPlayer();

	//ボス、プレイヤー間カプセル
	Capsule capsule{};
	capsule.axis.origin = transform.translate;
	capsule.axis.diff = player->GetTransform()->translate - transform.translate;
	capsule.radius = boss_->GetColliders()->GetSphereColliders()[0].colliderSphere.radius;
	//プレイヤーとの間に邪魔なオブジェクトがあるか
	if (stage_->BossObstructed(capsule)) {
		float maxAngle = 0.0f;
		//ある場合最も角度が緩やかで衝突しない角度にする
		for (float dir = 10.0f; dir < 180.0f;) {

			//-も含めて精査
			if (dir > 0.0f) {
				dir = -dir;
			} else {
				dir = -dir + 10.0f;
			}
			SRT playerTransform = *player->GetTransform();

			capsule.axis.diff = player->GetTransform()->translate - transform.translate;
			capsule.axis.diff = capsule.axis.diff * MakeRotateYMatrix(std::numbers::pi_v<float> / 180 * dir);
			if (!stage_->BossObstructed(capsule)) {
				//プレイヤー方向からズレた方向を向く
				boss_->LookAngle(capsule.axis.diff);
				//前進
				boss_->Move();

				maxAngle = dir;
				break;
			}
		}
		//直進ならアクションに移行
		if (maxAngle == 0.0f) {
			if (boss_->NextPattern()) {
				boss_->SetNextState(std::make_unique<BossPatternExecutionState>());
			}
		} else {
			//前進
			boss_->Move();
		}
	} else {
		//次のパターン抽選
		if (!boss_->NextPattern()) {
			//該当するパターンがない場合移動
			SRT playerTransform = *player->GetTransform();

			//プレイヤー方向を向かせる
			Vector3 diff = Normalize(Vector3(playerTransform.translate.x, 0.0f, playerTransform.translate.z) - Vector3(transform.translate.x, 0.0f, transform.translate.z));
			boss_->LookAngle(capsule.axis.diff);
			//前進
			boss_->Move();

		} else {
			//何かしらのパターンに引っかかったならアクションに移行
			boss_->SetNextState(std::make_unique<BossPatternExecutionState>());
		}
	}
}

void BossPatternExecutionState::Initialize(Boss* boss, Stage* stage) {
	boss_ = boss;
	stage_ = stage;

	lerpPositionTime_ = 0;
	velocityStateTime_ = 0;
}

void BossPatternExecutionState::Update() {

	SRT transform = boss_->GetTransform();

	Player* player = stage_->GetPlayer();

	//パターン実行
	if (!boss_->GetPatternName().empty()) {
		BossPattern* pattern = boss_->GetPattern();

		pattern->Update();
		BossAction* action = pattern->GetAction();
		boss_->SetIsAction(false);
		if (!action->IsEnd()) {
			//位置線形補完
			std::optional<LerpPositionState> lerpPosition = action->GetLerpPosition();
			if (lerpPosition) {
				Vector3 velocity = Lerp(lerpPosition->startVector, lerpPosition->endVector, lerpPositionTime_) - transform.translate;
				boss_->PatternMove(velocity);

				lerpPositionTime_ += kFPS;
				if (lerpPositionTime_ > lerpPosition->time) {
					action->ResetLerpPosition();
					lerpPositionTime_ = 0.0f;
				}
				boss_->SetIsAction(true);
			}

			//速度
			std::optional<VelocityState> velocityState = action->GetVelocityState();
			if (velocityState) {
				Vector3 velocity = velocityState->velocity;
				boss_->PatternMove(velocity);

				velocityStateTime_ += kFPS;
				if (velocityStateTime_ > velocityState->time) {
					action->ResetVelocityState();
					velocityStateTime_ = 0.0f;
				}
				boss_->SetIsAction(true);
			}

			if (lerpPosition || velocityState) {
				boss_->MoveParticle();
			}

			//ロックオン中か
			if (action->GetIsLockOnPlayer()) {
				SRT playerTransform = *player->GetTransform();

				//プレイヤー方向を向かせる
				Vector3 diff = Normalize(Vector3(playerTransform.translate.x, 0.0f, playerTransform.translate.z) - Vector3(transform.translate.x, 0.0f, transform.translate.z));
				boss_->LookAngle(diff);
			}
		} else {
			if (!boss_->NextPattern()) {
				boss_->SetNextState(std::make_unique<BossMoveState>());
			}
		}
	} else {
		if (!boss_->NextPattern()) {
			boss_->SetNextState(std::make_unique<BossMoveState>());
		}
	}
}

Boss::~Boss() {

}

void Boss::Initialize(std::string filePath, Stage* stage, std::shared_ptr<GameCamera> gameCamera, Player* player, SRT startTransform) {

	//ReadBossFile(filePath);
	
	maxHP_ = 30;
	HP_ = maxHP_;

	stage_ = stage;
	gameCamera_ = gameCamera;
	player_ = player;

	//モデルの生成
	object_ = std::make_unique<Object>();
	object_->Initialize(ModelHolder::GetInstance()->GetModel(ModelIndex::Boss));
	object_->SetAnimationInterpolation(AnimationInterpolation::Cubic_Spline);
	transform_ = startTransform;
	object_->SetTransform(transform_);

	isStartAnimation_ = false;

	trackingSphere_ = std::make_shared<Sphere>();
	trackingSphere_->center = transform_.translate;
	trackingSphere_->radius = Length(transform_.scale);
	gameCamera_->SetTargetSphere(trackingSphere_);

	damageParticle_ = std::make_unique<ParticleEmitter>("Particle_BossDamage");
	moveParticle_ = std::make_unique<ParticleEmitter>("Particle_Move");

	std::unique_ptr<Step_WaitTime> step_WaitTime;
	std::unique_ptr<Step_ShotBulletToFront> step_ShotBulletToFront;
	std::unique_ptr<Step_ShotBulletToTarget> step_ShotBulletToTarget;
	std::unique_ptr<Step_ThrowBombToTarget> step_ThrowBombToTarget;
	std::unique_ptr<Step_ThrowBoxToTarget> step_ThrowBoxToTarget;
	std::unique_ptr<Step_ShockWave> step_ShockWave;
	std::unique_ptr<Step_MoveFront> step_MoveFront;
	std::unique_ptr<Step_MoveFixedVelocity> step_MoveFixedVelocity;
	//1
	std::vector<std::unique_ptr<BaseStep>> steps;
	steps.push_back(std::make_unique<Step_LockOnPlayer>());
	step_WaitTime = std::make_unique<Step_WaitTime>();
	step_WaitTime->Initialize(0.5f);
	steps.push_back(move(step_WaitTime));
	steps.push_back(std::make_unique<Step_LockOnRelease>());
	step_WaitTime = std::make_unique<Step_WaitTime>();
	step_WaitTime->Initialize(0.25f);
	steps.push_back(move(step_WaitTime));
	step_ShotBulletToFront = std::make_unique<Step_ShotBulletToFront>();
	step_ShotBulletToFront->Initialize(0.05f, 2.0f, 1.5f);
	steps.push_back(move(step_ShotBulletToFront));
	steps.push_back(std::make_unique<Step_LockOnPlayer>());
	step_WaitTime = std::make_unique<Step_WaitTime>();
	step_WaitTime->Initialize(0.5f);
	steps.push_back(move(step_WaitTime));
	steps.push_back(std::make_unique<Step_LockOnRelease>());
	step_WaitTime = std::make_unique<Step_WaitTime>();
	step_WaitTime->Initialize(0.25f);
	steps.push_back(move(step_WaitTime));
	step_ShotBulletToFront = std::make_unique<Step_ShotBulletToFront>();
	step_ShotBulletToFront->Initialize(0.05f, 2.0f, 1.5f);
	steps.push_back(move(step_ShotBulletToFront));
	steps.push_back(std::make_unique<Step_LockOnPlayer>());
	step_WaitTime = std::make_unique<Step_WaitTime>();
	step_WaitTime->Initialize(0.75f);
	steps.push_back(move(step_WaitTime));
	steps.push_back(std::make_unique<Step_LockOnRelease>());
	step_WaitTime = std::make_unique<Step_WaitTime>();
	step_WaitTime->Initialize(0.25f);
	steps.push_back(move(step_WaitTime));
	step_ShotBulletToFront = std::make_unique<Step_ShotBulletToFront>();
	step_ShotBulletToFront->Initialize(0.05f, 2.0f, 1.5f);
	steps.push_back(move(step_ShotBulletToFront));
	step_WaitTime = std::make_unique<Step_WaitTime>();
	step_WaitTime->Initialize(0.01f);
	steps.push_back(move(step_WaitTime));
	step_WaitTime = std::make_unique<Step_WaitTime>();
	step_WaitTime->Initialize(1.0f);
	steps.push_back(move(step_WaitTime));



	std::unique_ptr<BossAction> action = std::make_unique<BossAction>();
	action->SetSteps(move(steps));

	PatternCondition condition{};
	condition.nearDistance = 60.0f;
	condition.priority = 6;

	std::unique_ptr<BossPattern> pattern = std::make_unique<BossPattern>();
	pattern->SetAction(move(action));
	pattern->SetCondition(condition);
	pattern->Initialize(this);
	patterns_["3shot"] = move(pattern);


	//2
	steps.clear();
	steps.push_back(std::make_unique<Step_LockOnPlayer>());
	step_WaitTime = std::make_unique<Step_WaitTime>();
	step_WaitTime->Initialize(0.5f);
	steps.push_back(move(step_WaitTime));
	steps.push_back(std::make_unique<Step_LockOnRelease>());
	step_MoveFixedVelocity = std::make_unique<Step_MoveFixedVelocity>();
	step_MoveFixedVelocity->Initialize({0.0f,1.6f,0.0f},0.25f);
	steps.push_back(move(step_MoveFixedVelocity));
	steps.push_back(std::make_unique<Step_WaitStep>());
	step_MoveFront = std::make_unique<Step_MoveFront>();
	step_MoveFront->Initialize(0.5f, 1.0f);
	steps.push_back(move(step_MoveFront));
	steps.push_back(std::make_unique<Step_WaitStep>());
	step_MoveFixedVelocity = std::make_unique<Step_MoveFixedVelocity>();
	step_MoveFixedVelocity->Initialize({ 0.0f,-1.6f,0.0f }, 0.3f);
	steps.push_back(move(step_MoveFixedVelocity));
	steps.push_back(std::make_unique<Step_WaitStep>());
	step_ShockWave = std::make_unique<Step_ShockWave>();
	step_ShockWave->Initialize(20.0f, 0.5f);
	steps.push_back(move(step_ShockWave));
	steps.push_back(std::make_unique<Step_WaitStep>());
	step_WaitTime = std::make_unique<Step_WaitTime>();
	step_WaitTime->Initialize(0.1f);
	steps.push_back(move(step_WaitTime));




	action = std::make_unique<BossAction>();
	action->SetSteps(move(steps));

	condition = {};
	condition.ignoreObstacles = true;
	condition.priority = 3;

	pattern = std::make_unique<BossPattern>();
	pattern->SetAction(move(action));
	pattern->SetCondition(condition);
	pattern->Initialize(this);
	patterns_["Jump"] = move(pattern);

	//3
	steps.clear();
	steps.push_back(std::make_unique<Step_LockOnPlayer>());
	step_WaitTime = std::make_unique<Step_WaitTime>();
	step_WaitTime->Initialize(0.5f);
	steps.push_back(move(step_WaitTime));
	steps.push_back(std::make_unique<Step_LockOnRelease>());
	step_MoveFixedVelocity = std::make_unique<Step_MoveFixedVelocity>();
	step_MoveFixedVelocity->Initialize({ 0.0f,1.6f,0.0f }, 0.1f);
	steps.push_back(move(step_MoveFixedVelocity));
	steps.push_back(std::make_unique<Step_WaitStep>());
	step_WaitTime = std::make_unique<Step_WaitTime>();
	step_WaitTime->Initialize(0.5f);
	steps.push_back(move(step_WaitTime));
	for (int i = 0; i < 3; i++) {
			step_ShotBulletToTarget = std::make_unique<Step_ShotBulletToTarget>();
			step_ShotBulletToTarget->Initialize(0.1f, 2.0f, 1.5f);
			steps.push_back(move(step_ShotBulletToTarget));
		step_WaitTime = std::make_unique<Step_WaitTime>();
		step_WaitTime->Initialize(0.1f);
		steps.push_back(move(step_WaitTime));
	}
	steps.push_back(std::make_unique<Step_WaitStep>());
	step_MoveFixedVelocity = std::make_unique<Step_MoveFixedVelocity>();
	step_MoveFixedVelocity->Initialize({ 0.0f,-1.6f,0.0f }, 0.2f);
	steps.push_back(move(step_MoveFixedVelocity));
	steps.push_back(std::make_unique<Step_WaitStep>());
	step_WaitTime = std::make_unique<Step_WaitTime>();
	step_WaitTime->Initialize(0.1f);
	steps.push_back(move(step_WaitTime));




	action = std::make_unique<BossAction>();
	action->SetSteps(move(steps));

	condition = {};
	condition.farDistance = 200.0f;
	condition.ignoreObstacles = true;
	condition.priority = 5;

	pattern = std::make_unique<BossPattern>();
	pattern->SetAction(move(action));
	pattern->SetCondition(condition);
	pattern->Initialize(this);
	patterns_["JumpShot"] = move(pattern);

	//4
	steps.clear();
	step_WaitTime = std::make_unique<Step_WaitTime>();
	step_WaitTime->Initialize(0.1f);
	steps.push_back(move(step_WaitTime));
	step_ThrowBombToTarget = std::make_unique<Step_ThrowBombToTarget>();
	step_ThrowBombToTarget->Initialize(1.5f);
	steps.push_back(move(step_ThrowBombToTarget));
	step_WaitTime = std::make_unique<Step_WaitTime>();
	step_WaitTime->Initialize(1.0f);
	steps.push_back(move(step_WaitTime));



	action = std::make_unique<BossAction>();
	action->SetSteps(move(steps));

	condition = {};
	condition.nearDistance = 70.0f;
	condition.ignoreObstacles = true;
	condition.priority = 4;

	pattern = std::make_unique<BossPattern>();
	pattern->SetAction(move(action));
	pattern->SetCondition(condition);
	pattern->Initialize(this);
	patterns_["ThrowBomb"] = move(pattern);

	//5
	steps.clear();
	step_WaitTime = std::make_unique<Step_WaitTime>();
	step_WaitTime->Initialize(0.1f);
	steps.push_back(move(step_WaitTime));
	step_ThrowBoxToTarget = std::make_unique<Step_ThrowBoxToTarget>();
	step_ThrowBoxToTarget->Initialize(1.5f);
	steps.push_back(move(step_ThrowBoxToTarget));
	step_WaitTime = std::make_unique<Step_WaitTime>();
	step_WaitTime->Initialize(1.0f);
	steps.push_back(move(step_WaitTime));



	action = std::make_unique<BossAction>();
	action->SetSteps(move(steps));

	condition = {};
	condition.nearDistance = 70.0f;
	condition.ignoreObstacles = true;
	condition.minHpRate = 0.5f;
	condition.priority = 4;

	pattern = std::make_unique<BossPattern>();
	pattern->SetAction(move(action));
	pattern->SetCondition(condition);
	pattern->Initialize(this);
	patterns_["ThrowBox"] = move(pattern);

	patternName_ = {};

	state_ = std::make_unique<BossMoveState>();
	state_->Initialize(this, stage_);

	BaseEntity::Initialize();
	BaseEntity::Reset(trackingSphere_->radius, CollisionID_Enemy_Body);

	Sphere localSphere{};
	localSphere.radius = 0.25f;
	Bone bone = object_->GetBone("L_Hand");

	colliders_->AddSphereCollider(localSphere, CollisionID_Enemy_Body, CollisionID_Enemy_Body, bone.finalMatrix);

	localSphere = {};
	localSphere.radius = 0.25f;
	bone = object_->GetBone("R_Hand");

	colliders_->AddSphereCollider(localSphere, CollisionID_Enemy_Body, CollisionID_Enemy_Body, bone.finalMatrix);

	localSphere = {};
	localSphere.radius = 0.25f;
	bone = object_->GetBone("L_Leg");

	colliders_->AddSphereCollider(localSphere, CollisionID_Enemy_Body, CollisionID_Enemy_Body, bone.finalMatrix);

	localSphere = {};
	localSphere.radius = 0.25f;
	bone = object_->GetBone("R_Leg");

	colliders_->AddSphereCollider(localSphere, CollisionID_Enemy_Body, CollisionID_Enemy_Body, bone.finalMatrix);
}

void Boss::Update() {

	if (isStartAnimation_) {
		if (object_->IsEndAnimation()) {
			object_->SetAnimationName("Idle");
			object_->ResetAnimationTime();
			object_->SetIsLoopAnimation(true);
			isStartAnimation_ = false;
		}
	} else {

		if (HP_ > 0.0f) {

			Vector4 color;
			color = { (HP_ / maxHP_), (HP_ / maxHP_), (HP_ / maxHP_), 1.0f };
			object_->SetColor(color);

			state_->Update();
			if (nextState_) {
				state_ = move(nextState_);
				state_->Initialize(this,stage_);
			}

			velocity_ = stage_->MoveWithCollision(colliders_->GetSphereColliders()[0], velocity_);

			transform_.translate = colliders_->GetSphereColliders()[0].colliderSphere.center;
			transform_.translate += velocity_;
			if (transform_.translate.y < 1.0f) {
				transform_.translate.y = 1.0f;
			}
			velocity_ = {};

			transform_.translate.x = std::clamp(transform_.translate.x, -59.0f, 59.0f);
			transform_.translate.z = std::clamp(transform_.translate.z, -59.0f, 59.0f);

			trackingSphere_->center = transform_.translate;
			trackingSphere_->radius = Length(transform_.scale);
#ifdef USE_IMGUI
			PrimitiveManager::GetInstance()->AddSphere(*trackingSphere_);
#endif // USE_IMGUI

		}
	}
	SRT displayTransform = transform_;
	if (displayTransform.translate.y < 1.5f) {
		displayTransform.translate.y = 1.5f;
	}
	object_->SetTransform(displayTransform);
	object_->Update();
	BaseEntity::Update();
}

void Boss::Draw() {
	object_->Draw3D();
}

void Boss::IsCollision(uint8_t targetId) {
	if (targetId == CollisionID_Player_Attack) {	//プレイヤー攻撃
		HP_--;

		invincibleTime_ = kMaxInvincibleTime_;

		stage_->SetRingColorA(1.0f);

		gameCamera_->SetShakeTime(0.3f);

		damageParticle_->Emit(transform_);
	}
}

void Boss::LookAngle(Vector3 diff) {
	float angle = std::atan2(diff.x, diff.z);

	//最短角度補完
	float d = angle - transform_.rotate.y;

	if (d >= std::numbers::pi_v<float>*2) {
		d = angle - transform_.rotate.y;
	}

	d = std::fmodf(d, std::numbers::pi_v<float> *2);

	if (d > std::numbers::pi_v<float>) {
		d -= std::numbers::pi_v<float> *2;
	} else if (d < -std::numbers::pi_v<float>) {
		d += std::numbers::pi_v<float> *2;
	}

	if (d > std::numbers::pi_v<float>) {
		d -= std::numbers::pi_v<float> *2;
	} else if (d < -std::numbers::pi_v<float>) {
		d += std::numbers::pi_v<float> *2;
	}

	transform_.rotate.y = (transform_.rotate.y + d * 0.2f);
	transform_.rotate.y = std::fmodf(transform_.rotate.y, std::numbers::pi_v<float> *2);
}

void Boss::Move() {
	velocity_ = Vector3{ 0,0,1 } * MakeRotateYMatrix(transform_.rotate.y) * 0.5f;
}

void Boss::MoveParticle() {
	SRT particleTransform{};
	particleTransform.translate = transform_.translate;
	particleTransform.translate.y = 0.0f;
	moveParticle_->SetTransform(particleTransform);
}

void Boss::PatternMove(Vector3 velocity) {
	velocity_ = velocity;
}



void Boss::ShotBullet(Vector3 startPoint, Vector3 rotate, float speed, float lifeTime, Bullet::BulletMove bulletMove) {
	SRT transform = {
		{1,1,1},
		rotate,
		startPoint,
	};

	//プレイヤーには1回しか当たらないのでHPは1でいい
	stage_->AddBullet(transform, speed, 1, lifeTime, CollisionID_Enemy_Attack, Bullet::BulletMove::NormalBullet, ModelManager::GetInstance()->GetModel("resources/Bullet", "Bullet.obj"));
}

void Boss::ShotBomb(Vector3 startPoint, Vector3 rotate, float speed, float lifeTime, float range, float bombLifeTime, float exprotionLifeTime, Bullet::BulletMove bulletMove) {
	SRT transform = {
		{ 1,1,1 },
		rotate,
		startPoint,
	};

	std::unique_ptr<Event_AddExplosion> explosion = std::make_unique<Event_AddExplosion>();
	explosion->Initialize(stage_, range, bombLifeTime, CollisionID_Enemy_Attack, ModelManager::GetInstance()->GetModel("resources/Effect", "Explosion.obj"));
	std::unique_ptr<Event_AddBomb> addbomb = std::make_unique<Event_AddBomb>();
	addbomb->Initialize(stage_, range, bombLifeTime, CollisionID_Enemy_Attack, ModelManager::GetInstance()->GetModel("resources/Bomb", "Bomb.obj"), move(explosion));

	//プレイヤーには1回しか当たらないのでHPは1でいい
	stage_->AddBullet(transform, speed, 1, lifeTime, CollisionID_Enemy_Attack, Bullet::BulletMove::FallingBullet, ModelManager::GetInstance()->GetModel("resources/Bomb", "Bomb.obj"), move(addbomb));
}

void Boss::ShotBox(Vector3 startPoint, Vector3 rotate, float speed, float lifeTime, float maxHP, Bullet::BulletMove bulletMove) {
	SRT transform = {
		{ 2,2,2 },
		rotate,
		startPoint,
	};

	std::unique_ptr<Event_AddItem> addItem = std::make_unique<Event_AddItem>();
	addItem->Initialize(stage_);
	std::unique_ptr<Event_AddBreakObject> addBreakObject = std::make_unique<Event_AddBreakObject>();
	addBreakObject->Initialize(stage_, maxHP, ModelManager::GetInstance()->GetModel("resources/Object", "Box.obj"), move(addItem));

	//プレイヤーには1回しか当たらないのでHPは1でいい
	stage_->AddBullet(transform, speed, 1, lifeTime, CollisionID_Enemy_Attack, Bullet::BulletMove::FallingBullet, ModelManager::GetInstance()->GetModel("resources/Object", "Box.obj"), move(addBreakObject));
}


void Boss::ShotShockWave(Vector3 startPoint, float length, float maxLifeTime) {
	SRT transform = {
		{1.0f,3.0f,1.0f},
		{0,0,0},
		startPoint.x,0.0f,startPoint.z,
	};

	stage_->AddShockWave(transform, length, maxLifeTime, CollisionID_Enemy_Attack, "resources/DebugResources/gradationLine.png");
}

void Boss::ReadBossFile(std::string filePath) {

	//読み込むJsonファイル
	std::ifstream file(filePath.c_str());
	if (!file.is_open()) {
		//エラー処理
		object_ = std::make_unique<Object>();
		object_->Initialize(ModelManager::GetInstance()->GetModel("resources/DebugResources/sphere","sphere.obj"));
		maxHP_ = 1;
		HP_ = maxHP_;

		return;
	}

	nlohmann::json bossJson;
	file >> bossJson;
	file.close();

	//基本ステータス
	object_ = std::make_unique<Object>();
	object_->Initialize(ModelManager::GetInstance()->GetModel(bossJson["name"]["directoryPath"], bossJson["name"]["modelname"]));

	maxHP_ = bossJson["name"]["maxHP"];
	HP_ = maxHP_;



	nlohmann::json& patternJson = bossJson["name"]["pattern"];

	//読み込んだパターン
	for (auto iterator = patternJson.begin(); iterator != patternJson.end(); ++iterator) {
		const std::string& name = iterator.key();
		const auto& stepArray = iterator.value();

		auto pattern = std::make_unique<BossPattern>();
		auto action = std::make_unique<BossAction>();

		//Actionを複数にするときに変える

		//ステップ読み込み
		std::vector<std::unique_ptr<BaseStep>> steps;
		for (const auto& stepJson : stepArray)
		{
			steps.push_back(ReadStepJson(stepJson["name"]["pattern"][name]));
		}
		action->SetSteps(move(steps));

		pattern->SetAction(std::move(action));

		patterns_.emplace(name, std::move(pattern));
	}
}

bool Boss::NextPattern() {

	bool isCollisionObjects = false;
	//ボス、プレイヤー間カプセル
	Capsule capsule{};
	capsule.axis.origin = transform_.translate;
	capsule.axis.diff = player_->GetTransform()->translate - transform_.translate;
	capsule.radius = colliders_->GetSphereColliders()[0].colliderSphere.radius;
	//プレイヤーとの間に邪魔なオブジェクトがあるか
	if (stage_->BossObstructed(capsule)) {
		//ある場合最も角度が緩やかで衝突しない角度にする
		for (float dir = 10.0f; dir < 180.0f;) {

			//-も含めて精査
			if (dir > 0.0f) {
				dir = -dir;
			} else {
				dir = -dir + 10.0f;
			}
			SRT playerTransform = *player_->GetTransform();

			capsule.axis.diff = player_->GetTransform()->translate - transform_.translate;
			capsule.axis.diff = capsule.axis.diff * MakeRotateYMatrix(std::numbers::pi_v<float> / 180 * dir);
			if (!stage_->BossObstructed(capsule)) {
				isCollisionObjects = true;
				break;
			}
		}
	}

	int8_t maxPriority = 0;

	float distance = Length(player_->GetTransform()->translate - transform_.translate);
	std::vector<std::string> patternNames;
	for (auto& pattern : patterns_) {
		PatternCondition condition = pattern.second->GetCondition();

		//優先度が同じ場合も通す
		if (condition.priority >= maxPriority) {
			//オブジェクト衝突を無視するか
			if (!condition.ignoreObstacles && isCollisionObjects) {
				continue;
			}

			//近距離判定
			if (condition.nearDistance && condition.nearDistance < distance) {
				continue;
			}
			//遠距離判定
			if (condition.farDistance && condition.farDistance > distance) {
				continue;
			}
			//少HP判定
			if (condition.minHpRate && condition.minHpRate > HP_ / maxHP_) {
				continue;
			}
			//多HP判定
			if (condition.maxHpRate && condition.maxHpRate < HP_ / maxHP_) {
				continue;
			}

			//優先度がより高い場合それまでの候補を消す
			if (condition.priority > maxPriority) {
				maxPriority = condition.priority;
				patternNames.clear();
			}
			//どれにも該当しないなら候補に加える
			patternNames.push_back(pattern.first);
		}
	}

	//空白のまま送る
	if (patternNames.empty()) {
		return false;
	} else if (patternNames.size() == 1) {
		patternName_ = patternNames[0];
	} else {
		patternName_ = patternNames[GameEngine::RandomInt(0, int(patternNames.size()) - 1)];
	}

	patterns_[patternName_]->Initialize(this);

	return true;
}

void Boss::SetNextState(std::unique_ptr<BaseBossState> state) {
	nextState_ = move(state);
}