// main.cpp - 게임 진입점
#include <CGFramework/framework.h>
#include "Game/GameManager.h"
#include <iostream>

using namespace CG;

// 전역 GameManager
Game::GameManager* g_GameManager = nullptr;

void OnUpdate(float deltaTime) {
    if (g_GameManager) {
        g_GameManager->Update(deltaTime);
    }
}

void OnRender() {
    if (g_GameManager) {
        g_GameManager->Render();
    }
}

int main(int argc, char** argv) {
    std::cout << "==================================" << std::endl;
    std::cout << "  Professor Chase Horror Game" << std::endl;
    std::cout << "  3D Horror Game with CG Framework" << std::endl;
    std::cout << "==================================" << std::endl;

    // Application 초기화
    if (!Application::GetInstance().Initialize(&argc, argv, "Professor Chase - Horror Game", 1280, 720)) {
        std::cerr << "Failed to initialize application" << std::endl;
        return -1;
    }

    // GameManager 생성 및 초기화
    g_GameManager = new Game::GameManager();
    if (!g_GameManager->Initialize()) {
        std::cerr << "Failed to initialize GameManager" << std::endl;
        delete g_GameManager;
        return -1;
    }

    // 콜백 설정
    Application::GetInstance().SetUpdateCallback(OnUpdate);
    Application::GetInstance().SetRenderCallback(OnRender);

    // 게임 실행
    std::cout << "\nStarting game...\n" << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "  WASD - Move" << std::endl;
    std::cout << "  Shift - Run" << std::endl;
    std::cout << "  Mouse - Look around" << std::endl;
    std::cout << "  E - Interact (catch professor / pickup assignment)" << std::endl;
    std::cout << "  P - Toggle Phone UI" << std::endl;
    std::cout << "  ESC - Quit\n" << std::endl;

    Application::GetInstance().Run();

    // 정리
    delete g_GameManager;
    Application::GetInstance().Shutdown();

    return 0;
}
