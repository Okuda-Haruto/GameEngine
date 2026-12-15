#include "ShockWavePool.h"

ShockWave* ShockWavePool::Acquire(SRT transform, float range, float maxLifeTime, CollisionID id, int32_t textureIndex) {

    for (auto& bullet : bullets_) {
        if (bullet->IsDead()) {

            bullet->Reset(transform, range, maxLifeTime, id, textureIndex);
            return bullet.get();
        }
    }
    return nullptr;
}

void ShockWavePool::Initialize() {

    for (auto& bullet : bullets_) {
        bullet = std::make_unique<ShockWave>();
        bullet->Initialize();
    }
}

void ShockWavePool::Update() {

    for (auto& bullet : bullets_) {
        if (!bullet->IsDead()) {
            bullet->Update();
        }
    }
}

void ShockWavePool::Draw() {

    for (auto& bullet : bullets_) {
        if (!bullet->IsDead()) {
            bullet->Draw();
        }
    }
}

void ShockWavePool::OutputActiveColliders(std::list<const Colliders*>& colliders) {

    for (auto& bullet : bullets_) {
        if (!bullet->IsDead()) {
            colliders.push_back(bullet->GetColliders());
        }
    }
}