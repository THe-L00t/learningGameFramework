#include "Player.h"

namespace Game {

    Player::Player()
        : m_WalkSpeed(5.0f)
        , m_RunSpeed(10.0f)
        , m_CurrentSpeed(5.0f)
        , m_FirstMouse(true)
        , m_LastMousePos(0.0f)
    {
    }

    Player::~Player() {
    }

    bool Player::Initialize(std::shared_ptr<CG::Camera> camera) {
        m_Camera = camera;

        // Entity 생성
        m_Entity = CG_ENTITY_MANAGER().CreateEntity();
        auto* tag = CG_ENTITY_MANAGER().GetComponent<CG::TagComponent>(m_Entity);
        if (tag) {
            tag->Tag = "Player";
        }

        // 카메라 초기 설정
        m_Camera->SetPosition(glm::vec3(0.0f, 1.7f, 5.0f)); // 눈높이
        m_Camera->SetMouseSensitivity(0.15f);
        m_Camera->SetMovementSpeed(m_WalkSpeed);

        // 커서 숨기기
        CG_APP().GetWindow()->ShowCursor(false);
        CG_APP().GetWindow()->CenterCursor();

        return true;
    }

    void Player::Update(float deltaTime) {
        HandleMovement(deltaTime);
        HandleMouseLook();
    }

    void Player::HandleMovement(float deltaTime) {
        // 달리기 체크
        bool isRunning = CG_INPUT().IsKeyPressed(CG::KeyCode::LeftShift);
        m_CurrentSpeed = isRunning ? m_RunSpeed : m_WalkSpeed;
        m_Camera->SetMovementSpeed(m_CurrentSpeed);

        // 이동 입력
        if (CG_INPUT().IsKeyPressed(CG::KeyCode::W)) {
            m_Camera->ProcessKeyboard(CG::CameraMovement::Forward, deltaTime);
        }
        if (CG_INPUT().IsKeyPressed(CG::KeyCode::S)) {
            m_Camera->ProcessKeyboard(CG::CameraMovement::Backward, deltaTime);
        }
        if (CG_INPUT().IsKeyPressed(CG::KeyCode::A)) {
            m_Camera->ProcessKeyboard(CG::CameraMovement::Left, deltaTime);
        }
        if (CG_INPUT().IsKeyPressed(CG::KeyCode::D)) {
            m_Camera->ProcessKeyboard(CG::CameraMovement::Right, deltaTime);
        }

        // 위/아래 이동 (디버그용)
        if (CG_INPUT().IsKeyPressed(CG::KeyCode::Space)) {
            m_Camera->ProcessKeyboard(CG::CameraMovement::Up, deltaTime * 0.5f);
        }
        if (CG_INPUT().IsKeyPressed(CG::KeyCode::LeftCtrl)) {
            m_Camera->ProcessKeyboard(CG::CameraMovement::Down, deltaTime * 0.5f);
        }

        // Entity Transform 업데이트
        auto* transform = CG_ENTITY_MANAGER().GetComponent<CG::TransformComponent>(m_Entity);
        if (transform) {
            transform->Position = m_Camera->GetPosition();
        }
    }

    void Player::HandleMouseLook() {
        glm::vec2 mouseDelta = CG_INPUT().GetMouseDelta();

        if (m_FirstMouse) {
            m_FirstMouse = false;
            return;
        }

        // Y축 반전 (일반적인 FPS 컨트롤)
        m_Camera->ProcessMouseMovement(mouseDelta.x, -mouseDelta.y);

        // 커서를 중앙으로 유지
        CG_APP().GetWindow()->CenterCursor();
    }

    glm::vec3 Player::GetPosition() const {
        return m_Camera->GetPosition();
    }

    glm::vec3 Player::GetForward() const {
        return m_Camera->GetFront();
    }
}
