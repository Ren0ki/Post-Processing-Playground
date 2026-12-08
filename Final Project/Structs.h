#pragma once

#include <glm/glm.hpp>

//STRUCTS
struct SceneUniforms
{
    glm::mat4 PV;
    glm::vec4 eye_w = glm::vec4(0.0f, 0.0f, 3.0f, 1.0f);
} SceneData;

struct LightUniforms
{
    glm::vec4 La = glm::vec4(0.7f, 0.65f, 0.52f, 1.0f);	//ambient light 
    glm::vec4 Ld = glm::vec4(0.2f, 0.27f, 0.36f, 1.0f);	//diffuse light 
    glm::vec4 Ls = glm::vec4(0.9, 0.95, 0.9, 1.0f);	//specular
    glm::vec4 light_w = glm::vec4(0.0f, 1.2, 0.0f, 1.0f); 

} LightData;