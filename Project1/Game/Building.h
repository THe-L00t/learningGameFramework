#pragma once
#include <CGFramework/framework.h>
#include <memory>
#include <vector>

namespace Game {

    /**
     * @brief Building 클래스
     *
     * 3층 대학 건물을 구성합니다.
     * - 복도와 교실
     * - 벽, 바닥, 천장
     */
    class Building {
    public:
        Building();
        ~Building();

        bool Initialize();
        void Render(std::shared_ptr<CG::Camera> camera);

    private:
        void CreateFloor(int floorNumber);
        void CreateWall(const glm::vec3& position, const glm::vec3& scale, const glm::vec3& rotation = glm::vec3(0.0f));
        void CreateFloorPlane(const glm::vec3& position, const glm::vec3& scale);

        std::shared_ptr<CG::Mesh> m_WallMesh;
        std::shared_ptr<CG::Mesh> m_FloorMesh;
        std::shared_ptr<CG::Shader> m_Shader;

        struct BuildingPart {
            glm::mat4 Transform;
            glm::vec3 Color;
        };

        std::vector<BuildingPart> m_Walls;
        std::vector<BuildingPart> m_Floors;
    };
}
