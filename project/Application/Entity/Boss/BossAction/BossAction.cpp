#include "BossAction.h"
#include "../Boss.h"

constexpr float kFPS = 1.0f / 60.0f;

void BossAction::Initialize(Boss* boss) {
	boss_ = boss;
	isEnd_ = false;
	stepIndex_ = 0;
}

void BossAction::Update() {
	if (!isEnd_) {

		if (stepIndex_ == steps_.size()) {
			isEnd_ = true;
		}

		if (waitTime_ > 0.0f) {
			waitTime_ -= kFPS;
		}

		if (isWaitStep_ && !boss_->IsAction()) {
			isWaitStep_ = false;
		}

		while (!GetIsStop() && stepIndex_ < steps_.size())
		{
			steps_[stepIndex_]->Activate(this);
			stepIndex_++;
		}
	}
}