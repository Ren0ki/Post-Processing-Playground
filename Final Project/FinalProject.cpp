#include <windows.h>

#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <sstream>
#include <fstream>

#include "DebugCallback.h"
#include "InitShader.h"  
#include "LoadMesh.h"      
#include "LoadTexture.h"   

using namespace std;

//====================GLOBAL VARIABLES====================//
//INTS
int autoFlag = 0;
int pass_var = 0;
int frames = 5;

//FLOATS
float aspect;
float angle = 0.0f;
float xPos_var = 0.001f;
float yPos_var = 0.001f;
float zPos_var = 0.001f;
float scale = 1.0f;
float shine = 1.0f;
float fov = 90.0f;
float vpWidth = 1024;
float vpHeight = 512;


//STATIC FLOATS
static float xCamPos_var = 0.0f;
static float yCamPos_var = 0.0f;
static float zCamPos_var = 0.0f;
static float specExp_var = 50.0f;
static float pointLightPos_var = 2.0f;

//STATIC INTS
static int tex_var = 1;

//DOUBLES
double xoffset = 0.0;
double yoffset = 0.0;

//GLOBAL PVM VARS
glm::mat4 trans = glm::mat4(xPos_var);
glm::mat4 M = glm::mat4(1.0f);
glm::mat4 V = glm::mat4(1.0f);
glm::mat4 P = glm::mat4(1.0f);

//POST PROCESSING BOOLS
static bool auto_rotate = false;
static bool chromatic = false;
static bool motion = false;
static bool depth = false;
static bool noise = false;
static bool bloom = false;

//STRUCTS
struct SceneUniforms
{
    glm::mat4 PV;	
    glm::vec4 eye_w = glm::vec4(0.0f, 0.0f, 3.0f, 1.0f);	
} SceneData;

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

//Draw the ImGui user interface
void draw_gui(GLFWwindow* window)
{
   //Begin ImGui Frame
   ImGui_ImplOpenGL3_NewFrame();
   ImGui_ImplGlfw_NewFrame();
   ImGui::NewFrame();

   //====================PERMISSIONS====================//

   ImGui::Text("Permissions");
   ImGui::SliderFloat("Rotation angle", &angle, -glm::pi<float>(), +glm::pi<float>());
   ImGui::SliderFloat("Scale", &scale, -10.0f, +10.0f);

   if (ImGui::RadioButton("Restore Default", FALSE))
   {
       xCamPos_var = 0.0f;
       yCamPos_var = 0.0f;
       zCamPos_var = 0.0f;
       angle = 0.0f;
       xPos_var = 0.001f;
       yPos_var = 0.001f;
       zPos_var = 0.001f;
       scale = 1.0f;
   }
   ImGui::Text(" ");

   //====================TRANSLATION AND ROTATION====================//

   ImGui::Begin("Positioning");

   ImGui::Text("Rotation");

   if (ImGui::Checkbox("Auto", &auto_rotate))
   {
       if (!autoFlag)
       {
           autoFlag = 1;
       }
       else
       {
           autoFlag = 0;
       }
   }

   ImGui::SameLine();

   if (ImGui::RadioButton("Reset", FALSE))
   {
       angle = 0;
   }
   ImGui::Text(" ");

   ImGui::Text("Translation");
   ImGui::SliderFloat("X Pos", &xPos_var, -1.0f, 1.0f);
   ImGui::SliderFloat("Y Pos", &yPos_var, -1.0f, 1.0f);
   ImGui::SliderFloat("Z Pos", &zPos_var, -1.0f, 1.0f);
   ImGui::Text(" ");

   //====================CAMERA====================//
   ImGui::Text("Camera");
   ImGui::SliderFloat("X Pivot", &xCamPos_var, -10.0f, 10.0f);
   ImGui::SliderFloat("Y Pivot", &yCamPos_var, -10.0f, 10.0f);
   ImGui::SliderFloat("Z Pivot", &zCamPos_var, -10.0f, 10.0f);
   ImGui::Text(" ");


   //====================FIELD OF VIEW====================//
   ImGui::Text("Field of View");
   ImGui::SliderFloat("FOV", &fov, 0.0f, 180.0f);

   ImGui::End();

   //====================SHOW TEST====================//
   static bool show_test = true;
   if (show_test)
   {
       ImGui::ShowDemoWindow(&show_test);
   }

   //====================LIGHTING====================//
   ImGui::Begin("Lighting");
   if (ImGui::Button("Quit"))
   {
       glfwSetWindowShouldClose(window, GLFW_TRUE);
   }

   ImGui::Text(" ");
   ImGui::SliderFloat("Point Light Pos", &pointLightPos_var, 1.0f, 3.0f);

   ImGui::Text(" ");
   ImGui::Text("Shine");

   ImGui::Text(" ");
   ImGui::SliderFloat("Shininess", &specExp_var, 0.0f, 100.0f);

   ImGui::End();

   //==================== EFFECTS ====================//

   ImGui::Begin("Effects");

   if (ImGui::RadioButton("Chromatic Aberration", FALSE))
   {
       pass_var = 1;
       cout << pass_var << endl;
   }
   else if (ImGui::RadioButton("Motion Blur", FALSE))
   {
       pass_var = 2;
   }
   else if (ImGui::RadioButton("Depth of Field", FALSE))
   {
       pass_var = 3;
   }
   else if (ImGui::RadioButton("Noise", FALSE))
   {
       pass_var = 4;
   }
   else if (ImGui::RadioButton("Bloom", FALSE))
   {
       pass_var = 5;
   }
   else
   {
       pass_var = 0;
   }

   ImGui::End();

   ImGui::Render();
   ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

//MOTION BLUR FBO
void motion_blur(GLFWwindow* window)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    draw_gui(window);
    glfwSwapBuffers(window);
}

