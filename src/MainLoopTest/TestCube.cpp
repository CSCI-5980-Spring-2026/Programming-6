#include "TestCube.hpp"

#include <GopherEngine/Resource/MeshFactory.hpp>
#include <GopherEngine/Renderer/UnlitMaterial.hpp>
#include <GopherEngine/Renderer/BlinnPhongMaterial.hpp>
#include <GopherEngine/Core/Utils.hpp>
#include <GopherEngine/Resource/Texture.hpp>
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

    auto cube_material = make_shared<BlinnPhongMaterial>();
    //cube_material->set_ambient_color(glm::vec3(1.f, 0, 1.f)); 

    // Load a texture from disk and set it on the material. 
    sf::Image image;
    if (image.loadFromFile("assets/Gravel_001_BaseColor.jpg")) {
        auto texture = make_shared<Texture>();
        texture->width_ = image.getSize().x;
        texture->height_ = image.getSize().y;
        texture->format_ = Texture::Format::RGBA;
        texture->pixels_.assign(
            image.getPixelsPtr(),
            image.getPixelsPtr() + texture->width_ * texture->height_ * 4
        );
        cube_material->set_texture(texture);
    } 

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