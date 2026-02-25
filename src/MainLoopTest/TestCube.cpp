#include "TestCube.hpp"

#include <GopherEngine/Resource/MeshFactory.hpp>
#include <GopherEngine/Renderer/UnlitMaterial.hpp>
#include <GopherEngine/Core/Utils.hpp>
using namespace GopherEngine;

#include <SFML/Graphics/Image.hpp>

#include <iostream>
#include <memory>
using namespace std;

TestCube::TestCube() {
    
}

void TestCube::initialize(Transform& transform) {
    transform.position_.z = -3.f; 

    auto cube_mesh = MeshFactory::create_cube();

    // Push a random color for each vertex to demonstrate vertex colors
    // Colors are at offset 6 in the interleaved buffer (after position and normal)
    for(int i=0; i < cube_mesh->array_buffer_.size(); i += cube_mesh->array_stride_) {
        cube_mesh->array_buffer_[i + 6] = Random::value(); 
        cube_mesh->array_buffer_[i + 7] = Random::value(); 
        cube_mesh->array_buffer_[i + 8] = Random::value(); 
        cube_mesh->array_buffer_[i + 9] = 1.f;              
    }

    auto cube_material = make_shared<UnlitMaterial>();
    cube_material->set_color(glm::vec3(1.f, 0, 1.f)); 

    set_mesh(cube_mesh);
    set_material(cube_material);
}

void TestCube::update(Transform& transform, float delta_time) {

    // Rotate the node around the Y axis at a constant speed of 45 degrees per second
    auto frame_rotation = glm::angleAxis(
        delta_time * glm::radians(45.f), 
        glm::vec3(0.f, 1.f, 0.f)
    );
    transform.rotation_ =  frame_rotation * transform.rotation_;

}