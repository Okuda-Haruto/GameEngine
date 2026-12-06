#include "BossPattern.h"
#include "../BossAction/BossAction.h"

void BossPattern::Initialize(Boss* boss){
	boss_ = boss; 
	isEnd_ = false;
	action_->Initialize(boss); 
}

void BossPattern::Update() {
	action_->Update();

	isEnd_ = action_->IsEnd();
}