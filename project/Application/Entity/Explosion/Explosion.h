#pragma once
#include "../BaseEntity.h"
#include "PrimitiveManager/PrimitiveCylinder.h"

class Explosion : public BaseEntity {
private:
	static std::weak_ptr<Camera> camera_;

	float range_;

	float maxLifeTime_;
	float lifeTime_ = 0.0f;

	bool isDead = false;
public:
	//初期化
	void Initialize();

	void Reset(SRT transform, float range, float maxLifeTime, CollisionID id, std::weak_ptr<Model> model);
	//更新処理
	void Update();
	//描画処理
	void Draw();

	void IsCollision(uint8_t targetId) override;

	static void SetCamera(std::weak_ptr<Camera> camera) { camera_ = camera; }

	bool IsDead() { return isDead; }
};