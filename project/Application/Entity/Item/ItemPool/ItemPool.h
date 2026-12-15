#pragma once
#include "../Item.h"
#include <array>

class ItemPool {
private:
    static const int32_t kMaxPoolSize = 128;

    //弾丸数
    std::array<std::unique_ptr<Item>, kMaxPoolSize> items_;

public:

    //初期化
    void Initialize();

    //更新処理
    void Update();

    //描画処理
    void Draw();

    //弾丸の取得
    Item* Acquire(SRT transform, Player* player, std::weak_ptr<Model> model);

    //コライダー入力
    void OutputActiveColliders(std::list<const Colliders*>& colliders);
};