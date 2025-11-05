#pragma once
#include "../CGFrameworkAPI.h"
#include <glm/glm.hpp>
#include <string>
#include <unordered_map>

namespace CG {

    /**
     * @brief 셰이더 프로그램 관리 클래스
     *
     * OpenGL 셰이더를 컴파일하고 uniform 변수를 관리합니다.
     * 실무에서는 셰이더 캐싱, 핫 리로딩 등의 기능을 추가합니다.
     */
    class CG_API Shader {
    public:
        Shader();
        ~Shader();

        /**
         * @brief 파일에서 셰이더 로드 및 컴파일
         * @param vertexPath 버텍스 셰이더 파일 경로
         * @param fragmentPath 프래그먼트 셰이더 파일 경로
         * @param geometryPath 지오메트리 셰이더 파일 경로 (선택)
         */
        bool LoadFromFile(const std::string& vertexPath,
                         const std::string& fragmentPath,
                         const std::string& geometryPath = "");

        /**
         * @brief 소스 코드에서 셰이더 컴파일
         */
        bool LoadFromSource(const std::string& vertexSource,
                           const std::string& fragmentSource,
                           const std::string& geometrySource = "");

        /**
         * @brief 셰이더 프로그램 사용
         */
        void Bind() const;

        /**
         * @brief 셰이더 프로그램 사용 해제
         */
        void Unbind() const;

        /**
         * @brief 프로그램 ID 반환
         */
        inline uint32_t GetProgramID() const { return m_ProgramID; }

        // === Uniform 설정 함수들 ===
        void SetInt(const std::string& name, int value);
        void SetFloat(const std::string& name, float value);
        void SetVec2(const std::string& name, const glm::vec2& value);
        void SetVec3(const std::string& name, const glm::vec3& value);
        void SetVec4(const std::string& name, const glm::vec4& value);
        void SetMat3(const std::string& name, const glm::mat3& value);
        void SetMat4(const std::string& name, const glm::mat4& value);
        void SetBool(const std::string& name, bool value);

        /**
         * @brief 셰이더가 유효한지 확인
         */
        inline bool IsValid() const { return m_ProgramID != 0; }

    private:
        /**
         * @brief 셰이더 컴파일
         */
        uint32_t CompileShader(uint32_t type, const std::string& source);

        /**
         * @brief 셰이더 프로그램 링크
         */
        bool LinkProgram(uint32_t vertexShader, uint32_t fragmentShader, uint32_t geometryShader = 0);

        /**
         * @brief Uniform 위치 가져오기 (캐싱)
         */
        int GetUniformLocation(const std::string& name);

        /**
         * @brief 파일 읽기
         */
        std::string ReadFile(const std::string& filepath);

        uint32_t m_ProgramID;
        std::unordered_map<std::string, int> m_UniformLocationCache;
    };
}
