#include "PhoneUI.h"
#include <GL/glew.h>

namespace Game {

    PhoneUI::PhoneUI()
        : m_CurrentScreen(PhoneScreen::Closed)
        , m_PhoneViewport(0.0f)
    {
    }

    PhoneUI::~PhoneUI() {
    }

    bool PhoneUI::Initialize() {
        // 쿼드 메시 생성
        m_QuadMesh = CG::Mesh::CreateQuad();

        // UI 셰이더 생성
        m_UIShader = std::make_shared<CG::Shader>();
        const char* vertexShader = R"(
            #version 330 core
            layout (location = 0) in vec3 aPos;
            layout (location = 2) in vec2 aTexCoords;

            out vec2 TexCoords;

            uniform mat4 u_Transform;

            void main() {
                TexCoords = aTexCoords;
                gl_Position = u_Transform * vec4(aPos.x, aPos.y, 0.0, 1.0);
            }
        )";

        const char* fragmentShader = R"(
            #version 330 core
            out vec4 FragColor;
            in vec2 TexCoords;

            uniform vec3 u_Color;
            uniform float u_Alpha;

            void main() {
                // 간단한 그라디언트
                vec3 color = mix(u_Color * 0.5, u_Color, TexCoords.y);
                FragColor = vec4(color, u_Alpha);
            }
        )";

        m_UIShader->LoadFromSource(vertexShader, fragmentShader);

        // 뷰포트 설정 (우측 하단, 300x400 픽셀)
        m_PhoneViewport = glm::vec4(1280 - 320, 20, 300, 400);

        return true;
    }

    void PhoneUI::Update(float deltaTime) {
        // P 키로 핸드폰 토글
        if (CG_INPUT().IsKeyJustPressed(CG::KeyCode::P)) {
            Toggle();
        }

        // 화면 전환 (1: 맵, 2: 과제)
        if (IsOpen()) {
            if (CG_INPUT().IsKeyJustPressed(CG::KeyCode::Num1)) {
                m_CurrentScreen = PhoneScreen::Map;
            }
            if (CG_INPUT().IsKeyJustPressed(CG::KeyCode::Num2)) {
                m_CurrentScreen = PhoneScreen::Assignment;
            }
        }
    }

    void PhoneUI::Render() {
        if (!IsOpen()) {
            return;
        }

        // 현재 뷰포트 저장
        GLint oldViewport[4];
        glGetIntegerv(GL_VIEWPORT, oldViewport);

        // 핸드폰 뷰포트 설정
        glViewport(static_cast<int>(m_PhoneViewport.x),
                  static_cast<int>(m_PhoneViewport.y),
                  static_cast<int>(m_PhoneViewport.z),
                  static_cast<int>(m_PhoneViewport.w));

        // Depth test 비활성화 (UI는 항상 위에)
        glDisable(GL_DEPTH_TEST);

        // 배경 렌더링
        RenderPhoneBackground();

        // 화면별 렌더링
        switch (m_CurrentScreen) {
        case PhoneScreen::Map:
            RenderMapScreen();
            break;
        case PhoneScreen::Assignment:
            RenderAssignmentScreen();
            break;
        }

        // Depth test 다시 활성화
        glEnable(GL_DEPTH_TEST);

        // 뷰포트 복원
        glViewport(oldViewport[0], oldViewport[1], oldViewport[2], oldViewport[3]);
    }

    void PhoneUI::RenderPhoneBackground() {
        m_UIShader->Bind();

        glm::mat4 transform = glm::mat4(1.0f);
        transform = glm::scale(transform, glm::vec3(0.9f, 0.95f, 1.0f));

        m_UIShader->SetMat4("u_Transform", transform);
        m_UIShader->SetVec3("u_Color", glm::vec3(0.1f, 0.1f, 0.15f));
        m_UIShader->SetFloat("u_Alpha", 0.9f);

        // 블렌딩 활성화
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        m_QuadMesh->Draw(m_UIShader);

        glDisable(GL_BLEND);
    }

    void PhoneUI::RenderMapScreen() {
        m_UIShader->Bind();

        glm::mat4 transform = glm::mat4(1.0f);
        transform = glm::scale(transform, glm::vec3(0.7f, 0.7f, 1.0f));

        m_UIShader->SetMat4("u_Transform", transform);
        m_UIShader->SetVec3("u_Color", glm::vec3(0.2f, 0.6f, 0.3f));
        m_UIShader->SetFloat("u_Alpha", 1.0f);

        m_QuadMesh->Draw(m_UIShader);

        // TODO: 실제 맵 렌더링
    }

    void PhoneUI::RenderAssignmentScreen() {
        m_UIShader->Bind();

        glm::mat4 transform = glm::mat4(1.0f);
        transform = glm::scale(transform, glm::vec3(0.7f, 0.7f, 1.0f));

        m_UIShader->SetMat4("u_Transform", transform);
        m_UIShader->SetVec3("u_Color", glm::vec3(0.6f, 0.3f, 0.2f));
        m_UIShader->SetFloat("u_Alpha", 1.0f);

        m_QuadMesh->Draw(m_UIShader);

        // TODO: 과제 목록 렌더링
    }

    void PhoneUI::Toggle() {
        if (m_CurrentScreen == PhoneScreen::Closed) {
            m_CurrentScreen = PhoneScreen::Map;
        } else {
            m_CurrentScreen = PhoneScreen::Closed;
        }
    }
}
