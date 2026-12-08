#pragma once
#include <glm/glm.hpp>

#include <cmath>

#include "world/world_gen.h"

struct PlayerInput {
    glm::vec2 move{0.0f};  // x = strafe right, y = forward, each -1..1
    bool jump = false;     // Space
    bool sprint = false;   // Left Ctrl
    bool sneak = false;    // Left Shift
};

// First-person walking controller: gravity, jump, sprint, sneak.
// Ground height comes from the WorldGen.
class Player {
public:
    static constexpr float kWalkSpeed = 4.5f;
    static constexpr float kSprintSpeed = 7.5f;
    static constexpr float kSneakSpeed = 1.8f;
    static constexpr float kGravity = 24.0f;
    static constexpr float kJumpSpeed = 8.0f;
    static constexpr float kEyeStanding = 1.7f;
    static constexpr float kEyeSneaking = 1.35f;

    glm::vec3 pos{0.0f, 0.0f, 0.0f};  // feet position

    glm::vec3 eyePos() const { return pos + glm::vec3(0.0f, eye_, 0.0f); }
    bool onGround() const { return onGround_; }

    void update(float dt, const PlayerInput& in, float yawDegrees, const WorldGen& world) {
        const float yaw = glm::radians(yawDegrees);
        const glm::vec3 fwd(std::cos(yaw), 0.0f, std::sin(yaw));
        const glm::vec3 right(-fwd.z, 0.0f, fwd.x);

        glm::vec2 m = in.move;
        if (glm::dot(m, m) > 1.0f) m = glm::normalize(m);

        // Sneak wins over sprint; sprint only works while moving forward.
        float speed = kWalkSpeed;
        if (in.sneak) speed = kSneakSpeed;
        else if (in.sprint && m.y > 0.0f) speed = kSprintSpeed;

        pos.x += (fwd.x * m.y + right.x * m.x) * speed * dt;
        pos.z += (fwd.z * m.y + right.z * m.x) * speed * dt;

        if (onGround_ && in.jump) {
            velY_ = kJumpSpeed;
            onGround_ = false;
        }
        velY_ -= kGravity * dt;
        pos.y += velY_ * dt;

        const float ground = world.height(pos.x, pos.z);
        if (pos.y <= ground) {
            pos.y = ground;
            velY_ = 0.0f;
            onGround_ = true;
        } else {
            onGround_ = false;
        }

        // Smooth eye-height change when sneaking.
        const float target = in.sneak ? kEyeSneaking : kEyeStanding;
        const float k = 12.0f * dt;
        eye_ += (target - eye_) * (k > 1.0f ? 1.0f : k);
    }

private:
    float velY_ = 0.0f;
    float eye_ = kEyeStanding;
    bool onGround_ = true;
};
