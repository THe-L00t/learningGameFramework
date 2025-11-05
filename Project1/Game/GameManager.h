#pragma once
#include <CGFramework/framework.h>
#include <memory>
#include <vector>

namespace Game {

    class Player;
    class ProfessorAI;
    class Building;
    class PhoneUI;

    /**
     * @brief Game Manager
     *
     * 게임의 전체 로직을 관리합니다.
     * - 플레이어, 교수님, 레벨, UI 등을 관리
     * - 게임 상태 (진행중, 승리, 패배) 관리
     */
    class GameManager {
    public:
        enum class GameState {
            Playing,
            Victory,
            Defeat
        };

        GameManager();
        ~GameManager();

        bool Initialize();
        void Update(float deltaTime);
        void Render();

        // 게임 상태
        GameState GetGameState() const { return m_GameState; }
        void SetGameState(GameState state) { m_GameState = state; }

        // 교수님 잡기
        void CatchProfessor(CG::Entity professor);
        int GetCaughtProfessorCount() const { return m_CaughtProfessorCount; }

        // 과제 시스템
        void PickupAssignment(CG::Entity assignment);
        int GetAssignmentCount() const { return m_AssignmentCount; }

        // Player 가져오기
        Player* GetPlayer() const { return m_Player.get(); }

        // Building 가져오기
        Building* GetBuilding() const { return m_Building.get(); }

    private:
        void SetupScene();
        void UpdateGameLogic(float deltaTime);
        void RenderScene();
        void RenderUI();

        GameState m_GameState;

        std::unique_ptr<Player> m_Player;
        std::unique_ptr<Building> m_Building;
        std::unique_ptr<PhoneUI> m_PhoneUI;

        std::vector<std::shared_ptr<ProfessorAI>> m_Professors;
        std::vector<CG::Entity> m_Assignments;

        int m_CaughtProfessorCount;
        int m_AssignmentCount;
        const int m_TotalProfessors = 3;

        // 공포 효과
        std::shared_ptr<CG::HorrorEffect> m_HorrorEffect;
        float m_HorrorIntensity;

        // 카메라
        std::shared_ptr<CG::Camera> m_Camera;
    };
}
