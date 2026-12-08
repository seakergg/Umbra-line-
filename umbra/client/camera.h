#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cmath>

// Free-fly camera. Yaw/pitch in degrees; yaw -90 looks toward -Z.
struct Camera {
    glm::vec3 pos{32.0f, 5.0f, 90.0f};
    float yaw = -90.0f;
    float pitch = -12.0f;
    float fov = 70.0f;
    float nearZ = 0.1f;
    float farZ = 1000.0f;

    glm::vec3 forward() const {
        const float y = glm::radians(yaw), p = glm::radians(pitch);
        return glm::normalize(glm::vec3(std::cos(y) * std::cos(p), std::sin(p), std::sin(y) * std::cos(p)));
    }

    void look(float dx, float dy, float sensitivity = 0.1f) {
        yaw += dx * sensitivity;
        pitch = std::clamp(pitch - dy * sensitivity, -89.0f, 89.0f);
    }

    glm::mat4 viewProj(float aspect) const {
        const glm::mat4 proj = glm::perspective(glm::radians(fov), aspect, nearZ, farZ);
        const glm::mat4 view = glm::lookAt(pos, pos + forward(), glm::vec3(0.0f, 1.0f, 0.0f));
        return proj * view;
    }
};
