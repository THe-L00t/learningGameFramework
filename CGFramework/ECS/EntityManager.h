#pragma once
#include "../CGFrameworkAPI.h"
#include "Entity.h"
#include "Component.h"
#include <unordered_map>
#include <vector>
#include <memory>
#include <typeindex>
#include <any>

namespace CG {

    /**
     * @brief Entity Manager
     *
     * Entity와 Component를 관리하는 매니저 클래스입니다.
     * 실무에서는 더 복잡한 Component Pool과 System을 사용합니다.
     */
    class CG_API EntityManager {
    public:
        static EntityManager& GetInstance() {
            static EntityManager instance;
            return instance;
        }

        /**
         * @brief Entity 생성
         */
        Entity CreateEntity();

        /**
         * @brief Entity 삭제
         */
        void DestroyEntity(Entity entity);

        /**
         * @brief Component 추가
         */
        template<typename T, typename... Args>
        T* AddComponent(Entity entity, Args&&... args) {
            static_assert(std::is_base_of<IComponent, T>::value, "T must inherit from IComponent");

            auto componentMap = GetComponentMap<T>();
            auto component = std::make_shared<T>(std::forward<Args>(args)...);
            (*componentMap)[entity] = component;
            return component.get();
        }

        /**
         * @brief Component 가져오기
         */
        template<typename T>
        T* GetComponent(Entity entity) {
            auto componentMap = GetComponentMap<T>();
            auto it = componentMap->find(entity);
            if (it != componentMap->end()) {
                return std::static_pointer_cast<T>(it->second).get();
            }
            return nullptr;
        }

        /**
         * @brief Component 제거
         */
        template<typename T>
        void RemoveComponent(Entity entity) {
            auto componentMap = GetComponentMap<T>();
            componentMap->erase(entity);
        }

        /**
         * @brief Component를 가지고 있는지 확인
         */
        template<typename T>
        bool HasComponent(Entity entity) {
            return GetComponent<T>(entity) != nullptr;
        }

        /**
         * @brief 특정 Component를 가진 모든 Entity 반환
         */
        template<typename T>
        std::vector<Entity> GetEntitiesWithComponent() {
            std::vector<Entity> entities;
            auto componentMap = GetComponentMap<T>();
            for (const auto& pair : *componentMap) {
                entities.push_back(pair.first);
            }
            return entities;
        }

        /**
         * @brief 모든 Entity 반환
         */
        const std::vector<Entity>& GetAllEntities() const { return m_Entities; }

    private:
        EntityManager() : m_NextEntityID(1) {}
        ~EntityManager() = default;
        EntityManager(const EntityManager&) = delete;
        EntityManager& operator=(const EntityManager&) = delete;

        template<typename T>
        std::unordered_map<Entity, std::shared_ptr<IComponent>>* GetComponentMap() {
            std::type_index typeIndex(typeid(T));
            if (m_ComponentMaps.find(typeIndex) == m_ComponentMaps.end()) {
                m_ComponentMaps[typeIndex] = std::make_unique<std::unordered_map<Entity, std::shared_ptr<IComponent>>>();
            }
            return m_ComponentMaps[typeIndex].get();
        }

        EntityID m_NextEntityID;
        std::vector<Entity> m_Entities;
        std::unordered_map<std::type_index, std::unique_ptr<std::unordered_map<Entity, std::shared_ptr<IComponent>>>> m_ComponentMaps;
    };

    // 편의성을 위한 매크로
    #define CG_ENTITY_MANAGER() CG::EntityManager::GetInstance()
}
