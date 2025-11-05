#include "GameManager.h"
#include "Player.h"
#include "ProfessorAI.h"
#include "Building.h"
#include "PhoneUI.h"
#include <iostream>

namespace Game {

    GameManager::GameManager()
        : m_GameState(GameState::Playing)
        , m_CaughtProfessorCount(0)
        , m_AssignmentCount(0)
        , m_HorrorIntensity(0.0f)
    {
    }

    GameManager::~GameManager() {
    }

    bool GameManager::Initialize() {
        std::cout << "Initializing GameManager..." << std::endl;

        // 카메라 생성
        m_Camera = std::make_shared<CG::Camera>(glm::vec3(0.0f, 1.7f, 5.0f));
        m_Camera->SetProjection(60.0f, 1280.0f / 720.0f, 0.1f, 1000.0f);

        // Player 초기화
        m_Player = std::make_unique<Player>();
        if (!m_Player->Initialize(m_Camera)) {
            return false;
        }

        // Building 초기화
        m_Building = std::make_unique<Building>();
        if (!m_Building->Initialize()) {
            return false;
        }

        // Phone UI 초기화
        m_PhoneUI = std::make_unique<PhoneUI>();
        if (!m_PhoneUI->Initialize()) {
            return false;
        }

        // 교수님 AI 생성 (3명)
        for (int i = 0; i < m_TotalProfessors; ++i) {
            auto professor = std::make_shared<ProfessorAI>();
            glm::vec3 startPos(5.0f + i * 10.0f, 0.5f, 5.0f + i * 5.0f);
            if (professor->Initialize(startPos)) {
                m_Professors.push_back(professor);
            }
        }

        // Horror Effect 초기화
        m_HorrorEffect = std::make_shared<CG::HorrorEffect>();
        m_HorrorEffect->Initialize();
        CG_POSTPROCESS().AddEffect(m_HorrorEffect);

        SetupScene();

        std::cout << "GameManager initialized successfully" << std::endl;
        return true;
    }

    void GameManager::SetupScene() {
        // 기본 조명 설정 (TODO: Lighting System 구현 시)
        glClearColor(0.1f, 0.1f, 0.15f, 1.0f); // 어두운 배경색
    }

    void GameManager::Update(float deltaTime) {
        if (m_GameState != GameState::Playing) {
            return;
        }

        // Player 업데이트
        m_Player->Update(deltaTime);

        // 교수님 AI 업데이트
        for (auto& professor : m_Professors) {
            professor->Update(deltaTime);
        }

        // Phone UI 업데이트
        m_PhoneUI->Update(deltaTime);

        // 게임 로직 업데이트
        UpdateGameLogic(deltaTime);

        // Horror Effect 강도 조절 (가장 가까운 교수님 거리 기반)
        float minDistance = 1000.0f;
        glm::vec3 playerPos = m_Player->GetPosition();
        for (auto& professor : m_Professors) {
            if (!professor->IsCaught()) {
                float distance = glm::distance(playerPos, professor->GetPosition());
                minDistance = std::min(minDistance, distance);
            }
        }

        // 거리에 따른 공포 효과 조절
        float targetIntensity = 1.0f - std::min(minDistance / 20.0f, 1.0f);
        m_HorrorIntensity = glm::mix(m_HorrorIntensity, targetIntensity, deltaTime * 2.0f);

        m_HorrorEffect->VignetteIntensity = 0.3f + m_HorrorIntensity * 0.7f;
        m_HorrorEffect->ChromaticAberration = m_HorrorIntensity * 0.01f;
        m_HorrorEffect->NoiseIntensity = 0.05f + m_HorrorIntensity * 0.1f;
        m_HorrorEffect->Distortion = m_HorrorIntensity * 0.02f;
    }

    void GameManager::UpdateGameLogic(float deltaTime) {
        // 승리 조건 체크 (모든 교수님을 잡음)
        if (m_CaughtProfessorCount >= m_TotalProfessors) {
            m_GameState = GameState::Victory;
            std::cout << "\n========== VICTORY! ===========" << std::endl;
            std::cout << "You caught all professors!" << std::endl;
            std::cout << "==============================\n" << std::endl;
        }

        // 교수님과의 상호작용 체크 (E 키)
        if (CG_INPUT().IsKeyJustPressed(CG::KeyCode::E)) {
            glm::vec3 playerPos = m_Player->GetPosition();
            const float interactRange = 2.0f;

            for (auto& professor : m_Professors) {
                if (!professor->IsCaught()) {
                    float distance = glm::distance(playerPos, professor->GetPosition());
                    if (distance < interactRange) {
                        CatchProfessor(professor->GetEntity());
                        break;
                    }
                }
            }
        }
    }

    void GameManager::Render() {
        RenderScene();
        RenderUI();
    }

    void GameManager::RenderScene() {
        // 건물 렌더링
        m_Building->Render(m_Camera);

        // 교수님 렌더링
        for (auto& professor : m_Professors) {
            if (!professor->IsCaught()) {
                professor->Render(m_Camera);
            }
        }

        // TODO: 과제 오브젝트 렌더링
    }

    void GameManager::RenderUI() {
        // Phone UI 렌더링
        m_PhoneUI->Render();

        // TODO: HUD 렌더링 (잡은 교수님 수, 과제 수 등)
    }

    void GameManager::CatchProfessor(CG::Entity professor) {
        // 해당 교수님을 찾아서 잡힘 상태로 설정
        for (auto& prof : m_Professors) {
            if (prof->GetEntity() == professor && !prof->IsCaught()) {
                prof->SetCaught(true);
                m_CaughtProfessorCount++;
                std::cout << "Caught professor! (" << m_CaughtProfessorCount << "/" << m_TotalProfessors << ")" << std::endl;
                break;
            }
        }
    }

    void GameManager::PickupAssignment(CG::Entity assignment) {
        m_AssignmentCount++;
        std::cout << "Picked up assignment! Total: " << m_AssignmentCount << std::endl;
        // TODO: Assignment 제거
    }
}
