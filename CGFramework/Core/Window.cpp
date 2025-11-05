#include "../pch.h"
#include "Window.h"
#include <GL/glew.h>
#include <GL/freeglut.h>
#include <iostream>

namespace CG {

    Window* Window::s_Instance = nullptr;

    Window::Window(const WindowProps& props)
        : m_ShouldClose(false)
        , m_WindowHandle(-1)
    {
        m_Data.Title = props.Title;
        m_Data.Width = props.Width;
        m_Data.Height = props.Height;
        m_Data.VSync = props.VSync;
        m_Data.Fullscreen = props.Fullscreen;

        s_Instance = this;
    }

    Window::~Window() {
        s_Instance = nullptr;
    }

    bool Window::Initialize(int* argc, char** argv) {
        // GLUT 초기화
        glutInit(argc, argv);
        glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH | GLUT_STENCIL);
        glutInitWindowSize(m_Data.Width, m_Data.Height);

        // 윈도우를 화면 중앙에 배치
        int screenWidth = glutGet(GLUT_SCREEN_WIDTH);
        int screenHeight = glutGet(GLUT_SCREEN_HEIGHT);
        glutInitWindowPosition((screenWidth - m_Data.Width) / 2, (screenHeight - m_Data.Height) / 2);

        // 윈도우 생성
        m_WindowHandle = glutCreateWindow(m_Data.Title.c_str());

        if (m_WindowHandle < 0) {
            std::cerr << "Failed to create GLUT window" << std::endl;
            return false;
        }

        // GLUT 콜백 등록
        glutDisplayFunc(StaticDisplayCallback);
        glutReshapeFunc(StaticReshapeCallback);
        glutCloseFunc(StaticCloseCallback);

        // GLEW 초기화 (OpenGL 확장 로딩)
        glewExperimental = GL_TRUE;
        GLenum glewError = glewInit();
        if (glewError != GLEW_OK) {
            std::cerr << "Failed to initialize GLEW: " << glewGetErrorString(glewError) << std::endl;
            return false;
        }

        // OpenGL 버전 출력
        std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
        std::cout << "GLSL Version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;
        std::cout << "Renderer: " << glGetString(GL_RENDERER) << std::endl;

        // OpenGL 초기 설정
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glFrontFace(GL_CCW);

        // VSync 설정
        SetVSync(m_Data.VSync);

        // 전체화면 설정
        if (m_Data.Fullscreen) {
            glutFullScreen();
        }

        return true;
    }

    void Window::OnUpdate() {
        // GLUT은 자체적으로 메시지 루프를 관리하므로
        // 여기서는 버퍼 스왑만 수행
        glutSwapBuffers();
    }

    void Window::SetVSync(bool enabled) {
        m_Data.VSync = enabled;
        // FreeGLUT에서는 VSync를 직접 제어하기 어렵지만
        // 일부 드라이버에서는 wglSwapIntervalEXT를 통해 제어 가능
        #ifdef _WIN32
        typedef BOOL(WINAPI* PFNWGLSWAPINTERVALEXTPROC)(int);
        PFNWGLSWAPINTERVALEXTPROC wglSwapIntervalEXT = nullptr;
        wglSwapIntervalEXT = (PFNWGLSWAPINTERVALEXTPROC)wglGetProcAddress("wglSwapIntervalEXT");
        if (wglSwapIntervalEXT) {
            wglSwapIntervalEXT(enabled ? 1 : 0);
        }
        #endif
    }

    void Window::SetTitle(const std::string& title) {
        m_Data.Title = title;
        glutSetWindowTitle(title.c_str());
    }

    void Window::ShowCursor(bool show) {
        if (show) {
            glutSetCursor(GLUT_CURSOR_INHERIT);
        } else {
            glutSetCursor(GLUT_CURSOR_NONE);
        }
    }

    void Window::CenterCursor() {
        glutWarpPointer(m_Data.Width / 2, m_Data.Height / 2);
    }

    void Window::ToggleFullscreen() {
        m_Data.Fullscreen = !m_Data.Fullscreen;
        if (m_Data.Fullscreen) {
            glutFullScreen();
        } else {
            glutReshapeWindow(m_Data.Width, m_Data.Height);
            glutPositionWindow(100, 100);
        }
    }

    // Static Callbacks
    void Window::StaticDisplayCallback() {
        // 실제 렌더링은 Application에서 처리
        // 여기서는 빈 구현
    }

    void Window::StaticReshapeCallback(int width, int height) {
        if (s_Instance) {
            s_Instance->m_Data.Width = width;
            s_Instance->m_Data.Height = height;
            glViewport(0, 0, width, height);

            if (s_Instance->m_ResizeCallback) {
                s_Instance->m_ResizeCallback();
            }
        }
    }

    void Window::StaticCloseCallback() {
        if (s_Instance) {
            s_Instance->m_ShouldClose = true;
        }
    }
}
