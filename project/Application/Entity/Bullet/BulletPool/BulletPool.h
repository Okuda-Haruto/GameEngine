#pragma once
#include "../Bullet.h"
#include <array>

class BulletPool {
private:
    static const int32_t kMaxPoolSize = 128;

    //弾丸数
    std::array<std::unique_ptr<Bullet>, kMaxPoolSize> bullets_;

public:

    //初期化
    void Initialize();
    
    //更新処理
    void Update();
    
    //描画処理
    void Draw();

    //弾丸の取得
    Bullet* Acquire(SRT transform, float speed, int32_t HP, float lifeTime, CollisionID id, Bullet::BulletMove bulletMove, std::weak_ptr<Model> model, std::unique_ptr<BaseEvent> event);

    //コライダー入力
    void OutputActiveColliders(std::list<const Colliders*>& colliders);
};