#pragma once

#include <glm/glm.hpp>

//STRUCTS
struct SceneUniforms
{
    glm::mat4 PV;
    glm::vec4 eye_w = glm::vec4(0.0f, 0.0f, 3.0f, 1.0f);
} SceneData;