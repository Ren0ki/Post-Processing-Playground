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

#include "Common.h"
#include "Structs.h"
#include "Namespaces.h"
#include "miniaudio.h"
#include "Sound.h"

//Mini audio

using namespace std;


void draw_gui(GLFWwindow* window)
{
    //Begin ImGui Frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("GUI");

    //====================PERMS====================//
    ImGui::Text(" ");
    ImGui::Text("Permissions");

    //AUTO ROTATE
    if (ImGui::Checkbox("Auto Rotate", &auto_rotate))
    {
        switch (autoFlag)
        {
        case 0:
            autoFlag = 1;
            break;
        case 1:
            autoFlag = 0;
            break;
        }
    }

    ImGui::Text(" ");

    //RESTORE DEFAULT
    if (ImGui::RadioButton("Restore Default", FALSE))
    {
        angle = 0.0f;
        xPos_var = 0.001f;
    }
    ImGui::Text(" ");

    //====================POSITIONING====================//
    ImGui::Text("Positioning");
    //ROTATION
    ImGui::SliderFloat("Rotation angle", &angle, -glm::pi<float>(), +glm::pi<float>());
    ImGui::Text(" ");

    //TRANSLATION
    ImGui::Text("Translation");
    ImGui::SliderFloat("X Pos", &xPos_var, -1.0f, 1.0f);

    ImGui::Text(" ");

    //====================EFFECTS====================//
    ImGui::Text("Effects");

    bool playing;

    ImGui::RadioButton("Disable Effects", &scene::mode, 0);

    if (ImGui::RadioButton("Chromatic Aberration", &scene::mode, 1))
    {
        playing = true;
        PlaySound(scene::chrom_sound, NULL, SND_FILENAME | SND_ASYNC);
        playing = false;
    }
    if (ImGui::RadioButton("Bloom", &scene::mode, 2))
    {
        playing = true;
        PlaySound(scene::bloom_sound, NULL, SND_FILENAME | SND_ASYNC);
        playing = false;
    }

    int lastSign = 0;
    
    //ImGui::RadioButton("Depth of Field", &scene::mode, 4);
    if (ImGui::RadioButton("Motion Blur", &scene::mode, 5))
    {
        if (UniformLocs::sign == 0)
        {
            if (lastSign)
            {
                PlaySound(scene::pos_sound, NULL, SND_FILENAME | SND_ASYNC);
            }
            lastSign = 0;
            cout << UniformLocs::sign << endl;
        }
        
        if (UniformLocs::sign == 1)
        {
            if (!lastSign)
            {
                PlaySound(scene::pos_sound, NULL, SND_FILENAME | SND_ASYNC);
            }
            lastSign = 1;
            cout << UniformLocs::sign << endl;
        }

    }
 
    if (ImGui::RadioButton("Disable Music", &scene::mode, 6))
    {
        PlaySound(NULL, 0, 0);
    }

    glUniform1i(UniformLocs::mode, scene::mode);

    ImGui::End();
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}


//
//void skybox()
//{
//    glClear(GL_DEPTH_BUFFER_BIT);
//
//    //==================== SHADER ====================//
//    glUniform1i(UniformLocs::pass, 0);
//    glm::mat4 Vsky = V;
//    Vsky[3] = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
//    glm::mat4 PVsky = P * Vsky;
//    glUniformMatrix4fv(UniformLocs::PV, 1, false, glm::value_ptr(PVsky));
//
//    //Bind skybox texture to unit 1
//    glActiveTexture(GL_TEXTURE1);
//    glBindTexture(GL_TEXTURE_CUBE_MAP, scene::skybox_tex_id);
//    glUniform1i(UniformLocs::skybox_tex, 1); // we bound our texture to texture unit 1
//
//    glDepthMask(GL_FALSE);
//    glBindVertexArray(scene::skybox_mesh.mVao);
//    scene::skybox_mesh.DrawMesh();
//    glDepthMask(GL_TRUE);
//}

