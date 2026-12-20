#pragma once
#include <memory>
#include <unordered_map>
#include <nlohmann/json.hpp>

#include "../BaseEntity.h"
#include "../Player/Player.h"
#include "../Entity/Bullet/Bullet.h"
#include "GameCamera/GameCamera.h"
#include "ParticleEmitter/ParticleEmitter.h"

#include "BossAction/BossAction.h"
#include "BossStep/BossStep.h"
#include "BossPattern/BossPattern.h"

#ifdef USE_IMGUI
#include <imgui.h>
#endif

std::unique_ptr<BaseStep> ReadStepJson(const nlohmann::json_abi_v3_12_0::json& stepJson);

std::vector<std::string> GetStepNameList();
std::unique_ptr<BaseStep> GetStep(std::string patternName);

class Stage;

class BaseBossState {
protected:
	Boss* boss_;
	Stage* stage_;

public:
	virtual void Initialize(Boss* boss, Stage* stage) = 0;
	virtual void Update() = 0;
};

class BossMoveState : public BaseBossState {
public:
	void Initialize(Boss* boss, Stage* stage) override;
	void Update() override;
};

class BossPatternExecutionState : public BaseBossState {
private:
	float lerpPositionTime_;
	float velocityStateTime_;

public:
	void Initialize(Boss* boss, Stage* stage) override;
	void Update() override;
};

class Boss : public BaseEntity
{
private:

	//ボス行動ステート
	std::unique_ptr<BaseBossState> state_;
	//次の行動ステート
	std::unique_ptr<BaseBossState> nextState_;

	float angle;

	//ターゲット用Sphere
	std::shared_ptr<Sphere> trackingSphere_;

	//体力
	float maxHP_;
	float HP_;

	//無敵時間
	const float kMaxInvincibleTime_ = 0.1f;

	std::shared_ptr<GameCamera> gameCamera_ = nullptr;

	std::unique_ptr<ParticleEmitter> damageParticle_ = nullptr;
	std::unique_ptr<ParticleEmitter> moveParticle_ = nullptr;

	Stage* stage_ = nullptr;
	Player* player_ = nullptr;

	//ボスの行動map
	std::unordered_map<std::string, std::unique_ptr<BossPattern>> patterns_;
	//map用パターン名
	std::string patternName_;

	bool isStartAnimation_ = false;

	//ロックオンする場合の相手の座標
	Vector3 lockOnPosition_;

	bool isAction_;

public:

	~Boss();

	//初期化
	void Initialize(std::string filePath, Stage* stage_, std::shared_ptr<GameCamera> gameCamera, Player* player, SRT startTransform);
	//更新
	void Update();
	//描画
	void Draw();

	void IsCollision(uint8_t targetId) override;

	//指定方向に向かせる
	void LookAngle(Vector3 diff);
	//前進移動
	void Move();
	//移動パーティクル
	void MoveParticle();

	void PatternMove(Vector3 velocity);

	SRT GetTransform() { return  transform_; }
	const SRT* GetPlayerTransform() { return player_->GetTransform(); }
	Vector3 GetVelocity() { return velocity_; }
	const Stage* GetStage() { return stage_; }
	const Player* GetPlayer() { return player_; }
	std::shared_ptr<Sphere> GetTrackingSphere() { return trackingSphere_; }
	std::shared_ptr<GameCamera> GetGameCamera() { return gameCamera_; }

	void SetTransform(SRT transform) { transform_ = transform; object_->SetTransform(transform_); }

	void SetCamera(std::weak_ptr<Camera> camera) { object_->SetCamera(camera); }

	void SetModel(std::weak_ptr<Model> model) { object_->Initialize(model); }

	void SetPatterns(std::string name, std::unique_ptr<BossPattern> pattern) { patterns_[name] = move(pattern); }
	std::string GetPatternName() const { return patternName_; }
	BossPattern* GetPattern() { return patterns_[patternName_].get(); }

	void SetDirectionalLight(std::shared_ptr<DirectionalLight> directionalLight) { object_->SetDirectionalLight(directionalLight); }
	void SetPointLight(std::shared_ptr<PointLight> pointLight) { object_->SetPointLight(pointLight); }

	void Damage(float damage) { HP_ -= damage; }

	bool IsDead() const { return HP_ <= 0; }

	bool IsStartAnimation() const { return isStartAnimation_; }

	void SetIsAction(bool isAction) { isAction_ = isAction; }
	bool IsAction() const { return isAction_; }

	void ShotBullet(Vector3 startPoint, Vector3 rotate, float speed, float lifeTime, Bullet::BulletMove bulletMove);
	void ShotBomb(Vector3 startPoint, Vector3 rotate, float speed, float lifeTime, float range, float bombLifeTime, float exprotionLifeTime, Bullet::BulletMove bulletMove);
	void ShotBox(Vector3 startPoint, Vector3 rotate, float speed, float lifeTime, float HP, Bullet::BulletMove bulletMove);
	void ShotShockWave(Vector3 startPoint, float length, float maxLifeTime);

	void EmitMoveParticle(SRT transform) { moveParticle_->Emit(transform); }

	//次のパターンの選出
	bool NextPattern();

	//次の行動ステート
	void SetNextState(std::unique_ptr<BaseBossState> state);

private:

	void ReadBossFile(std::string filePath);
};

