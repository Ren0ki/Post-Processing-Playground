#pragma once
using namespace std;

#include <GL/glew.h>
#include <sstream>
#include "LoadMesh.h"   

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
    const std::string skybox_mesh_name = "cube.obj";
    const std::string skybox_texture_name = "sorbin.png";
    
    //SOUNDS
    const wchar_t* bg_sound = L"audio/bg.wav";
    const wchar_t* bloom_sound = L"audio/bloom.wav";
    const wchar_t* chrom_sound = L"audio/chrom.wav";
    const wchar_t* depth_sound = L"audio/depth.mp3";
    const wchar_t* noise_sound = L"audio/noise.wav";
    const wchar_t* pos_sound = L"audio/pos.wav";

    //MESHES AND TEXTURES
    MeshData mesh;
    MeshData skybox_mesh;
    GLuint tex_id = -1; //Texture map for mesh
    GLuint skybox_tex_id = -1;
    GLuint blend_id = -1; //Texture for blend gradient
    GLuint noise_id = -1; //Texture for noise

    //FRAME BUFFER OBJECT
    GLuint fbo = -1;
    GLuint fbo_tex = -1;

    GLuint attribless_vao = -1;

    GLuint scene_ubo = -1;
    GLuint light_ubo = -1;
    GLuint material_ubo = -1;

    GLuint sign_id = -1;

    //POST
    int mode = 0;

    //SHADERS
    const std::string shader_dir = "shaders/";
    const std::string vertex_shader("final_vs.glsl");
    const std::string fragment_shader("final_fs.glsl");

    GLuint shader = -1;

}

//UNIFORM BUFFER
namespace UboBinding
{
    int scene = 0;
    int light = 1;
}

//UNIFORM LOCATIONS
namespace UniformLocs
{
    int M = 0;
    //glm::mat4 PV;
    int time = 1;
    int pass = 2;
    int mode = 3;
    int sign = 4;
    int PV = 5;
    int skybox_tex = 6;
    int eye_w = 7;
    float deltaTime = 8;
}

namespace Uniforms
{
    glm::mat4 PV;
    glm::vec3 eye_w(0.0f, 0.75f, 1.25f); 
}