//DISPLAY
void display(GLFWwindow* window)
{
    glClear(GL_DEPTH_BUFFER_BIT);

    //==================== SHADER ====================//
    glUseProgram(scene::shader);

    //====================MVP====================//
    M = glm::translate(trans, glm::vec3(xPos_var, -0.25, 0.0)) *
        glm::rotate(angle, glm::vec3(0.0f, 1.0f, 0.0f)) *
        glm::scale(glm::vec3(scene::mesh.mScaleFactor, scene::mesh.mScaleFactor, scene::mesh.mScaleFactor) * scale);
    V = glm::lookAt(glm::vec3(xCamPos_var, 0.0f, 1.0f), glm::vec3(0.0f, yCamPos_var, 0.0f), glm::vec3(0.0f, 1.0f, zCamPos_var));
    P = glm::perspective(glm::radians(90.0f), (vpWidth / vpHeight), 0.1f, 25.0f);
    //SceneData.PV = P * V;
    glm::mat4 PV = P * V;

    glClear(GL_DEPTH_BUFFER_BIT);

    //==================== SHADER ====================//
    glUniform1i(UniformLocs::pass, 0);
    glm::mat4 Vsky = V;
    Vsky[3] = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
    glm::mat4 PVsky = P * Vsky;
    glUniformMatrix4fv(UniformLocs::PV, 1, false, glm::value_ptr(PVsky));

    //Bind skybox texture to unit 1
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_CUBE_MAP, scene::skybox_tex_id);
    glUniform1i(UniformLocs::skybox_tex, 1); // we bound our texture to texture unit 1

    glDepthMask(GL_FALSE);
    glBindVertexArray(scene::skybox_mesh.mVao);
    scene::skybox_mesh.DrawMesh();
    glDepthMask(GL_TRUE);

    //skybox();

    //==================== TEXTURE ====================//
    glBindTextureUnit(0, scene::tex_id);

    //==================== MODEL ====================//
    glUniformMatrix4fv(UniformLocs::M, 1, false, glm::value_ptr(M));
    glUniformMatrix4fv(UniformLocs::PV, 1, false, glm::value_ptr(PV));

    //==================== UNIFORM BUFFER ====================//
    glBindBuffer(GL_UNIFORM_BUFFER, scene::scene_ubo);
    glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(SceneData), &SceneData);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);

    //==================== PASS 1 ====================//
    glUniform1i(UniformLocs::pass, 1);
    glBindFramebuffer(GL_FRAMEBUFFER, scene::fbo); // Render to FBO.
    glDrawBuffer(GL_COLOR_ATTACHMENT0); //Out variable in

    //==================== FBO TEXTURE SIZE ====================//
    int tex_size[2];
    const int lod = 0;
    glGetTextureLevelParameteriv(scene::fbo_tex, lod, GL_TEXTURE_WIDTH, &tex_size[0]);
    glGetTextureLevelParameteriv(scene::fbo_tex, lod, GL_TEXTURE_HEIGHT, &tex_size[1]);
    glViewport(0, 0, tex_size[0], tex_size[1]);


    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    //==================== VERTEX ARRAY ====================//
    glBindVertexArray(scene::mesh.mVao);
    glDrawElements(GL_TRIANGLES, scene::mesh.mSubmesh[0].mNumIndices, GL_UNSIGNED_INT, 0);

    //==================== PASS 2 ====================//
    glUniform1i(UniformLocs::pass, 2); //Pass 
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glDrawBuffer(GL_BACK);
    glViewport(0, 0, window::size[0], window::size[1]);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glBindTextureUnit(1, scene::fbo_tex);

    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

    draw_gui(window);
    glfwSwapBuffers(window);
}

void idle()
{
    //==================== TIME ====================//
    float time_sec = static_cast<float>(glfwGetTime());
    int time_loc = glGetUniformLocation(scene::shader, "time");
    if (time_loc != -1)
    {
        glUniform1f(time_loc, time_sec);
    }


}

