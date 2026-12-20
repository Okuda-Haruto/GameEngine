#pragma once
#include <string>
#include "GameCamera/GameCamera.h"
#include "DebugCamera.h"
#include "HUD/Target/Target.h"
#include "BackGround/BackGround.h"
#include "Effect/VoxelEffect/VoxelEffect.h"
#include "Entity/Player/Player.h"
#include "Entity/Boss/Boss.h"
#include "Entity/Bullet/BulletPool/BulletPool.h"
#include "Entity/Bomb/BombPool/BombPool.h"
#include "Entity/ShockWave/ShockWavePool/ShockWavePool.h"
#include "Entity/Explosion/ExplosionPool/ExplosionPool.h"
#include "Entity/Item/ItemPool/ItemPool.h"
#include "Entity/BreakObject/BreakObjectPool/BreakObjectPool.h"
#include "Entity/ColliderObject/ColliderObject.h"
#include "Event/Event.h"
#include "HUD/HUD.h"
#include "Option/Option.h"
#include "Menu/Menu.h"
#include "../StageManager.h"

#include "PrimitiveManager/PrimitiveCylinder.h"
#include "ParticleEmitter/ParticleEmitter.h"
#include "PrimitiveManager/PrimitiveRing.h"


//ステージ
class Stage {
protected:

	StageData data_;

	//メインカメラ
	std::shared_ptr<GameCamera> gameCamera_;
	bool isCameraChange_;
	
	//HUD用カメラ
	std::shared_ptr<Camera> hudCamera_;
	std::shared_ptr<DebugCamera> debugCamera_;

	//ロックオン照準
	std::unique_ptr<Target> target_;

	//背景
	std::unique_ptr<BackGround> backGround_;
	//接地、壁判定
	std::vector<Colliders> groundCollider_;
	//キャラクター
	std::unique_ptr<Player> player_;
	std::unique_ptr<Boss> boss_;
	//弾
	std::unique_ptr<BulletPool> bulletPool_;
	std::unique_ptr<BombPool> bombPool_;
	std::unique_ptr<ShockWavePool> shockWavePool_;
	std::unique_ptr<ExplosionPool> explosionPool_;

	//アイテム
	std::unique_ptr<ItemPool> itemPool_;

	//破壊可能オブジェクト
	std::unique_ptr<BreakObjectPool> breakObjectPool_;
	//接触判定オブジェクト
	std::vector<std::unique_ptr<ColliderObject>> colliderObjects_;

	std::unique_ptr<VoxelEffect> voxelEffect_;

	//情報表示
	std::unique_ptr<HUD> hud_;

	//入力
	std::shared_ptr<Input> input_;

	//メニュー画面
	std::unique_ptr<Menu> menu_;

	//光源	いつかは外部で管理したい
	std::shared_ptr<DirectionalLight> directionalLight_;
	DirectionalLightElement directionalLightElement_;
	std::shared_ptr<PointLight> pointLight_;
	PointLightElement pointLightElement_;

	std::unique_ptr<ParticleEmitter> particle_;
	std::unique_ptr<ParticleEmitter> particle_2_;
	std::unique_ptr<ParticleEmitter> particle_3_;
	std::unique_ptr<ParticleEmitter> particle_4_;
	std::unique_ptr<ParticleEmitter> particle_5_;
	std::unique_ptr<ParticleEmitter> particle_6_;

	std::unique_ptr<PrimitiveRing> ring_;
	SRT ringTransform_;
	Material ringMaterial_;

	const Vector3 kCylinderStartScale = { 1.5f,3.0f,1.5f };
	const Vector3 kCylinderEndScale = { 4.5f,0.0f,4.5f };

	std::unique_ptr<PrimitiveCylinder> cylinder_;
	SRT cylinderTransform_;
	Material cylinderMaterial_;
	const float kMaxCylinderTime_ = 0.6f;
	float cylinderTime_;

	std::string nextScene_;

	bool isEnd_ = false;
	bool isClear_ = false;
	bool isTutorial_ = false;

	int tutorialNum_;
public:

	~Stage();

	/// <summary>
	/// 初期化
	/// </summary>
	/// <param name="stageData">選択したステージ</param>
	/// <param name="input">入力</param>
	void Initialize(bool isTutorial, StageData stageData, std::shared_ptr<Input> input);

	/// <summary>
	/// 更新処理
	/// </summary>
	void Update();

	/// <summary>
	/// 描画処理
	/// </summary>
	void Draw();

	//HUD描画
	void DrawHUD();

	//衝突
	void Collision();

	bool BossObstructed(const Capsule& capsule);

	//コライダーを考慮した移動
	Vector3 MoveWithCollision(SphereCollider& collider, Vector3 velocity);

	//後でクォータニオンにしたい
	void AddBullet(SRT transform, float speed, int32_t HP, float lifeTime, CollisionID id, Bullet::BulletMove bulletMove, std::weak_ptr<Model> model, std::unique_ptr<BaseEvent> event = nullptr);
	void AddBomb(SRT transform, float range, float maxLifeTime, CollisionID id, std::weak_ptr<Model> model, std::unique_ptr<BaseEvent> event);
	void AddShockWave(SRT transform, float range, float maxLifeTime, CollisionID id, std::string textureFilePath);
	void AddItem(SRT transform);
	void AddBreakObject(SRT transform, float maxHP, std::weak_ptr<Model> model, std::unique_ptr<BaseEvent> event);

	void AddVoxelEffect(SRT transform, Vector3 velocity);

	void AddExplosion(SRT transform, float range, float maxLifeTime, CollisionID id, std::weak_ptr<Model> model);

	void BoxBreakEffect(Vector3 position);

	void SetDebugCamera(std::shared_ptr<DebugCamera> debugCamera) { debugCamera_ = debugCamera; gameCamera_->SetDebugCamera(debugCamera_); }

	const std::weak_ptr<GameCamera> GetGameCamera() { return gameCamera_; }
	const std::weak_ptr<DirectionalLight> GetDirectionalLight() { return directionalLight_; }
	const std::weak_ptr<PointLight> GetPointLight() { return pointLight_; }
	const std::weak_ptr<Camera> GetHUDCamera() { return hudCamera_; }
	Player* const GetPlayer() { return player_.get(); }
	Boss* const GetBoss() { return boss_.get(); }
	bool IsClear() const { return isClear_; }
	bool IsEnd() const { return isEnd_; }
	std::string GetNextScene() { return nextScene_; }

	void ClearColliderObjects() { colliderObjects_.clear(); }
	void ClearBreakObjects() { breakObjectPool_->Clear(); }

	void SetRingColorA(float a) { ringMaterial_.color.w = a; }

	void ChangeScene(std::string sceneName) {
		nextScene_ = sceneName; 
		isEnd_ = true;
	}
};