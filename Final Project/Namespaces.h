#pragma once
using namespace std;

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <sstream>
#include "LoadMesh.h"       


//UNIFORM BUFFER
namespace UboBinding
{
    int scene = 0;
    int light = 1;
    int material = 2;
}

//UNIFORMS
namespace Uniforms
{
    glm::mat4 Matrix;
}

//UNIFORM LOCATIONS
namespace UniformLocs
{
    int Matrix;
    int pass = 0;
    int mode = 0;
}

//WINDOW
namespace window
{
    const char* const title = "glagman PostProcessingPlayground";
    int size[2] = { 1024, 512 };
    float clear_color[4] = { 0.90f, 0.90f, 0.95f, 1.0f };
}

//SCENE
namespace scene
{
    //PATHS
    const std::string asset_dir = "assets/";
    const std::string mesh_name = "Suzanne_noise.obj";
    const std::string tex_name = "sz_tex.jpg";
    const std::string blend_name = "sz_blend.png";
    const std::string noise_name = "sz_noise.png";

    //MESHES AND TEXTURES
    MeshData mesh;
    GLuint tex_id = -1; //Texture map for mesh
    GLuint blend_id = -1; //Texture for blend gradient
    GLuint noise_id = -1; //Texture for noise

    //DEBUG
    glm::vec4 debug = glm::vec4(0.0f);

    //SHADERS
    const std::string shader_dir = "shaders/";
    const std::string vertex_shader("final_vs.glsl");
    const std::string fragment_shader("final_fs.glsl");

    //LOCATIONS
    int PVM_loc = -1;
    int model_loc = -1;

    GLuint shader = -1;

    //FRAME BUFFER OBJECT
    GLuint fbo = -1;
    GLuint fbo_tex = -1;
    GLuint attribless_vao = -1;
    GLuint scene_ubo = -1;
    GLuint light_ubo = -1;
    GLuint material_ubo = -1;

    //POST
    int mode = 0;

}