#include <GopherEngine/Core/CameraComponent.hpp>

using namespace std;

namespace GopherEngine {

    void CameraComponent::initialize(Transform& transform) {

        // Initialize camera-specific properties here if needed.

    }

    void CameraComponent::update(Transform& transform, float delta_time) {

        // Empty, but can be overriden by derived classes

    }

    void CameraComponent::late_update(Transform& transform, float delta_time) {
        
        // Copy the camera's position and rotation to the transform 
        // so that the node's local matrix will be computed correctly.
        // This is done in late_update to ensure that any changes to the
        // camera's position or rotation are reflected in the transform.
        transform.position_ = camera_->get_position();
        transform.rotation_ = camera_->get_rotation();

    }

    void CameraComponent::pre_draw(const glm::mat4 &local_matrix, const glm::mat4 &world_matrix, RenderContext& context) {
        
        // The position of the camera can be extracted from the 
        // world matrix's translation component (the fourth column)
        camera_->set_world_position(glm::vec3(world_matrix[3]));
        camera_->set_view_matrix(glm::inverse(world_matrix));
        
    }


    void CameraComponent::draw(const glm::mat4 &world_matrix, const RenderContext& context) {
        // Camera does not draw anything itself.
    }

    std::shared_ptr<Camera> CameraComponent::get_camera() const {
        return camera_;
    }

    void CameraComponent::set_camera(std::shared_ptr<Camera> camera) {
        camera_ = std::move(camera);
    }
}
