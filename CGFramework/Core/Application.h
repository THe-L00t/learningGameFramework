#pragma once
#include "../CGFrameworkAPI.h"
#include <memory>
#include <functional>

namespace CG {

    class Window;

    /**
     * @brief Application 클래스
     *
     * 게임 엔진의 진입점이자 메인 루프를 관리합니다.
     * Singleton 패턴을 사용하여 전역 접근을 제공합니다.
     * 실무에서는 Application Layer, Scene Graph 등을 포함합니다.
     */
    class CG_API Application {
    public:
        static Application& GetInstance() {
            static Application instance;
            return instance;
        }

        /**
         * @brief 애플리케이션 초기화
         * @param argc 메인 함수의 argc
         * @param argv 메인 함수의 argv
         * @param windowTitle 윈도우 타이틀
         * @param width 윈도우 너비
         * @param height 윈도우 높이
         */
        bool Initialize(int* argc, char** argv,
                       const std::string& windowTitle = "CG Framework Game",
                       uint32_t width = 1280,
                       uint32_t height = 720);

        /**
         * @brief 애플리케이션 실행 (메인 루프 시작)
         */
        void Run();

        /**
         * @brief 애플리케이션 종료
         */
        void Shutdown();

        /**
         * @brief Update 콜백 설정
         */
        void SetUpdateCallback(std::function<void(float)> callback) {
            m_UpdateCallback = callback;
        }

        /**
         * @brief Render 콜백 설정
         */
        void SetRenderCallback(std::function<void()> callback) {
            m_RenderCallback = callback;
        }

        /**
         * @brief Window 반환
         */
        inline Window* GetWindow() const { return m_Window.get(); }

        /**
         * @brief 애플리케이션 실행 중인지 확인
         */
        inline bool IsRunning() const { return m_Running; }

        /**
         * @brief 애플리케이션 중지
         */
        inline void Stop() { m_Running = false; }

    private:
        Application();
        ~Application() = default;
        Application(const Application&) = delete;
        Application& operator=(const Application&) = delete;

        /**
         * @brief 메인 루프
         */
        void MainLoop();

        /**
         * @brief Update
         */
        void Update(float deltaTime);

        /**
         * @brief Render
         */
        void Render();

        // GLUT 콜백 함수들
        static void StaticDisplayCallback();
        static void StaticIdleCallback();
        static void StaticKeyboardCallback(unsigned char key, int x, int y);
        static void StaticKeyboardUpCallback(unsigned char key, int x, int y);
        static void StaticSpecialKeyCallback(int key, int x, int y);
        static void StaticSpecialKeyUpCallback(int key, int x, int y);
        static void StaticMouseCallback(int button, int state, int x, int y);
        static void StaticMotionCallback(int x, int y);
        static void StaticPassiveMotionCallback(int x, int y);
        static void StaticMouseWheelCallback(int wheel, int direction, int x, int y);

        std::unique_ptr<Window> m_Window;
        bool m_Running;

        // 사용자 콜백
        std::function<void(float)> m_UpdateCallback;
        std::function<void()> m_RenderCallback;

        static Application* s_Instance;
    };

    // 편의성을 위한 매크로
    #define CG_APP() CG::Application::GetInstance()
}
