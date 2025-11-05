#pragma once
#include "../CGFrameworkAPI.h"
#include <cstdint>

namespace CG {

    /**
     * @brief Entity ID 타입
     *
     * 실무에서는 Entity를 단순한 ID로 관리하는 것이 일반적입니다.
     * ECS 패턴에서 Entity는 Component들의 컨테이너 역할만 합니다.
     */
    using EntityID = uint64_t;

    /**
     * @brief 유효하지 않은 Entity ID
     */
    constexpr EntityID INVALID_ENTITY = 0;

    /**
     * @brief Entity 클래스
     *
     * ECS(Entity Component System) 패턴의 Entity입니다.
     * Entity는 데이터를 가지지 않고, Component들을 참조하는 ID만 가집니다.
     */
    class CG_API Entity {
    public:
        Entity() : m_ID(INVALID_ENTITY) {}
        explicit Entity(EntityID id) : m_ID(id) {}

        inline EntityID GetID() const { return m_ID; }
        inline bool IsValid() const { return m_ID != INVALID_ENTITY; }

        bool operator==(const Entity& other) const { return m_ID == other.m_ID; }
        bool operator!=(const Entity& other) const { return m_ID != other.m_ID; }
        bool operator<(const Entity& other) const { return m_ID < other.m_ID; }

    private:
        EntityID m_ID;
    };
}

// std::hash 특수화 (unordered_map에서 사용하기 위함)
namespace std {
    template<>
    struct hash<CG::Entity> {
        size_t operator()(const CG::Entity& entity) const {
            return hash<CG::EntityID>()(entity.GetID());
        }
    };
}
