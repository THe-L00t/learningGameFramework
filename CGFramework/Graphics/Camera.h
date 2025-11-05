#pragma once
#include "../CGFrameworkAPI.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace CG {

    /**
     * @brief 카메라 이동 방향
     */
    enum class CameraMovement {
        Forward,
        Backward,
        Left,
        Right,
        Up,
        Down
    };

    /**
     * @brief 카메라 클래스
     *
     * 1인칭 FPS 스타일 카메라를 구현합니다.
     * 실무에서는 다양한 카메라 타입(FPS, TPS, Orbit 등)을 지원합니다.
     */
    class CG_API Camera {
    public:
        /**
         * @brief 카메라 생성자
         * @param position 초기 위치
         * @param up 월드 업 벡터
         * @param yaw 요 각도 (좌우 회전)
         * @param pitch 피치 각도 (상하 회전)
         */
        Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 3.0f),
               glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f),
               float yaw = -90.0f,
               float pitch = 0.0f);

        /**
         * @brief 뷰 매트릭스 반환
         */
        glm::mat4 GetViewMatrix() const;

        /**
         * @brief 프로젝션 매트릭스 반환
         */
        glm::mat4 GetProjectionMatrix() const;

        /**
         * @brief 프로젝션 매트릭스 설정
         * @param fov 시야각 (Field of View)
         * @param aspectRatio 화면 비율
         * @param nearPlane 근평면
         * @param farPlane 원평면
         */
        void SetProjection(float fov, float aspectRatio, float nearPlane, float farPlane);

        /**
         * @brief 키보드 입력으로 카메라 이동
         * @param direction 이동 방향
         * @param deltaTime 델타 타임
         */
        void ProcessKeyboard(CameraMovement direction, float deltaTime);

        /**
         * @brief 마우스 이동으로 카메라 회전
         * @param xOffset X축 오프셋
         * @param yOffset Y축 오프셋
         * @param constrainPitch 피치 제한 여부
         */
        void ProcessMouseMovement(float xOffset, float yOffset, bool constrainPitch = true);

        /**
         * @brief 마우스 스크롤로 FOV 조정 (줌)
         * @param yOffset 스크롤 오프셋
         */
        void ProcessMouseScroll(float yOffset);

        // === Getter/Setter ===
        inline glm::vec3 GetPosition() const { return m_Position; }
        inline void SetPosition(const glm::vec3& position) { m_Position = position; }

        inline glm::vec3 GetFront() const { return m_Front; }
        inline glm::vec3 GetRight() const { return m_Right; }
        inline glm::vec3 GetUp() const { return m_Up; }

        inline float GetYaw() const { return m_Yaw; }
        inline float GetPitch() const { return m_Pitch; }

        inline void SetYaw(float yaw) { m_Yaw = yaw; UpdateCameraVectors(); }
        inline void SetPitch(float pitch) { m_Pitch = pitch; UpdateCameraVectors(); }

        inline float GetMovementSpeed() const { return m_MovementSpeed; }
        inline void SetMovementSpeed(float speed) { m_MovementSpeed = speed; }

        inline float GetMouseSensitivity() const { return m_MouseSensitivity; }
        inline void SetMouseSensitivity(float sensitivity) { m_MouseSensitivity = sensitivity; }

        inline float GetFOV() const { return m_FOV; }
        inline void SetFOV(float fov) { m_FOV = fov; }

    private:
        /**
         * @brief 카메라 벡터 업데이트
         */
        void UpdateCameraVectors();

        // 카메라 속성
        glm::vec3 m_Position;
        glm::vec3 m_Front;
        glm::vec3 m_Up;
        glm::vec3 m_Right;
        glm::vec3 m_WorldUp;

        // 오일러 각도
        float m_Yaw;
        float m_Pitch;

        // 카메라 옵션
        float m_MovementSpeed;
        float m_MouseSensitivity;
        float m_FOV;

        // 프로젝션 파라미터
        float m_AspectRatio;
        float m_NearPlane;
        float m_FarPlane;
    };
}
