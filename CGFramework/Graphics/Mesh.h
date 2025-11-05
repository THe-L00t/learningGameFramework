#pragma once
#include "../CGFrameworkAPI.h"
#include <glm/glm.hpp>
#include <vector>
#include <memory>

namespace CG {

    class Shader;

    /**
     * @brief 버텍스 구조체
     */
    struct Vertex {
        glm::vec3 Position;
        glm::vec3 Normal;
        glm::vec2 TexCoords;
        glm::vec3 Tangent;
        glm::vec3 Bitangent;
    };

    /**
     * @brief 메시 클래스
     *
     * 3D 모델의 기하학 데이터를 관리합니다.
     * 실무에서는 LOD, 인스턴싱, 배칭 등의 최적화 기법을 사용합니다.
     */
    class CG_API Mesh {
    public:
        Mesh(const std::vector<Vertex>& vertices, const std::vector<uint32_t>& indices);
        ~Mesh();

        /**
         * @brief 메시 렌더링
         */
        void Draw(const std::shared_ptr<Shader>& shader);

        /**
         * @brief 버텍스 데이터 반환
         */
        inline const std::vector<Vertex>& GetVertices() const { return m_Vertices; }

        /**
         * @brief 인덱스 데이터 반환
         */
        inline const std::vector<uint32_t>& GetIndices() const { return m_Indices; }

        // === 기본 도형 생성 함수 (Factory Pattern) ===
        static std::shared_ptr<Mesh> CreateCube();
        static std::shared_ptr<Mesh> CreateSphere(uint32_t segments = 32);
        static std::shared_ptr<Mesh> CreatePlane(float width = 1.0f, float height = 1.0f);
        static std::shared_ptr<Mesh> CreateQuad();

    private:
        /**
         * @brief OpenGL 버퍼 설정
         */
        void SetupMesh();

        std::vector<Vertex> m_Vertices;
        std::vector<uint32_t> m_Indices;

        // OpenGL 버퍼 ID
        uint32_t m_VAO, m_VBO, m_EBO;
    };
}
