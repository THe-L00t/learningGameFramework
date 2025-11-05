#pragma once
#include <CGFramework/framework.h>
#include <memory>

namespace Game {

    class GameManager;

    /**
     * @brief Professor AI States
     */
    class ProfessorIdleState : public CG::IState {
    public:
        void OnEnter(CG::Entity entity) override;
        void OnUpdate(CG::Entity entity, float deltaTime) override;
        std::string GetName() const override { return "Idle"; }

    private:
        float m_IdleTimer;
    };

    class ProfessorPatrolState : public CG::IState {
    public:
        void OnEnter(CG::Entity entity) override;
        void OnUpdate(CG::Entity entity, float deltaTime) override;
        std::string GetName() const override { return "Patrol"; }

    private:
        glm::vec3 m_TargetPosition;
        float m_PatrolRadius;
    };

    class ProfessorFleeState : public CG::IState {
    public:
        void OnEnter(CG::Entity entity) override;
        void OnUpdate(CG::Entity entity, float deltaTime) override;
        void OnExit(CG::Entity entity) override;
        std::string GetName() const override { return "Flee"; }

    private:
        float m_FleeTimer;
        bool m_DroppedAssignment;
    };

    /**
     * @brief Professor AI
     *
     * FSM을 사용한 교수님 AI
     * - Idle: 대기
     * - Patrol: 순찰
     * - Flee: 도망 (플레이어가 가까이 오면)
     */
    class ProfessorAI {
    public:
        ProfessorAI();
        ~ProfessorAI();

        bool Initialize(const glm::vec3& startPosition);
        void Update(float deltaTime);
        void Render(std::shared_ptr<CG::Camera> camera);

        CG::Entity GetEntity() const { return m_Entity; }
        glm::vec3 GetPosition() const;

        bool IsCaught() const { return m_IsCaught; }
        void SetCaught(bool caught) { m_IsCaught = caught; }

    private:
        CG::Entity m_Entity;
        std::unique_ptr<CG::StateMachine> m_StateMachine;
        std::shared_ptr<CG::Mesh> m_Mesh;
        std::shared_ptr<CG::Shader> m_Shader;

        glm::vec3 m_StartPosition;
        bool m_IsCaught;
    };
}
