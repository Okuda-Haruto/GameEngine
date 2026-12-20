#include "BulletPool.h"

Bullet* BulletPool::Acquire(SRT transform, float speed, int32_t HP, float lifeTime, CollisionID id, Bullet::BulletMove bulletMove, std::weak_ptr<Model> model, std::unique_ptr<BaseEvent> event) {

    for (auto& bullet : bullets_) {
        if (bullet->IsDead()) {

            bullet->Reset(transform, speed, HP, lifeTime, id, bulletMove, model, move(event));
            return bullet.get();
        }
    }
    return nullptr;
}

void BulletPool::Initialize() {

    for (auto& bullet : bullets_) {
        bullet = std::make_unique<Bullet>();
        bullet->Initialize();
    }
}

void BulletPool::Update() {
    
    for (auto& bullet : bullets_) {
        if (!bullet->IsDead()) {
            bullet->Update();
        }
    }
}

void BulletPool::Draw() {

    for (auto& bullet : bullets_) {
        if (!bullet->IsDead()) {
            bullet->Draw();
        }
    }
}

void BulletPool::OutputActiveColliders(std::list<const Colliders*>& colliders) {

    for (auto& bullet : bullets_) {
        if (!bullet->IsDead()) {
            colliders.push_back(bullet->GetColliders());
        }
    }
}