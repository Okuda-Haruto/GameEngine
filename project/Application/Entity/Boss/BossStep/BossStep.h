#pragma once
#include <nlohmann/json.hpp>
#include "Vector3.h"

#ifdef USE_IMGUI
#include <imgui.h>
#endif

class BossAction;

//1つ単位の行動
class BaseStep {
private:

public:
	virtual void Activate(BossAction* action) = 0;
	virtual nlohmann::json WriteStep() = 0;
	virtual void ReadStep(const nlohmann::json_abi_v3_12_0::json& stepJson) = 0;
	virtual void EditorItem() = 0;
	virtual std::string GetName() = 0;
};

//指定時間待つ
class Step_WaitTime : public BaseStep {
private:
	float time_;
public:
	void Initialize(float time) { time_ = time; }
	void Activate(BossAction* action) override;

	nlohmann::json WriteStep() override {
		return{
			{ "step","Step_WaitTime" },
			{ "time",time_ },
		};
	}

	void ReadStep(const nlohmann::json_abi_v3_12_0::json& stepJson) override {
		Initialize(stepJson["time"]);
	}

	void EditorItem() override {
#ifdef USE_IMGUI
		ImGui::DragFloat("指定時間", &time_);
#endif
	}
	std::string GetName() override {
		return "Step_WaitTime";
	}
};
//他同時進行中のステップが終わるまで待つ
class Step_WaitStep : public BaseStep {
private:

public:
	void Activate(BossAction* action) override;

	nlohmann::json WriteStep() override {
		return{
			{ "step","Step_WaitStep" },
		};
	}

	void ReadStep(const nlohmann::json_abi_v3_12_0::json& stepJson) override {

	}

	void EditorItem() override {

	}
	std::string GetName() override {
		return "Step_WaitStep";
	}
};
//アニメーション終了まで待つ
class Step_WaitAnimation : public BaseStep {
private:

public:
	void Activate(BossAction* action) override;

	nlohmann::json WriteStep() override {
		return{
			{ "step","Step_WaitAnimation" },
		};
	}

	void ReadStep(const nlohmann::json_abi_v3_12_0::json& stepJson) override {

	}

	void EditorItem() override {

	}
	std::string GetName() override {
		return "Step_WaitAnimation";
	}
};

//指定時間で指定位置に移動する
class Step_MoveFixedPositionTime : public BaseStep {
private:
	Vector3 position_;
	float time_;
public:
	void Initialize(Vector3 position, float time) { position_ = position;  time_ = time; }
	void Activate(BossAction* action) override;

	nlohmann::json WriteStep() override {
		return{
			{ "step","Step_MoveFixedPositionTime" },
			{ "position",
				{
					{ "x",position_.x },
					{ "y",position_.y },
					{ "z",position_.z },
				}
			},
			{ "time",time_ },
		};
	}

	void ReadStep(const nlohmann::json_abi_v3_12_0::json& stepJson) override {
		Initialize(Vector3{
				stepJson["position"]["x"],
				stepJson["position"]["y"],
				stepJson["position"]["z"],
			},
			stepJson["time"]);
	}

	void EditorItem() override {
#ifdef USE_IMGUI
		ImGui::DragFloat3("指定位置", &position_.x);
		ImGui::DragFloat("指定時間", &time_);
#endif
	}
	std::string GetName() override {
		return "Step_MoveFixedPositionTime";
	}
};
//指定速度で指定位置に移動する
class Step_MoveFixedPositionSpeed : public BaseStep {
private:
	float speed_;
	Vector3 position_;
public:
	void Initialize(float speed, Vector3 position) { speed_ = speed; position_ = position; }
	void Activate(BossAction* action) override;

	nlohmann::json WriteStep() override {
		return{
			{ "step","Step_MoveFixedPositionSpeed" },
			{ "speed",speed_ },
			{ "position",
				{
					{ "x",position_.x },
					{ "y",position_.y },
					{ "z",position_.z },
				}
			},
		};
	}

	void ReadStep(const nlohmann::json_abi_v3_12_0::json& stepJson) override {
		Initialize(stepJson["speed"],
			Vector3{
				stepJson["position"]["x"],
				stepJson["position"]["y"],
				stepJson["position"]["z"],
			});
	}

