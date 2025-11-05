#pragma once
#include "../CGFrameworkAPI.h"
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <memory>

namespace CG {

    class Mesh;
    class Shader;
    class Texture;

    /**
     * @brief Component 기본 인터페이스
     *
     * 모든 Component는 이 인터페이스를 상속합니다.
     * 실무에서는 Component를 POD(Plain Old Data) 구조체로 만드는 것이 일반적입니다.
     */
    struct CG_API IComponent {
        virtual ~IComponent() = default;
    };

    /**
     * @brief Transform Component
     *
     * 위치, 회전, 크기를 관리합니다.
     */
    struct CG_API TransformComponent : public IComponent {
        glm::vec3 Position = glm::vec3(0.0f);
        glm::quat Rotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
        glm::vec3 Scale = glm::vec3(1.0f);

        glm::mat4 GetModelMatrix() const;
        glm::vec3 GetForward() const;
        glm::vec3 GetRight() const;
        glm::vec3 GetUp() const;
    };

    /**
     * @brief Mesh Renderer Component
     *
     * 메시와 셰이더를 렌더링합니다.
     */
    struct CG_API MeshRendererComponent : public IComponent {
        std::shared_ptr<Mesh> MeshPtr;
        std::shared_ptr<Shader> ShaderPtr;
        std::shared_ptr<Texture> TexturePtr;
        glm::vec4 Color = glm::vec4(1.0f);
        bool CastShadows = true;
        bool ReceiveShadows = true;
    };

    /**
     * @brief Rigidbody Component (간단한 물리)
     *
     * 물리 시뮬레이션을 위한 컴포넌트입니다.
     */
    struct CG_API RigidbodyComponent : public IComponent {
        glm::vec3 Velocity = glm::vec3(0.0f);
        glm::vec3 Acceleration = glm::vec3(0.0f);
        float Mass = 1.0f;
        float Drag = 0.0f;
        bool UseGravity = true;
        bool IsKinematic = false;
    };

    /**
     * @brief Box Collider Component
     *
     * AABB 충돌 감지를 위한 컴포넌트입니다.
     */
    struct CG_API BoxColliderComponent : public IComponent {
        glm::vec3 Center = glm::vec3(0.0f);
        glm::vec3 Size = glm::vec3(1.0f);
        bool IsTrigger = false;
    };

    /**
     * @brief Tag Component
     *
     * Entity를 식별하기 위한 태그입니다.
     */
    struct CG_API TagComponent : public IComponent {
        std::string Tag;

        TagComponent() = default;
        TagComponent(const std::string& tag) : Tag(tag) {}
    };

    /**
     * @brief AI Component
     *
     * AI 상태와 데이터를 관리합니다.
     */
    struct CG_API AIComponent : public IComponent {
        float DetectionRange = 10.0f;
        float AttackRange = 2.0f;
        float MovementSpeed = 3.0f;
        float RunSpeed = 6.0f;

        glm::vec3 TargetPosition = glm::vec3(0.0f);
        bool HasTarget = false;

        // Professor AI용 데이터
        float FleeSpeed = 5.0f;
        float DropAssignmentCooldown = 5.0f;
        float LastDropTime = 0.0f;
    };
}
