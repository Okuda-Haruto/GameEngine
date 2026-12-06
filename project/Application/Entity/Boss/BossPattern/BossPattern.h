#pragma once
#include <optional>
#include <memory>

class BossAction;
class Boss;

//パターン条件
struct PatternCondition {
	//体力割合(1.0f~0.0f)
	std::optional<float> minHpRate;
	std::optional<float> maxHpRate;
	//プレイヤーとの距離(近い場合判定)
	std::optional<float> nearDistance;
	//プレイヤーとの距離(遠い場合判定)
	std::optional<float> farDistance;
	//プレイヤーとの間にオブジェクトが存在しても行動するか
	bool ignoreObstacles = false;

	//特定の部位が存在している場合
	//std::string partsName;

	//優先度(9~1)
	int8_t priority;
};

//ボスの行動パターン
class BossPattern {
private:
	Boss* boss_;
	//パターン条件
	PatternCondition condition_;
	//ボス行動
	std::unique_ptr<BossAction> action_;

	//終了
	bool isEnd_;
public:
	void Initialize(Boss* boss);
	void Update();

	bool IsEnd() const { return isEnd_; }

	//パターン条件
	PatternCondition GetCondition() const { return condition_; }
	void SetCondition(PatternCondition condition) { condition_ = condition; }

	//ボス行動
	BossAction* GetAction() const { return action_.get(); }
	void SetAction(std::unique_ptr<BossAction> action) { action_ = move(action); }
};