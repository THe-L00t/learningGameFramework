#pragma once
#include <CGFramework/framework.h>
#include <memory>

namespace Game {

    /**
     * @brief Phone UI
     *
     * 우측 하단에 핸드폰 화면을 표시합니다.
     * - 과제 파일 업로드
     * - 맵 보기
     * - 멀티 뷰포트 사용
     */
    class PhoneUI {
    public:
        enum class PhoneScreen {
            Closed,
            Map,
            Assignment
        };

        PhoneUI();
        ~PhoneUI();

        bool Initialize();
        void Update(float deltaTime);
        void Render();

        void Toggle();
        bool IsOpen() const { return m_CurrentScreen != PhoneScreen::Closed; }

    private:
        void RenderPhoneBackground();
        void RenderMapScreen();
        void RenderAssignmentScreen();

        PhoneScreen m_CurrentScreen;
        std::shared_ptr<CG::Mesh> m_QuadMesh;
        std::shared_ptr<CG::Shader> m_UIShader;

        // 뷰포트 설정
        glm::vec4 m_PhoneViewport; // x, y, width, height (픽셀 단위)
    };
}
