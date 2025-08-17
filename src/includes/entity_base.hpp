#pragma once
#include <vector>
#include <memory>
#include "component_base.hpp"

class Entity {
public:
    std::vector<std::unique_ptr<Component>> components;

    template<typename T, typename... Args>
    T* AddComponent(Args&&... args) {
        auto comp = std::make_unique<T>(std::forward<Args>(args)...);
        T* ptr = comp.get();
        components.push_back(std::move(comp));
        return ptr;
    }

    template<typename T>
    T* GetComponent() {
        for (auto& comp : components) {
            if (auto casted = dynamic_cast<T*>(comp.get()))
                return casted;
        }
        return nullptr;
    }

    virtual void Update() {
        for (auto& comp : components)
            comp->Update(this);
    }

    virtual void Draw() {
        for (auto& comp : components)
            comp->Draw(this);
    }

    virtual ~Entity() = default;
};