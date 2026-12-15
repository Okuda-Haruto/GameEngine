#pragma once
#include "../ShockWave.h"
#include <array>

class ShockWavePool {
private:
    static const int32_t kMaxPoolSize = 128;

    //弾丸数
    std::array<std::unique_ptr<ShockWave>, kMaxPoolSize> bullets_;

public:

    //初期化
    void Initialize();

    //更新処理
    void Update();

    //描画処理
    void Draw();

    //弾丸の取得
    ShockWave* Acquire(SRT transform, float range, float maxLifeTime, CollisionID id, int32_t textureIndex);

    //コライダー入力
    void OutputActiveColliders(std::list<const Colliders*>& colliders);
};