//DISPLAY
void display(GLFWwindow* window)
{

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    //====================CAMERA POSITION====================//
    glm::vec3 cameraPos = glm::vec3(0.0f, -yCamPos_var, 1.0f - zCamPos_var);
    glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::vec3 cameraForward = glm::vec3(0.0f, 0.0f, -1.0f);

    //====================MVP====================//
    M = glm::translate(trans, glm::vec3(xPos_var, yPos_var, zPos_var)) *
        glm::rotate(angle, glm::vec3(0.0f, 1.0f, 0.0f)) * //==========PROJECT COMPONENT: AUTO ROTATE==========//
        glm::scale(glm::vec3(scene::mesh.mScaleFactor, scene::mesh.mScaleFactor, scene::mesh.mScaleFactor) * scale);
    V = glm::lookAt(glm::vec3(xCamPos_var, 0.0f, 1.0f), glm::vec3(0.0f, yCamPos_var, 0.0f), glm::vec3(0.0f, 1.0f, zCamPos_var));
    P = glm::perspective(glm::radians(fov), (vpWidth / vpHeight), 0.1f, 25.0f);

    glm::mat4 PVM = P * V * M;
    glm::mat4 model = M;
    SceneData.PV = P * V;

    //Set the value of the variable at a specific location
    glUniformMatrix4fv(scene::PVM_loc, 1, false, glm::value_ptr(PVM));
    glUniformMatrix4fv(scene::model_loc, 1, false, glm::value_ptr(model));
    glBindVertexArray(scene::mesh.mVao);

    //==================== TEXTURE ====================//
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, scene::tex_id);

    //==================== SHADER ====================//
    glUseProgram(scene::shader);
    int tex_loc = glGetUniformLocation(scene::shader, "diffuse_tex");
    int blend_loc = glGetUniformLocation(scene::shader, "blend_tex");
    int noise_loc = glGetUniformLocation(scene::shader, "noise_tex");

    //==================== LOCATIONS ====================//
    if (tex_loc != -1)
    {
        glUniform1i(tex_loc, 0); // we bound our texture to texture unit 0
    }
    if (blend_loc != -1)
    {
        glUniform1i(blend_loc, 0); // we bound our texture to texture unit 0
    }
    if (tex_loc != -1)
    {
        glUniform1i(noise_loc, 0); // we bound our texture to texture unit 0
    }

    //==================== UNIFORM BUFFER ====================//
    //glBindBuffer(GL_UNIFORM_BUFFER, scene::scene_ubo);
    //glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(SceneData), &SceneData);
    //glBindBuffer(GL_UNIFORM_BUFFER, 0);

    //==================== PASSES ====================//
    //glUniform1i(UniformLocs::pass, 0);
    //glBindFramebuffer(GL_FRAMEBUFFER, scene::fbo); // Render to FBO.
    //glDrawBuffer(GL_COLOR_ATTACHMENT0); //Out variable in

    //glUniform1i(UniformLocs::pass, 1); //Pass 1
    //glBindFramebuffer(GL_FRAMEBUFFER, 0);
    //glDrawBuffer(GL_BACK);

    scene::mesh.DrawMesh();
    draw_gui(window);
    glfwSwapBuffers(window);
}


