#include "../pch.h"
#include "EntityManager.h"

namespace CG {

    Entity EntityManager::CreateEntity() {
        Entity entity(m_NextEntityID++);
        m_Entities.push_back(entity);

        // 기본적으로 Transform Component 추가
        AddComponent<TransformComponent>(entity);
        AddComponent<TagComponent>(entity, "Entity");

        return entity;
    }

    void EntityManager::DestroyEntity(Entity entity) {
        // 모든 Component 제거
        for (auto& pair : m_ComponentMaps) {
            pair.second->erase(entity);
        }

        // Entity 리스트에서 제거
        m_Entities.erase(
            std::remove(m_Entities.begin(), m_Entities.end(), entity),
            m_Entities.end()
        );
    }
}
