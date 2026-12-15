#include "ItemPool.h"

Item* ItemPool::Acquire(SRT transform, Player* player, std::weak_ptr<Model> model) {

    for (auto& item : items_) {
        if (item->IsDead()) {

            item->Reset(transform, player, model);
            return item.get();
        }
    }
    return nullptr;
}

void ItemPool::Initialize() {

    for (auto& item : items_) {
        item = std::make_unique<Item>();
        item->Initialize();
    }
}

void ItemPool::Update() {

    for (auto& item : items_) {
        if (!item->IsDead()) {
            item->Update();
        }
    }
}

void ItemPool::Draw() {

    for (auto& item : items_) {
        if (!item->IsDead()) {
            item->Draw();
        }
    }
}

void ItemPool::OutputActiveColliders(std::list<const Colliders*>& colliders) {

    for (auto& item : items_) {
        if (!item->IsDead()) {
            colliders.push_back(item->GetColliders());
        }
    }
}