void idle()
{
    //==================== PVM ====================//
    glm::mat4 PVM = P * V * M;
    glm::mat4 model = M;

    glUniformMatrix4fv(scene::PVM_loc, 1, false, glm::value_ptr(PVM));
    glUniformMatrix4fv(scene::model_loc, 1, false, glm::value_ptr(model));

    //==================== TIME ====================//
    float time_sec = static_cast<float>(glfwGetTime());
    int time_loc = glGetUniformLocation(scene::shader, "time");
    if (time_loc != -1)
    {
        glUniform1f(time_loc, time_sec);
    }

    //==================== DEBUG ====================//
    int debug_loc = glGetUniformLocation(scene::shader, "debug");
    if (debug_loc != -1)
    {
        glUniform4fv(debug_loc, 1, &scene::debug.x);
    }

    //==================== LOCATIONS ====================//
    float camPos_loc = glGetUniformLocation(scene::shader, "viewPos");
    if (xCamPos_var != -1 && yCamPos_var != -1 && zCamPos_var != -1)
    {
        glUniform3f(camPos_loc, xCamPos_var, yCamPos_var, zCamPos_var);
    }

    int specExp_loc = glGetUniformLocation(scene::shader, "a");
    if (specExp_var != -1)
    {
        glUniform1f(specExp_loc, specExp_var);
    }

    int pointLightPos_loc = glGetUniformLocation(scene::shader, "pointLightPos");
    if (pointLightPos_var != -1)
    {
        glUniform3f(pointLightPos_loc, 0.0f, pointLightPos_var, 0.0f);
    }

    float fragPos_loc = glGetUniformLocation(scene::shader, "fragPos");
    if (xPos_var != -1 && yPos_var != -1 && zPos_var != -1)
    {
        glUniform3f(fragPos_loc, xPos_var, yPos_var, zPos_var);
    }

    int pass_loc = glGetUniformLocation(scene::shader, "pass");
    if (pass_var != -1)
    {
        glUniform1i(pass_loc, pass_var);
    }

}

//SHADERS
void reload_shader()
{

    //==================== SHADERS ====================//
    std::string vs = scene::shader_dir + scene::vertex_shader;
    std::string fs = scene::shader_dir + scene::fragment_shader;

    cout << "vs: " << vs << endl;
    cout << "fs: " << fs << endl;

    GLuint new_shader = InitShader(vs.c_str(), fs.c_str());

    cout << "New shader" << endl;


    if (new_shader == -1) // loading failed
    {
        glClearColor(1.0f, 0.0f, 1.0f, 0.0f);
    }
    else
    {

        if (scene::shader != -1)
        {
            glDeleteProgram(scene::shader);
        }
        scene::shader = new_shader;

        glUseProgram(scene::shader);
        scene::PVM_loc = glGetUniformLocation(scene::shader, "PVM");
        scene::model_loc = glGetUniformLocation(scene::shader, "model");
    }
}

//==================== KEYBOARD ====================//
void keyboard(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    std::cout << "key : " << key << ", " << char(key) << ", scancode: " << scancode << ", action: " << action << ", mods: " << mods << std::endl;

    if (action == GLFW_PRESS)
    {
        switch (key)
        {
        case 'r':
        case 'R':
            reload_shader();
            break;

        case GLFW_KEY_ESCAPE:
            glfwSetWindowShouldClose(window, GLFW_TRUE);
            break;
        }
    }
}


