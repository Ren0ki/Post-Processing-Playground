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

#include "DebugCallback.h"
#include "InitShader.h"  
#include "LoadMesh.h"      
#include "LoadTexture.h"   

#include "Common.h"
#include "Structs.h"
#include "Namespaces.h"


//Mini audio

using namespace std;

void sound()
{
    switch (scene::mode)
    {
    case 0:
        if (music)
        {
            PlaySound(NULL, 0, 0);
            PlaySound(scene::bg_sound, NULL, SND_FILENAME | SND_ASYNC);
        }
        break;
    }
}


void draw_gui(GLFWwindow* window)
{
    //Begin ImGui Frame
    ImGui::StyleColorsClassic();
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 10.0f;
    style.FrameRounding = 6.0f;

    style.Colors[ImGuiCol_WindowBg] = ImVec4(0.075f, 0.01f, 0.1f, 1.0f);
    style.Colors[ImGuiCol_TitleBg] = ImVec4(0.55f, 0.067f, 0.28f, 1.00f);
    style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.55f, 0.067f, 0.28f, 1.00f);


    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    //ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.79f, 0.62f, 0.85f, 1.0f));
    //ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, ImVec2(10.0f, 6.0f));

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
        yPos_var = -0.25f;
        isGrav = false;
    }
    ImGui::Text(" ");

    //====================POSITIONING====================//
    ImGui::Text("Positioning");
    //ROTATION
    ImGui::SliderFloat("Rotation angle", &angle, -glm::pi<float>(), +glm::pi<float>());
    ImGui::Text(" ");

    //====================EFFECTS====================//
    ImGui::Text("Effects");

    ImGui::RadioButton("Disable Effects", &scene::mode, 0);
    ImGui::RadioButton("Chromatic Aberration", &scene::mode, 1);
    ImGui::RadioButton("Bloom", &scene::mode, 2);
    ImGui::RadioButton("Motion Blur", &scene::mode, 5);

    //ImGui::Text("Adjustments");
    //ImGui::SliderFloat("Aberration Intensity", &scene::mode, 1);
    ImGui::Text(" ");
    ImGui::SliderFloat("R Shift", &r_var, -0.025, 0.025);
    ImGui::SliderFloat("G Shift", &g_var, -0.05, 0.05);
    ImGui::SliderFloat("B Shift", &b_var, -0.05, 0.05);

    ImGui::Text(" ");
    ImGui::SliderFloat("Focal Shift", &bloom_var, 0.5f, 2.5f);
    //ImGui::SliderFloat("Motion Blur Length", &scene::mode, 5);

    ImGui::Text(" ");
    ImGui::SliderFloat("X Pos", &xPos_var, -1.0f, 1.0f);
    ImGui::SliderFloat("Motion Blur Length", &motion_var, 10.0f, 50.0f);

    ImGui::Text(" ");
    ImGui::Text("Extras");

    static bool grav = true;

    ImGui::RadioButton("Enable Gravity", &scene::mode, 6);

    if (ImGui::RadioButton("Disable Gravity", &scene::mode, 0))
    {
        yPos_var = -0.25f;
        isGrav = false;
        scene::mode == 0;
    }

    ImGui::SliderFloat("Crystal Ball", &crystal_var, 0.0f, 0.5f);

    glUniform1i(UniformLocs::mode, scene::mode);

    ImGui::End();
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

//DISPLAY
void display(GLFWwindow* window)
{
    glClear(GL_DEPTH_BUFFER_BIT);

    //==================== SHADER ====================//
    glUseProgram(scene::shader);

    //====================MVP====================//
    float r;

    if (autoFlag)
    {
        r = autoAngle;
    }
    else
    {
        r = angle;

    }

    M = glm::translate(trans, glm::vec3(xPos_var, yPos_var, 0.0)) *
        glm::rotate(r, glm::vec3(0.0f, 1.0f, 0.0f)) *
        glm::scale(glm::vec3(scene::mesh.mScaleFactor, scene::mesh.mScaleFactor, scene::mesh.mScaleFactor) * scale);
    V = glm::lookAt(glm::vec3(xCamPos_var, 0.0f, 1.0f), glm::vec3(0.0f, yCamPos_var, 0.0f), glm::vec3(0.0f, 1.0f, zCamPos_var));
    P = glm::perspective(glm::radians(90.0f), (vpWidth / vpHeight), 0.1f, 25.0f);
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
    glEnable(GL_DEPTH_TEST);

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

    int crystal_loc = glGetUniformLocation(scene::shader, "crystal");
    if (crystal_loc != -1)
    {
        glUniform1f(crystal_loc, crystal_var);
    }

    int bloom_loc = glGetUniformLocation(scene::shader, "bloomFac");
    if (bloom_loc != -1)
    {
        glUniform1f(bloom_loc, bloom_var);
    }

    int r_loc = glGetUniformLocation(scene::shader, "gShift");
    if (r_loc != -1)
    {
        glUniform1f(r_loc, r_var);
    }

    int g_loc = glGetUniformLocation(scene::shader, "bShift");
    if (g_loc != -1)
    {
        glUniform1f(g_loc, g_var);
    }

    int b_loc = glGetUniformLocation(scene::shader, "rShift");
    if (b_loc != -1)
    {
        glUniform1f(b_loc, b_var);
    }

    int motion_loc = glGetUniformLocation(scene::shader, "motion_intense");
    if (motion_loc != -1)
    {
        glUniform1f(motion_loc, motion_var);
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
    glfwMakeContextCurrent(window);
    glfwSetCursorPosCallback(window, mouse_cursor);

    sound();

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

    static bool started = false;

    //==================== WHILE OPEN ====================//
    while (!glfwWindowShouldClose(window))
    {
        currTime = glfwGetTime();
        deltaTime += (currTime - lastTime);
        lastTime = currTime;

        //==================== TIME LOOP ====================//

        if (!autoFlag)
        {
            angle = angle;
            autoAngle = 0;
        }
        else if (autoFlag)
        {   

            autoAngle = currTime;
        }

        //==================== POS LOOP ====================//

        currPos = xPos_var;
        deltaPos = currPos - lastPos;

        if (deltaPos < 0)
        {
            started = false;
            glUniform1i(UniformLocs::sign, 0);
        }
        else if (deltaPos > 0)
        {
            started = false;
            glUniform1i(UniformLocs::sign, 1);
        }
        else
        {
            if (!started)
            {
                deltaTime = 0;
                started = true;
            }
            
            if (deltaTime >= 0.1)
            {
                glUniform1i(UniformLocs::sign, 2);
            }
        }


        lastPos = currPos;

        //==================== GRAVITY ====================//

        if (scene::mode == 6)
        {
            if (!isGrav)
            {
                deltaTime = 0;
                isGrav = true;
                vy = 0;
                cout << "DELTA TIME!" << deltaTime << endl;
            }
            else if (yPos_var <= 5.0f)
            {
              
                    vy += gravity * deltaTime / 150;
                    yPos_var += vy * deltaTime / 150;
                
            }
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