//SHADERS
void reload_shader()
{

    //==================== SHADERS ====================//
    std::string vs = scene::shader_dir + scene::vertex_shader;
    std::string fs = scene::shader_dir + scene::fragment_shader;

    GLuint new_shader = InitShader(vs.c_str(), fs.c_str());

    if (new_shader == -1)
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
    }

    UniformLocs::skybox_tex = glGetUniformLocation(scene::shader, "skybox_tex");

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

    scene::skybox_mesh = LoadMesh(scene::asset_dir + scene::skybox_mesh_name);
    scene::skybox_tex_id = LoadSkybox(scene::asset_dir + scene::skybox_texture_name);

    //====================TEXTURE ATTACHMENTS====================//
    glGenTextures(1, &scene::fbo_tex);
    glBindTexture(GL_TEXTURE_2D, scene::fbo_tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, window::size[0], window::size[1], 0, GL_RGB, GL_UNSIGNED_BYTE, 0);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glBindTexture(GL_TEXTURE_2D, 0);

    //==================== BUFFERS ====================//
    //RENDER BUFFER
    GLuint rbo = -1;
    glGenRenderbuffers(1, &rbo); //create
    glBindRenderbuffer(GL_RENDERBUFFER, rbo); //bind
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, window::size[0], window::size[1]);

    //FRAME BUFFER
    glGenFramebuffers(1, &scene::fbo); //create
    glBindFramebuffer(GL_FRAMEBUFFER, scene::fbo); //bind
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, scene::fbo_tex, 0);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rbo);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    //UNIFORM BUFFERS
    glGenBuffers(1, &scene::scene_ubo);
    glBindBuffer(GL_UNIFORM_BUFFER, scene::scene_ubo);
    glBufferData(GL_UNIFORM_BUFFER, sizeof(SceneUniforms), nullptr, GL_STREAM_DRAW);
    glBindBufferBase(GL_UNIFORM_BUFFER, UboBinding::scene, scene::scene_ubo);

    //LIGHT BUFFERS
    glGenBuffers(1, &scene::light_ubo);
    glBindBuffer(GL_UNIFORM_BUFFER, scene::light_ubo);
    glBufferData(GL_UNIFORM_BUFFER, sizeof(LightUniforms), &LightData, GL_STREAM_DRAW);
    glBindBufferBase(GL_UNIFORM_BUFFER, UboBinding::light, scene::light_ubo);

    glBindBuffer(GL_UNIFORM_BUFFER, 0);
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

    window::size[0] = vpWidth;

    window::size[1] = vpHeight;

    window::size[1] += window::size[1] / 6;

    glViewport(vpX, vpY, vpWidth, vpHeight);
}

void mouse_cursor(GLFWwindow* window, double x, double y)
{
    //std::cout << "cursor pos: " << x << ", " << y << std::endl;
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
    glfwSetCursorPosCallback(window, mouse_cursor);

    //==================== SFX ====================//
    //sound();

    //==================== INIT ====================//
    init();
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 150");

    double lastTime = glfwGetTime();
    double deltaTime = 0;

    float currPos = 0;
    float lastPos = 0;
    float deltaPos = 0;
    float lastDir = 0;
    float currDir = 0;
    float mass = 5;
    float acc = 0;
    float speed = 0;
    float friction = 2.0;
    int lastSign = 0;
    int currSign = 0;

    //==================== WHILE OPEN ====================//
    while (!glfwWindowShouldClose(window))
    {
        currTime = glfwGetTime();
        deltaTime += (currTime - lastTime);
        lastTime = currTime;

        //==================== TIME LOOP ====================//

        if (!autoFlag)
        {
            deltaTime = 0;
        }
        else
        {
            angle = currTime;
            if (deltaTime >= glm::pi<float>() * 2)
            {
                angle = 0; //This doesnt work bc currTime never resets
                deltaTime = 0;
            }
        }

        //==================== POS LOOP ====================//

        currPos = xPos_var;
        deltaPos = currPos - lastPos;

        if (deltaPos < 0)
        {
            glUniform1i(UniformLocs::sign, 0);
            currSign = 0;
            cout << UniformLocs::sign << endl;
        }
        else if (deltaPos > 0)
        {
            glUniform1i(UniformLocs::sign, 1);
            currSign = 1;
            cout << UniformLocs::sign << endl;
        }
        else
        {
            glUniform1i(UniformLocs::sign, 2);
            currSign = 2;
        }

        lastPos = currPos;

        if (currSign == 0)
        {
            if (lastSign)
            {
                PlaySound(scene::pos_sound, NULL, SND_FILENAME | SND_ASYNC);
                cout << "SOUND!" << endl;
            }
            lastSign = 0;
            cout << UniformLocs::sign << endl;
        }

        if (currSign == 1)
        {
            if (!lastSign)
            {
                PlaySound(scene::pos_sound, NULL, SND_FILENAME | SND_ASYNC);

            }
            lastSign = 1;
            cout << UniformLocs::sign << endl;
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