#include "ProfessorAI.h"
#include "GameManager.h"
#include <random>

namespace Game {

    static std::mt19937 s_RandomEngine;
    static std::uniform_real_distribution<float> s_RandomFloat(0.0f, 1.0f);

    // ===== ProfessorIdleState =====

    void ProfessorIdleState::OnEnter(CG::Entity entity) {
        m_IdleTimer = 2.0f + s_RandomFloat(s_RandomEngine) * 3.0f;
    }

    void ProfessorIdleState::OnUpdate(CG::Entity entity, float deltaTime) {
        m_IdleTimer -= deltaTime;

        // TODO: 플레이어 감지
        // 플레이어가 가까우면 Flee 상태로 전환

        // Idle 시간이 끝나면 Patrol 상태로
        if (m_IdleTimer <= 0.0f) {
            // StateMachine에서 상태 전환
            // (현재는 간단히 구현)
        }
    }

    // ===== ProfessorPatrolState =====

    void ProfessorPatrolState::OnEnter(CG::Entity entity) {
        m_PatrolRadius = 10.0f;
        auto* transform = CG_ENTITY_MANAGER().GetComponent<CG::TransformComponent>(entity);
        if (transform) {
            // 랜덤 목표 지점 설정
            float angle = s_RandomFloat(s_RandomEngine) * 3.14159f * 2.0f;
            float distance = s_RandomFloat(s_RandomEngine) * m_PatrolRadius;
            m_TargetPosition = transform->Position + glm::vec3(cos(angle) * distance, 0.0f, sin(angle) * distance);
        }
    }

    void ProfessorPatrolState::OnUpdate(CG::Entity entity, float deltaTime) {
        auto* transform = CG_ENTITY_MANAGER().GetComponent<CG::TransformComponent>(entity);
        auto* ai = CG_ENTITY_MANAGER().GetComponent<CG::AIComponent>(entity);
        if (!transform || !ai) return;

        // 목표 지점으로 이동
        glm::vec3 direction = glm::normalize(m_TargetPosition - transform->Position);
        transform->Position += direction * ai->MovementSpeed * deltaTime;

        // 목표 지점에 도달하면 Idle 상태로
        if (glm::distance(transform->Position, m_TargetPosition) < 1.0f) {
            // Idle로 전환
        }

        // TODO: 플레이어 감지 -> Flee 상태로
    }

    // ===== ProfessorFleeState =====

    void ProfessorFleeState::OnEnter(CG::Entity entity) {
        m_FleeTimer = 5.0f;
        m_DroppedAssignment = false;
    }

    void ProfessorFleeState::OnUpdate(CG::Entity entity, float deltaTime) {
        auto* transform = CG_ENTITY_MANAGER().GetComponent<CG::TransformComponent>(entity);
        auto* ai = CG_ENTITY_MANAGER().GetComponent<CG::AIComponent>(entity);
        if (!transform || !ai) return;

        // TODO: 플레이어 위치 가져오기
        // 플레이어 반대 방향으로 도망
        glm::vec3 playerPos(0.0f); // TODO: 실제 플레이어 위치
        glm::vec3 fleeDirection = glm::normalize(transform->Position - playerPos);
        transform->Position += fleeDirection * ai->FleeSpeed * deltaTime;

        // 도망 중 과제 떨어뜨리기 (한 번만)
        if (!m_DroppedAssignment && s_RandomFloat(s_RandomEngine) < 0.01f) {
            m_DroppedAssignment = true;
            // TODO: 과제 오브젝트 생성
        }

        m_FleeTimer -= deltaTime;
        if (m_FleeTimer <= 0.0f) {
            // Patrol 상태로 복귀
        }
    }

    void ProfessorFleeState::OnExit(CG::Entity entity) {
        // Flee 종료
    }

    // ===== ProfessorAI =====

    ProfessorAI::ProfessorAI()
        : m_IsCaught(false)
    {
    }

    ProfessorAI::~ProfessorAI() {
    }

