#include "../pch.h"
#include "Camera.h"
#include <algorithm>

namespace CG {

    Camera::Camera(glm::vec3 position, glm::vec3 up, float yaw, float pitch)
        : m_Position(position)
        , m_WorldUp(up)
        , m_Yaw(yaw)
        , m_Pitch(pitch)
        , m_MovementSpeed(2.5f)
        , m_MouseSensitivity(0.1f)
        , m_FOV(45.0f)
        , m_AspectRatio(16.0f / 9.0f)
        , m_NearPlane(0.1f)
        , m_FarPlane(100.0f)
    {
        UpdateCameraVectors();
    }

    glm::mat4 Camera::GetViewMatrix() const {
        return glm::lookAt(m_Position, m_Position + m_Front, m_Up);
    }

    glm::mat4 Camera::GetProjectionMatrix() const {
        return glm::perspective(glm::radians(m_FOV), m_AspectRatio, m_NearPlane, m_FarPlane);
    }

    void Camera::SetProjection(float fov, float aspectRatio, float nearPlane, float farPlane) {
        m_FOV = fov;
        m_AspectRatio = aspectRatio;
        m_NearPlane = nearPlane;
        m_FarPlane = farPlane;
    }

    void Camera::ProcessKeyboard(CameraMovement direction, float deltaTime) {
        float velocity = m_MovementSpeed * deltaTime;

        switch (direction) {
        case CameraMovement::Forward:
            m_Position += m_Front * velocity;
            break;
        case CameraMovement::Backward:
            m_Position -= m_Front * velocity;
            break;
        case CameraMovement::Left:
            m_Position -= m_Right * velocity;
            break;
        case CameraMovement::Right:
            m_Position += m_Right * velocity;
            break;
        case CameraMovement::Up:
            m_Position += m_Up * velocity;
            break;
        case CameraMovement::Down:
            m_Position -= m_Up * velocity;
            break;
        }
    }

    void Camera::ProcessMouseMovement(float xOffset, float yOffset, bool constrainPitch) {
        xOffset *= m_MouseSensitivity;
        yOffset *= m_MouseSensitivity;

        m_Yaw += xOffset;
        m_Pitch += yOffset;

        // 피치 제한 (화면이 뒤집히는 것 방지)
        if (constrainPitch) {
            m_Pitch = std::clamp(m_Pitch, -89.0f, 89.0f);
        }

        UpdateCameraVectors();
    }

    void Camera::ProcessMouseScroll(float yOffset) {
        m_FOV -= yOffset;
        m_FOV = std::clamp(m_FOV, 1.0f, 90.0f);
    }

    void Camera::UpdateCameraVectors() {
        // 새로운 Front 벡터 계산
        glm::vec3 front;
        front.x = cos(glm::radians(m_Yaw)) * cos(glm::radians(m_Pitch));
        front.y = sin(glm::radians(m_Pitch));
        front.z = sin(glm::radians(m_Yaw)) * cos(glm::radians(m_Pitch));
        m_Front = glm::normalize(front);

        // Right 및 Up 벡터 재계산
        m_Right = glm::normalize(glm::cross(m_Front, m_WorldUp));
        m_Up = glm::normalize(glm::cross(m_Right, m_Front));
    }
}
