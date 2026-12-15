#include "BombPool.h"

Bomb* BombPool::Acquire(SRT transform, float range, float maxLifeTime, CollisionID id, std::weak_ptr<Model> model, std::unique_ptr<BaseEvent> event) {

    for (auto& bomb : bombs_) {
        if (bomb->IsDead()) {

            bomb->Reset(transform, range, maxLifeTime, id, model, move(event));
            return bomb.get();
        }
    }
    return nullptr;
}

void BombPool::Initialize() {

    for (auto& bomb : bombs_) {
        bomb = std::make_unique<Bomb>();
        bomb->Initialize();
    }
}

void BombPool::Update() {

    for (auto& bomb : bombs_) {
        if (!bomb->IsDead()) {
            bomb->Update();
        }
    }
}

void BombPool::Draw() {

    for (auto& bomb : bombs_) {
        if (!bomb->IsDead()) {
            bomb->Draw();
        }
    }
}

void BombPool::OutputActiveColliders(std::list<const Colliders*>& colliders) {

    for (auto& bomb : bombs_) {
        if (!bomb->IsDead()) {
            colliders.push_back(bomb->GetColliders());
        }
    }
}