#pragma once

#include <glm/glm.hpp>

#include <vector>
#include <memory>

namespace GopherEngine {
    struct RenderContext {
        glm::mat4 view_matrix_;
        glm::mat4 projection_matrix_;
        glm::vec3 eye_position_;
    };
}