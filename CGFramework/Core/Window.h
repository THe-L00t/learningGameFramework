#pragma once
#include "../CGFrameworkAPI.h"
#include <string>
#include <functional>

namespace CG {

    /**
     * @brief 윈도우 설정 구조체
     */
    struct WindowProps {
        std::string Title;
        uint32_t Width;
        uint32_t Height;
        bool VSync;
        bool Fullscreen;

        WindowProps(const std::string& title = "CG Framework Game",
                    uint32_t width = 1280,
                    uint32_t height = 720,
                    bool vsync = true,
                    bool fullscreen = false)
            : Title(title), Width(width), Height(height), VSync(vsync), Fullscreen(fullscreen) {}
    };

    /**
     * @brief 윈도우 관리 클래스 (FreeGLUT 기반)
     *
     * FreeGLUT을 사용하여 윈도우를 생성하고 관리합니다.
     * 실무에서는 GLFW나 SDL을 많이 사용하지만, 교육용으로 FreeGLUT도 충분합니다.
     */
    class CG_API Window {
    public:
        using EventCallbackFn = std::function<void()>;

        Window(const WindowProps& props);
        ~Window();

        /**
         * @brief 윈도우 초기화 (GLUT, GLEW 초기화 포함)
         * @param argc 메인 함수의 argc
         * @param argv 메인 함수의 argv
         */
        bool Initialize(int* argc, char** argv);

        /**
         * @brief 윈도우 업데이트 (이벤트 폴링)
         */
        void OnUpdate();

        /**
         * @brief 윈도우 너비 반환
         */
        inline uint32_t GetWidth() const { return m_Data.Width; }

        /**
         * @brief 윈도우 높이 반환
         */
        inline uint32_t GetHeight() const { return m_Data.Height; }

        /**
         * @brief 윈도우 종횡비 반환
         */
        inline float GetAspectRatio() const {
            return static_cast<float>(m_Data.Width) / static_cast<float>(m_Data.Height);
        }

        /**
         * @brief VSync 설정
         */
        void SetVSync(bool enabled);

        /**
         * @brief VSync 활성화 여부
         */
        inline bool IsVSync() const { return m_Data.VSync; }

        /**
         * @brief 윈도우가 닫혀야 하는지 확인
         */
        inline bool ShouldClose() const { return m_ShouldClose; }

        /**
         * @brief 윈도우 닫기 요청
         */
        void Close() { m_ShouldClose = true; }

        /**
         * @brief 화면 크기 변경 콜백 설정
         */
        void SetResizeCallback(EventCallbackFn callback) { m_ResizeCallback = callback; }

        /**
         * @brief 윈도우 타이틀 설정
         */
        void SetTitle(const std::string& title);

        /**
         * @brief 커서 표시/숨김
         */
        void ShowCursor(bool show);

        /**
         * @brief 커서를 윈도우 중앙으로 이동
         */
        void CenterCursor();

        /**
         * @brief 전체화면 토글
         */
        void ToggleFullscreen();

        // Static callbacks for GLUT
        static void StaticDisplayCallback();
        static void StaticReshapeCallback(int width, int height);
        static void StaticCloseCallback();

    private:
        struct WindowData {
            std::string Title;
            uint32_t Width;
            uint32_t Height;
            bool VSync;
            bool Fullscreen;
        };

        WindowData m_Data;
        bool m_ShouldClose;
        int m_WindowHandle;
        EventCallbackFn m_ResizeCallback;

        // Singleton 인스턴스 포인터 (GLUT 콜백용)
        static Window* s_Instance;
    };
}
