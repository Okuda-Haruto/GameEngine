#pragma once
#include "../BreakObject.h"
#include <array>

class BreakObjectPool {
private:
    static const int32_t kMaxPoolSize = 128;

    //弾丸数
    std::array<std::unique_ptr<BreakObject>, kMaxPoolSize> breakObjects_;

public:

    //初期化
    void Initialize();

    //更新処理
    void Update();

    //描画処理
    void Draw();

    //弾丸の取得
    BreakObject* Acquire(SRT transform, float maxHP, std::weak_ptr<Model> model, std::unique_ptr<BaseEvent> event);

    //コライダー入力
    void OutputActiveColliders(std::list<const Colliders*>& colliders);

    void Clear();
};