	void EditorItem() override {
#ifdef USE_IMGUI
		ImGui::DragFloat("指定速度", &speed_);
		ImGui::DragFloat3("指定位置", &position_.x);
#endif
	}
	std::string GetName() override {
		return "Step_MoveFixedPositionSpeed";
	}
};
//指定速度で移動する
class Step_MoveFixedVelocity : public BaseStep {
private:
	Vector3 velocity_;
	float time_;
public:
	void Initialize(Vector3 velocity, float time) { velocity_ = velocity;  time_ = time; }
	void Activate(BossAction* action) override;

	nlohmann::json WriteStep() override {
		return{
			{ "step","Step_MoveFixedVelocity" },
			{ "velocity",
				{
					{ "x",velocity_.x },
					{ "y",velocity_.y },
					{ "z",velocity_.z },
				}
			},
			{ "time",time_ },
		};
	}

	void ReadStep(const nlohmann::json_abi_v3_12_0::json& stepJson) override {
		Initialize(Vector3{
				stepJson["velocity"]["x"],
				stepJson["velocity"]["y"],
				stepJson["velocity"]["z"],
			},
			stepJson["time"]);
	}
	void EditorItem() override {
#ifdef USE_IMGUI
		ImGui::DragFloat3("指定速度", &velocity_.x);
		ImGui::DragFloat("指定時間", &time_);
#endif
	}
	std::string GetName() override {
		return "Step_MoveFixedVelocity";
	}
};
//向いてる方向に移動する
class Step_MoveFront : public BaseStep {
private:
	float speed_;
	float time_;
public:
	void Initialize(float speed, float time) { speed_ = speed;  time_ = time; }
	void Activate(BossAction* action) override;

	nlohmann::json WriteStep() override {
		return{
			{ "step","Step_MoveFront" },
			{ "speed",speed_ },
			{ "time",time_ },
		};
	}

	void ReadStep(const nlohmann::json_abi_v3_12_0::json& stepJson) override {
		Initialize(stepJson["speed"], stepJson["time"]);
	}
	void EditorItem() override {
#ifdef USE_IMGUI
		ImGui::DragFloat("指定速度", &speed_);
		ImGui::DragFloat("指定時間", &time_);
#endif
	}
	std::string GetName() override {
		return "Step_MoveFront";
	}
};
//LockOn対象に向けて移動する
class Step_MoveToLockOn : public BaseStep {
private:
	float speed_;
	float time_;
public:
	void Initialize(float speed, float time) { speed_ = speed;  time_ = time; }
	void Activate(BossAction* action) override;

	nlohmann::json WriteStep() override {
		return{
			{ "step","Step_MoveToLockOn" },
			{ "speed",speed_ },
			{ "time",time_ },
		};
	}

	void ReadStep(const nlohmann::json_abi_v3_12_0::json& stepJson) override {
		Initialize(stepJson["speed"], stepJson["time"]);
	}
	void EditorItem() override {
#ifdef USE_IMGUI
		ImGui::DragFloat("指定速度", &speed_);
		ImGui::DragFloat("指定時間", &time_);
#endif
	}
	std::string GetName() override {
		return "Step_MoveToLockOn";
	}
};

//プレイヤーをロックオンする
class Step_LockOnPlayer : public BaseStep {
private:

public:
	void Activate(BossAction* action) override;

	nlohmann::json WriteStep() override {
		return{
			{ "step","Step_LockOnPlayer" },
		};
	}

	void ReadStep(const nlohmann::json_abi_v3_12_0::json& stepJson) override {

	}
	void EditorItem() override {

	}
	std::string GetName() override {
		return "Step_LockOnPlayer";
	}
};
//ロックオン解除
class Step_LockOnRelease : public BaseStep {
private:

public:
	void Activate(BossAction* action) override;

	nlohmann::json WriteStep() override {
		return{
			{ "step","Step_LockOnRelease" },
		};
	}

	void ReadStep(const nlohmann::json_abi_v3_12_0::json& stepJson) override {

	}
	void EditorItem() override {

	}
	std::string GetName() override {
		return "Step_LockOnRelease";
	}
};

//向いてる方向に弾発射
class Step_ShotBulletToFront : public BaseStep {
private:
	float spread_;
	float speed_;
	float lifeTime_;
	int32_t bulletType_;
public:
	void Initialize(float spread, float speed, float lifeTime) { spread_ = spread; speed_ = speed; lifeTime_ = lifeTime; }
	void Activate(BossAction* action) override;

	nlohmann::json WriteStep() override {
		return{
			{ "step","Step_ShotBulletToFront" },
			{ "spread",spread_ },
			{ "speed",speed_ },
			{ "lifeTime",lifeTime_ },
		};
	}

