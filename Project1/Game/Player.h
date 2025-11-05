#pragma once
#include <CGFramework/framework.h>
#include <memory>

namespace Game {

    /**
     * @brief Player 클래스
     *
     * 1인칭 플레이어 컨트롤러
     * - WASD 이동
     * - Shift 달리기
     * - 마우스 시점 회전
     */
    class Player {
    public:
        Player();
        ~Player();

        bool Initialize(std::shared_ptr<CG::Camera> camera);
        void Update(float deltaTime);

        glm::vec3 GetPosition() const;
        glm::vec3 GetForward() const;

        std::shared_ptr<CG::Camera> GetCamera() const { return m_Camera; }

    private:
        void HandleMovement(float deltaTime);
        void HandleMouseLook();

        CG::Entity m_Entity;
        std::shared_ptr<CG::Camera> m_Camera;

        float m_WalkSpeed;
        float m_RunSpeed;
        float m_CurrentSpeed;

        bool m_FirstMouse;
        glm::vec2 m_LastMousePos;
    };
}
