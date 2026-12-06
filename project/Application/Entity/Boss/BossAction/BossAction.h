#pragma once
#include <vector>
#include <optional>
#include <memory>
#include "Vector3.h"
#include "../BossStep/BossStep.h"

class BaseStep;
class Boss;

struct LerpPositionState {
	//開始地点
	Vector3 startVector;
	//終了地点
	Vector3 endVector;
	//補完時間
	float time;
	//補完タイプ
	int32_t type;
};
struct VelocityState {
	//速度
	Vector3 velocity;
	//時間
	float time;
};

//ボスのアクション
class BossAction {
private:
	Boss* boss_;
	//ボス行動ステップ
	std::vector<std::unique_ptr<BaseStep>> steps_;
	int stepIndex_;

	//待ち時間
	float waitTime_;
	//Step待ち
	bool isWaitStep_;
	//アニメーション待ち
	bool isWaitAnimation_;
	//ロックオン
	bool isLockOnPlayer_;

	//線形補完位置
	std::optional<LerpPositionState> lerpPosition_;
	//線形補完移動
	std::optional<VelocityState> velocityState_;

	//終了
	bool isEnd_;

public:
	void Initialize(Boss* boss);
	void Update();

	Boss* const GetBoss() { return boss_; }

	bool IsEnd() const { return isEnd_; }

	//ステップ
	std::vector<BaseStep*> GetSteps() {
		std::vector<BaseStep*> result;
		for (auto& step : steps_) {
			result.push_back(step.get());
		}
		return result;
	}

	void SetSteps(std::vector<std::unique_ptr<BaseStep>> steps) { steps_ = move(steps); }

	void PushBackStep(std::unique_ptr<BaseStep> step) { steps_.push_back(move(step)); };

	//待ち時間
	float GetWaitTime() const { return waitTime_; }
	void SetWaitTime(float time) { waitTime_ = time; }

	//Step待ち
	bool GetWaitStep() const { return isWaitStep_; }
	void SetWaitStep(bool isWaitStep) { isWaitStep_ = isWaitStep; }

	//アニメーション待ち
	bool GetWaitAnimation() const { return isWaitAnimation_; }
	void SetWaitAnimation(bool isWaitAnimation) { isWaitAnimation_ = isWaitAnimation; }

	//待ち状態か
	bool GetIsStop() const { return (waitTime_ > 0.0f || isWaitStep_ || isWaitAnimation_); }

	//プレイヤーをロックオン中か
	bool GetIsLockOnPlayer() const { return isLockOnPlayer_; }
	void SetIsLockOnPlayer(bool isLockOn) { isLockOnPlayer_ = isLockOn; }

	//線形補完位置
	std::optional<LerpPositionState> GetLerpPosition() const { return lerpPosition_; }
	void SetLerpPosition(LerpPositionState lerpPosition) { lerpPosition_ = lerpPosition; }
	void ResetLerpPosition() { lerpPosition_.reset(); }

	//線形補完移動
	std::optional<VelocityState> GetVelocityState() const { return velocityState_; }
	void SetVelocityState(VelocityState velocityState) { velocityState_ = velocityState; }
	void ResetVelocityState() { velocityState_.reset(); }
};