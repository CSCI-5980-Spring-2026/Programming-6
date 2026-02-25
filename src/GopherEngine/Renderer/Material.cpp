#include <GopherEngine/Renderer/Material.hpp>
#include <GopherEngine/Renderer/ResourceUploader.hpp>

#include <GL/glew.h>          // Must come first
#include <SFML/OpenGL.hpp>    // After glew

#include <glm/gtc/type_ptr.hpp> // value_ptr function to convert glm types to pointer for OpenGL

using namespace glm;

namespace GopherEngine {

    struct MatricesUBO {
        mat4 projection_matrix;
        mat4 model_view_matrix;
        mat4 world_matrix;
        mat4 view_matrix;
        mat4 normal_matrix;
        vec4 eye_position;
    };
    
    void Material::bind_shader(const ShaderProgram& shader_program, const mat4 &world_matrix, const RenderContext& context, bool compute_normal_matrix) {

        shader_program.bind();

        MatricesUBO ubo;
        ubo.projection_matrix  = context.projection_matrix_;
        ubo.model_view_matrix  = context.view_matrix_ * world_matrix;
        ubo.world_matrix       = world_matrix;
        ubo.view_matrix        = context.view_matrix_;
        ubo.normal_matrix      = compute_normal_matrix
                                    ? transpose(inverse(world_matrix))
                                    : mat4(1.f);
        ubo.eye_position       = vec4(context.eye_position_, 1.f);

        glBindBuffer(GL_UNIFORM_BUFFER, shader_program.get_matrices_ubo());
        glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(MatricesUBO), &ubo);

    }

    void Material::unbind_shader(const ShaderProgram& shader_program) {

        // Reset the uniform buffer binding to avoid accidental modification
        glBindBuffer(GL_UNIFORM_BUFFER, 0);

        // Reset the vertex array binding to avoid accidental modification
        glBindVertexArray(0);

        shader_program.unbind();
    }
}