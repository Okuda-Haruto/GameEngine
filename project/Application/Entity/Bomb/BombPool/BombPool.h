#pragma once
#include "../Bomb.h"
#include <array>

class BombPool {
private:
    static const int32_t kMaxPoolSize = 128;

    //弾丸数
    std::array<std::unique_ptr<Bomb>, kMaxPoolSize> bombs_;

public:

    //初期化
    void Initialize();

    //更新処理
    void Update();

    //描画処理
    void Draw();

    //弾丸の取得
    Bomb* Acquire(SRT transform, float range, float maxLifeTime, CollisionID id, std::weak_ptr<Model> model, std::unique_ptr<BaseEvent> event);

    //コライダー入力
    void OutputActiveColliders(std::list<const Colliders*>& colliders);
};