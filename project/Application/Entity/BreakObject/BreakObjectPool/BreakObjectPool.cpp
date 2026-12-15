#include "BreakObjectPool.h"

BreakObject* BreakObjectPool::Acquire(SRT transform, float maxHP, std::weak_ptr<Model> model, std::unique_ptr<BaseEvent> event) {

    for (auto& breakObject : breakObjects_) {
        if (breakObject->IsDead()) {

            breakObject->Reset(transform, maxHP, model, move(event));
            return breakObject.get();
        }
    }
    return nullptr;
}

void BreakObjectPool::Initialize() {

    for (auto& breakObject : breakObjects_) {
        breakObject = std::make_unique<BreakObject>();
        breakObject->Initialize();
    }
}

void BreakObjectPool::Update() {

    for (auto& breakObject : breakObjects_) {
        if (!breakObject->IsDead()) {
            breakObject->Update();
        }
    }
}

void BreakObjectPool::Draw() {

    for (auto& breakObject : breakObjects_) {
        if (!breakObject->IsDead()) {
            breakObject->Draw();
        }
    }
}

void BreakObjectPool::OutputActiveColliders(std::list<const Colliders*>& colliders) {

    for (auto& breakObject : breakObjects_) {
        if (!breakObject->IsDead()) {
            colliders.push_back(breakObject->GetColliders());
        }
    }
}

void BreakObjectPool::Clear() {
    for (auto& object : breakObjects_) {
        object->SetIsDead(true);
    }
}