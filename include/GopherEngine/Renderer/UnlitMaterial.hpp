#pragma once

#include <GopherEngine/Renderer/Material.hpp>

#include <memory>

namespace GopherEngine {

class UnlitMaterial : public Material {
    public:
        UnlitMaterial();
        void draw(const Geometry& geometry, const glm::mat4 &world_matrix, const RenderContext& context) override;

        void set_color(const glm::vec3 &color);
        glm::vec3 get_color() const;

    private:
        glm::vec3 color_{1.f, 1.f, 1.f}; 
    };
}