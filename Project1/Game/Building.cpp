#include "Building.h"

namespace Game {

    Building::Building() {
    }

    Building::~Building() {
    }

    bool Building::Initialize() {
        // 메시 생성
        m_WallMesh = CG::Mesh::CreateCube();
        m_FloorMesh = CG::Mesh::CreatePlane(1.0f, 1.0f);

        // 셰이더 생성
        m_Shader = std::make_shared<CG::Shader>();
        const char* vertexShader = R"(
            #version 330 core
            layout (location = 0) in vec3 aPos;
            layout (location = 1) in vec3 aNormal;

            uniform mat4 u_Model;
            uniform mat4 u_View;
            uniform mat4 u_Projection;

            out vec3 FragPos;
            out vec3 Normal;

            void main() {
                FragPos = vec3(u_Model * vec4(aPos, 1.0));
                Normal = mat3(transpose(inverse(u_Model))) * aNormal;
                gl_Position = u_Projection * u_View * u_Model * vec4(aPos, 1.0);
            }
        )";

        const char* fragmentShader = R"(
            #version 330 core
            out vec4 FragColor;

            in vec3 FragPos;
            in vec3 Normal;

            uniform vec3 u_Color;

            void main() {
                vec3 lightDir = normalize(vec3(0.5, 1.0, 0.3));
                float diff = max(dot(normalize(Normal), lightDir), 0.0);
                vec3 ambient = 0.2 * u_Color;
                vec3 diffuse = diff * u_Color;
                vec3 result = ambient + diffuse;
                FragColor = vec4(result, 1.0);
            }
        )";

        m_Shader->LoadFromSource(vertexShader, fragmentShader);

        // 건물 구조 생성
        CreateFloor(0); // 1층
        CreateFloor(1); // 2층
        CreateFloor(2); // 3층

        return true;
    }

    void Building::CreateFloor(int floorNumber) {
        float floorHeight = 4.0f;
        float yPos = floorNumber * floorHeight;

        const float hallwayWidth = 5.0f;
        const float hallwayLength = 30.0f;
        const float roomWidth = 8.0f;
        const float roomDepth = 6.0f;

        // 바닥
        CreateFloorPlane(glm::vec3(0.0f, yPos, 0.0f), glm::vec3(hallwayLength, 1.0f, hallwayWidth + roomDepth * 2));

        // 복도 양쪽 벽
        CreateWall(glm::vec3(-hallwayLength / 2, yPos + floorHeight / 2, 0.0f), glm::vec3(0.2f, floorHeight, hallwayWidth + roomDepth * 2), glm::vec3(0.0f, 90.0f, 0.0f));
        CreateWall(glm::vec3(hallwayLength / 2, yPos + floorHeight / 2, 0.0f), glm::vec3(0.2f, floorHeight, hallwayWidth + roomDepth * 2), glm::vec3(0.0f, 90.0f, 0.0f));

        // 교실들 (복도 양쪽)
        int numRooms = 3;
        for (int i = 0; i < numRooms; ++i) {
            float xPos = -hallwayLength / 2 + (i + 0.5f) * (hallwayLength / numRooms);

            // 왼쪽 교실
            CreateWall(glm::vec3(xPos, yPos + floorHeight / 2, -hallwayWidth / 2 - roomDepth / 2), glm::vec3(roomWidth, floorHeight, 0.2f));
            CreateWall(glm::vec3(xPos, yPos + floorHeight / 2, -hallwayWidth / 2 - roomDepth), glm::vec3(roomWidth, floorHeight, 0.2f));

            // 오른쪽 교실
            CreateWall(glm::vec3(xPos, yPos + floorHeight / 2, hallwayWidth / 2 + roomDepth / 2), glm::vec3(roomWidth, floorHeight, 0.2f));
            CreateWall(glm::vec3(xPos, yPos + floorHeight / 2, hallwayWidth / 2 + roomDepth), glm::vec3(roomWidth, floorHeight, 0.2f));
        }

        // 천장
        CreateFloorPlane(glm::vec3(0.0f, yPos + floorHeight, 0.0f), glm::vec3(hallwayLength, 1.0f, hallwayWidth + roomDepth * 2));
    }

    void Building::CreateWall(const glm::vec3& position, const glm::vec3& scale, const glm::vec3& rotation) {
        BuildingPart part;
        part.Transform = glm::mat4(1.0f);
        part.Transform = glm::translate(part.Transform, position);
        part.Transform = glm::rotate(part.Transform, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
        part.Transform = glm::scale(part.Transform, scale);
        part.Color = glm::vec3(0.7f, 0.7f, 0.75f); // 회색 벽

        m_Walls.push_back(part);
    }

    void Building::CreateFloorPlane(const glm::vec3& position, const glm::vec3& scale) {
        BuildingPart part;
        part.Transform = glm::mat4(1.0f);
        part.Transform = glm::translate(part.Transform, position);
        part.Transform = glm::scale(part.Transform, scale);
        part.Color = glm::vec3(0.5f, 0.5f, 0.55f); // 어두운 바닥

        m_Floors.push_back(part);
    }

    void Building::Render(std::shared_ptr<CG::Camera> camera) {
        m_Shader->Bind();
        m_Shader->SetMat4("u_View", camera->GetViewMatrix());
        m_Shader->SetMat4("u_Projection", camera->GetProjectionMatrix());

        // 벽 렌더링
        for (const auto& wall : m_Walls) {
            m_Shader->SetMat4("u_Model", wall.Transform);
            m_Shader->SetVec3("u_Color", wall.Color);
            m_WallMesh->Draw(m_Shader);
        }

        // 바닥 렌더링
        for (const auto& floor : m_Floors) {
            m_Shader->SetMat4("u_Model", floor.Transform);
            m_Shader->SetVec3("u_Color", floor.Color);
            m_FloorMesh->Draw(m_Shader);
        }
    }
}
