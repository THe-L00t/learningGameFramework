#include "../pch.h"
#include "Component.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/quaternion.hpp>

namespace CG {

    glm::mat4 TransformComponent::GetModelMatrix() const {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, Position);
        model = model * glm::toMat4(Rotation);
        model = glm::scale(model, Scale);
        return model;
    }

    glm::vec3 TransformComponent::GetForward() const {
        return Rotation * glm::vec3(0.0f, 0.0f, -1.0f);
    }

    glm::vec3 TransformComponent::GetRight() const {
        return Rotation * glm::vec3(1.0f, 0.0f, 0.0f);
    }

    glm::vec3 TransformComponent::GetUp() const {
        return Rotation * glm::vec3(0.0f, 1.0f, 0.0f);
    }
}