	void ReadStep(const nlohmann::json_abi_v3_12_0::json& stepJson) override {
		Initialize(stepJson["spread"], stepJson["speed"], stepJson["lifeTime"]);
	}
	void EditorItem() override {
#ifdef USE_IMGUI
		ImGui::DragFloat("拡散角度", &spread_);
		ImGui::DragFloat("指定速度", &speed_);
		ImGui::DragFloat("指定時間", &lifeTime_);
#endif
	}
	std::string GetName() override {
		return "Step_ShotBulletToFront";
	}
};

//ターゲットに対して弾発射
class Step_ShotBulletToTarget : public BaseStep {
private:
	float spread_;
	float speed_;
	float lifeTime_;
	int32_t bulletType_;
public:
	void Initialize(float spread, float speed, float lifeTime) { spread_ = spread; speed_ = speed; lifeTime_ = lifeTime; }
	void Activate(BossAction* action) override;

	nlohmann::json WriteStep() override {
		return{
			{ "step","Step_ShotBulletToTarget" },
			{ "spread",spread_ },
			{ "speed",speed_ },
			{ "lifeTime",lifeTime_ },
		};
	}

	void ReadStep(const nlohmann::json_abi_v3_12_0::json& stepJson) override {
		Initialize(stepJson["spread"], stepJson["speed"], stepJson["lifeTime"]);
	}
	void EditorItem() override {
#ifdef USE_IMGUI
		ImGui::DragFloat("拡散角度", &spread_);
		ImGui::DragFloat("指定速度", &speed_);
		ImGui::DragFloat("指定時間", &lifeTime_);
#endif
	}
	std::string GetName() override {
		return "Step_ShotBulletToTarget";
	}
};

//ターゲットに対して爆弾投射
class Step_ThrowBombToTarget : public BaseStep {
private:
	float lifeTime_;
	int32_t bulletType_;
public:
	void Initialize(float lifeTime) { lifeTime_ = lifeTime; }
	void Activate(BossAction* action) override;

	nlohmann::json WriteStep() override {
		return{
			{ "step","Step_ThrowBombToTarget" },
			{ "lifeTime",lifeTime_ },
		};
	}

	void ReadStep(const nlohmann::json_abi_v3_12_0::json& stepJson) override {
		Initialize(stepJson["lifeTime"]);
	}
	void EditorItem() override {
#ifdef USE_IMGUI
		ImGui::DragFloat("指定時間", &lifeTime_);
#endif
	}
	std::string GetName() override {
		return "Step_ThrowBombToTarget";
	}
};


//ターゲットに対して箱投射
class Step_ThrowBoxToTarget : public BaseStep {
private:
	float lifeTime_;
	int32_t bulletType_;
public:
	void Initialize(float lifeTime) { lifeTime_ = lifeTime; }
	void Activate(BossAction* action) override;

	nlohmann::json WriteStep() override {
		return{
			{ "step","Step_ThrowBoxToTarget" },
			{ "lifeTime",lifeTime_ },
		};
	}

	void ReadStep(const nlohmann::json_abi_v3_12_0::json& stepJson) override {
		Initialize(stepJson["lifeTime"]);
	}
	void EditorItem() override {
#ifdef USE_IMGUI
		ImGui::DragFloat("指定時間", &lifeTime_);
#endif
	}
	std::string GetName() override {
		return "Step_ThrowBoxToTarget";
	}
};

//地面に衝撃波を出す
class Step_ShockWave : public BaseStep {
private:
	float length_;
	float maxLifeTime_;
public:
	void Initialize(float length, float maxLifeTime) { length_ = length; maxLifeTime_ = maxLifeTime; }
	void Activate(BossAction* action) override;

	nlohmann::json WriteStep() override {
		return{
			{ "step","Step_ShockWave" },
			{ "length",length_ },
			{ "maxLifeTime",maxLifeTime_ },
		};
	}

	void ReadStep(const nlohmann::json_abi_v3_12_0::json& stepJson) override {
		Initialize(stepJson["spread"], stepJson["speed"]);
	}
	void EditorItem() override {
#ifdef USE_IMGUI
		ImGui::DragFloat("拡散角度", &length_);
		ImGui::DragFloat("指定速度", &maxLifeTime_);
#endif
	}
	std::string GetName() override {
		return "Step_ShockWave";
	}
};