    bool ProfessorAI::Initialize(const glm::vec3& startPosition) {
        m_StartPosition = startPosition;

        // Entity 생성
        m_Entity = CG_ENTITY_MANAGER().CreateEntity();
        auto* tag = CG_ENTITY_MANAGER().GetComponent<CG::TagComponent>(m_Entity);
        if (tag) {
            tag->Tag = "Professor";
        }

        // Transform 설정
        auto* transform = CG_ENTITY_MANAGER().GetComponent<CG::TransformComponent>(m_Entity);
        if (transform) {
            transform->Position = startPosition;
            transform->Scale = glm::vec3(1.0f, 2.0f, 1.0f); // 사람 크기
        }

        // AI Component 추가
        auto* ai = CG_ENTITY_MANAGER().AddComponent<CG::AIComponent>(m_Entity);
        ai->DetectionRange = 15.0f;
        ai->MovementSpeed = 3.0f;
        ai->FleeSpeed = 6.0f;

        // 메시 생성 (Cube로 대체)
        m_Mesh = CG::Mesh::CreateCube();

        // 기본 셰이더 생성 (인라인)
        m_Shader = std::make_shared<CG::Shader>();
        const char* vertexShader = R"(
            #version 330 core
            layout (location = 0) in vec3 aPos;
            layout (location = 1) in vec3 aNormal;

            uniform mat4 u_Model;
            uniform mat4 u_View;
            uniform mat4 u_Projection;

            out vec3 FragPos;
            out vec3 Normal;

            void main() {
                FragPos = vec3(u_Model * vec4(aPos, 1.0));
                Normal = mat3(transpose(inverse(u_Model))) * aNormal;
                gl_Position = u_Projection * u_View * u_Model * vec4(aPos, 1.0);
            }
        )";

        const char* fragmentShader = R"(
            #version 330 core
            out vec4 FragColor;

            in vec3 FragPos;
            in vec3 Normal;

            uniform vec3 u_Color;

            void main() {
                vec3 lightDir = normalize(vec3(0.5, 1.0, 0.3));
                float diff = max(dot(normalize(Normal), lightDir), 0.0);
                vec3 result = u_Color * (0.3 + diff * 0.7);
                FragColor = vec4(result, 1.0);
            }
        )";

        m_Shader->LoadFromSource(vertexShader, fragmentShader);

        // State Machine 설정
        m_StateMachine = std::make_unique<CG::StateMachine>(m_Entity);
        m_StateMachine->AddState("Idle", std::make_shared<ProfessorIdleState>());
        m_StateMachine->AddState("Patrol", std::make_shared<ProfessorPatrolState>());
        m_StateMachine->AddState("Flee", std::make_shared<ProfessorFleeState>());
        m_StateMachine->ChangeState("Idle");

        return true;
    }

    void ProfessorAI::Update(float deltaTime) {
        if (m_IsCaught) {
            return;
        }

        // State Machine 업데이트
        m_StateMachine->Update(deltaTime);
    }

    void ProfessorAI::Render(std::shared_ptr<CG::Camera> camera) {
        if (m_IsCaught) {
            return;
        }

        auto* transform = CG_ENTITY_MANAGER().GetComponent<CG::TransformComponent>(m_Entity);
        if (!transform) return;

        m_Shader->Bind();
        m_Shader->SetMat4("u_Model", transform->GetModelMatrix());
        m_Shader->SetMat4("u_View", camera->GetViewMatrix());
        m_Shader->SetMat4("u_Projection", camera->GetProjectionMatrix());
        m_Shader->SetVec3("u_Color", glm::vec3(0.8f, 0.3f, 0.3f)); // 빨간색

        m_Mesh->Draw(m_Shader);
    }

    glm::vec3 ProfessorAI::GetPosition() const {
        auto* transform = CG_ENTITY_MANAGER().GetComponent<CG::TransformComponent>(m_Entity);
        return transform ? transform->Position : glm::vec3(0.0f);
    }
}
