#include "../pch.h"
#include "Application.h"
#include "Window.h"
#include "Time.h"
#include "../Input/InputManager.h"
#include "../ECS/EntityManager.h"
#include "../Graphics/PostProcessEffect.h"
#include <GL/freeglut.h>
#include <iostream>

namespace CG {

    Application* Application::s_Instance = nullptr;

    Application::Application()
        : m_Running(false)
    {
        s_Instance = this;
    }

    bool Application::Initialize(int* argc, char** argv,
                                  const std::string& windowTitle,
                                  uint32_t width,
                                  uint32_t height)
    {
        // Window 생성
        WindowProps props(windowTitle, width, height);
        m_Window = std::make_unique<Window>(props);

        if (!m_Window->Initialize(argc, argv)) {
            std::cerr << "Failed to initialize window" << std::endl;
            return false;
        }

        // GLUT 콜백 등록
        glutDisplayFunc(StaticDisplayCallback);
        glutIdleFunc(StaticIdleCallback);
        glutKeyboardFunc(StaticKeyboardCallback);
        glutKeyboardUpFunc(StaticKeyboardUpCallback);
        glutSpecialFunc(StaticSpecialKeyCallback);
        glutSpecialUpFunc(StaticSpecialKeyUpCallback);
        glutMouseFunc(StaticMouseCallback);
        glutMotionFunc(StaticMotionCallback);
        glutPassiveMotionFunc(StaticPassiveMotionCallback);
        glutMouseWheelFunc(StaticMouseWheelCallback);

        // PostProcess 초기화
        if (!PostProcessManager::GetInstance().Initialize(width, height)) {
            std::cerr << "Failed to initialize PostProcess system" << std::endl;
            return false;
        }

        std::cout << "Application initialized successfully" << std::endl;
        return true;
    }

    void Application::Run() {
        m_Running = true;
        std::cout << "Starting main loop..." << std::endl;
        glutMainLoop(); // GLUT의 메인 루프 시작
    }

    void Application::Shutdown() {
        m_Running = false;
        std::cout << "Application shutting down..." << std::endl;
    }

    void Application::MainLoop() {
        // Time 업데이트
        Time::GetInstance().Update();
        float deltaTime = Time::GetInstance().GetDeltaTime();

        // Input 업데이트
        InputManager::GetInstance().Update();

        // Update
        Update(deltaTime);

        // Render
        Render();
    }

    void Application::Update(float deltaTime) {
        // 사용자 Update 콜백 호출
        if (m_UpdateCallback) {
            m_UpdateCallback(deltaTime);
        }

        // ESC 키로 종료
        if (InputManager::GetInstance().IsKeyPressed(KeyCode::Escape)) {
            Stop();
            glutLeaveMainLoop();
        }
    }

    void Application::Render() {
        // 렌더 시작
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

        // 사용자 Render 콜백 호출
        if (m_RenderCallback) {
            m_RenderCallback();
        }

        // 버퍼 스왑
        m_Window->OnUpdate();
    }

    // ========== Static Callbacks ==========

    void Application::StaticDisplayCallback() {
        if (s_Instance) {
            s_Instance->Render();
        }
    }

    void Application::StaticIdleCallback() {
        if (s_Instance) {
            s_Instance->MainLoop();
            glutPostRedisplay(); // 다음 프레임 렌더링 요청
        }
    }

    void Application::StaticKeyboardCallback(unsigned char key, int x, int y) {
        InputManager::GetInstance().OnKeyDown(key, x, y);
    }

    void Application::StaticKeyboardUpCallback(unsigned char key, int x, int y) {
        InputManager::GetInstance().OnKeyUp(key, x, y);
    }

    void Application::StaticSpecialKeyCallback(int key, int x, int y) {
        InputManager::GetInstance().OnSpecialKeyDown(key, x, y);
    }

    void Application::StaticSpecialKeyUpCallback(int key, int x, int y) {
        InputManager::GetInstance().OnSpecialKeyUp(key, x, y);
    }

    void Application::StaticMouseCallback(int button, int state, int x, int y) {
        InputManager::GetInstance().OnMouseButton(button, state, x, y);
    }

    void Application::StaticMotionCallback(int x, int y) {
        InputManager::GetInstance().OnMouseMove(x, y);
    }

    void Application::StaticPassiveMotionCallback(int x, int y) {
        InputManager::GetInstance().OnMouseMove(x, y);
    }

    void Application::StaticMouseWheelCallback(int wheel, int direction, int x, int y) {
        InputManager::GetInstance().OnMouseWheel(wheel, direction, x, y);
    }
}