void init()
{

    //==================== INITIAL DATA ====================//
    glewInit();
    RegisterDebugCallback();

    std::ostringstream oss;
    oss << "Vendor: " << glGetString(GL_VENDOR) << std::endl;
    oss << "Renderer: " << glGetString(GL_RENDERER) << std::endl;
    oss << "Version: " << glGetString(GL_VERSION) << std::endl;
    oss << "GLSL Version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;

    //==================== INFO ====================//
    std::cout << oss.str();
    std::fstream info_file("info.txt", std::ios::out | std::ios::trunc);
    info_file << oss.str();
    info_file.close();

    //==================== CLEAR COLOR ====================//
    glClearColor(window::clear_color[0], window::clear_color[1], window::clear_color[2], window::clear_color[3]);

    //==================== DEPTH TESTING ====================//
    glEnable(GL_DEPTH_TEST);

    //==================== MESH AND TEXTURING ====================//
    reload_shader();
    scene::mesh = LoadMesh(scene::asset_dir + scene::mesh_name);
    scene::tex_id = LoadTexture(scene::asset_dir + scene::tex_name);
    scene::noise_id = LoadTexture(scene::asset_dir + scene::noise_name);
    scene::blend_id = LoadTexture(scene::asset_dir + scene::blend_name);

    //==================== BUFFERS ====================//
    //RENDER BUFFER
    GLuint rbo = -1;
    glGenRenderbuffers(1, &rbo);
    glBindRenderbuffer(GL_RENDERBUFFER, rbo);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, window::size[0], window::size[1]);

    //FRAME BUFFER
    glGenFramebuffers(1, &scene::fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, scene::fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, scene::tex_id, 0);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rbo);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    //UNIFORM BUFFERS
    glGenBuffers(1, &scene::scene_ubo);
    glBindBuffer(GL_UNIFORM_BUFFER, scene::scene_ubo);
    glBufferData(GL_UNIFORM_BUFFER, sizeof(SceneUniforms), nullptr, GL_STREAM_DRAW);
    glBindBufferBase(GL_UNIFORM_BUFFER, UboBinding::scene, scene::scene_ubo);

}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);

    float desired = 2.0f;
    vpWidth = width;
    vpHeight = height;
    int vpX = 0;
    int vpY = 0;

    float requiredHeight = width * (1.0f / desired);

    if (requiredHeight > height)
    {
        float requiredWidth = height * desired;
        if (requiredHeight > width) {
            cout << "ERROR!" << endl;
        }
        else 
        {
            vpWidth = static_cast<int>(requiredWidth);
            vpHeight = height;
            float widthDiff = width - vpWidth;
            vpX = static_cast<int>(widthDiff / 2.0f);
            vpY = 0;
        }
    }
    else {
        vpWidth = width;
        vpHeight = static_cast<int>(requiredHeight);
        float heightDiff = height - vpHeight;
        vpX = 0;
        vpY = static_cast<int>(heightDiff / 2.0f);
    }

    glViewport(vpX, vpY, vpWidth, vpHeight);
}

//MAIN
int main(void)
{
    GLFWwindow* window;

    if (!glfwInit())
    {
        return -1;
    }

#ifdef _DEBUG
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GL_TRUE);
#endif

    window = glfwCreateWindow(window::size[0], window::size[1], window::title, NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    //==================== CALLBACKS ====================//
    glfwSetKeyCallback(window, keyboard);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwMakeContextCurrent(window);


    //==================== INIT ====================//
    init();
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 150");

    //==================== TIME INTERVALS ====================//
    double lastTime = glfwGetTime();
    double deltaTime = 0;
    double currTime = 0;

    cout << lastTime << endl;

    //==================== WHILE OPEN ====================//
    while (!glfwWindowShouldClose(window))
    {

        //==================== TIME LOOP ====================//
        currTime = glfwGetTime();
        deltaTime += (currTime - lastTime);
        lastTime = currTime;

        if (!autoFlag)
        {
            currTime -= currTime;
        }
        else
        {
            angle = currTime;
        }

        display(window);
        glfwPollEvents();
        idle();
        display(window);
        glfwPollEvents();
    }

    //==================== CLEANUP ====================//
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwTerminate();
    return 0;
}