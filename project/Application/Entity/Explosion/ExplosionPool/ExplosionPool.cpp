#include "ExplosionPool.h"

Explosion* ExplosionPool::Acquire(SRT transform, float range, float maxLifeTime, CollisionID id, std::weak_ptr<Model> model) {

    for (auto& bullet : bullets_) {
        if (bullet->IsDead()) {

            bullet->Reset(transform, range, maxLifeTime, id, model);
            return bullet.get();
        }
    }
    return nullptr;
}

void ExplosionPool::Initialize() {

    for (auto& bullet : bullets_) {
        bullet = std::make_unique<Explosion>();
        bullet->Initialize();
    }
}

void ExplosionPool::Update() {

    for (auto& bullet : bullets_) {
        if (!bullet->IsDead()) {
            bullet->Update();
        }
    }
}

void ExplosionPool::Draw() {

    for (auto& bullet : bullets_) {
        if (!bullet->IsDead()) {
            bullet->Draw();
        }
    }
}

void ExplosionPool::OutputActiveColliders(std::list<const Colliders*>& colliders) {

    for (auto& bullet : bullets_) {
        if (!bullet->IsDead()) {
            colliders.push_back(bullet->GetColliders());
        }
    }
}