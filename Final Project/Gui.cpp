//#include <windows.h>
//
//#include "imgui.h"
//#include <glm/gtc/matrix_transform.hpp>
//#include <iostream>
//#include "Common.h"
//#include "Gui.h"
//
//using namespace std;
//
////bool auto_rotate;
////float angle;
////float scale;
////float xPos_var;
////float yPos_var;
////float zPos_var;
////float xCamPos_var;
////float yCamPos_var;
////float zCamPos_var;
////float fov;
////float pointLightPos_var;
////float specExp_var;
//
////====================PERMS====================//
//void perms()
//{
//    ImGui::Begin("Permissions");
//
//    //AUTO ROTATE
//    ImGui::Text("Rotation");
//
//    //try ptr
//    if (ImGui::Checkbox("Auto", &auto_rotate))
//    {
//        if (!autoFlag)
//        {
//            autoFlag = 1;
//        }
//        else
//        {
//            autoFlag = 0;
//        }
//    }
//
//    ImGui::SameLine();
//
//    //RESET ANGLE
//    if (ImGui::RadioButton("Reset", FALSE))
//    {
//        angle = 0;
//    }
//    ImGui::Text(" ");
//
//    //RESTORE DEFAULT
//    if (ImGui::RadioButton("Restore Default", FALSE))
//    {
//        xCamPos_var = 0.0f;
//        yCamPos_var = 0.0f;
//        zCamPos_var = 0.0f;
//        angle = 0.0f;
//        xPos_var = 0.001f;
//        yPos_var = 0.001f;
//        zPos_var = 0.001f;
//        scale = 1.0f;
//    }
//    ImGui::End();
//}
//
////====================POSITIONING====================//
//
//void positioning()
//{
//    ImGui::Begin("Positioning");
//
//    //ROTATION
//    ImGui::SliderFloat("Rotation angle", &angle, -glm::pi<float>(), +glm::pi<float>());
//    ImGui::SliderFloat("Scale", &scale, -10.0f, +10.0f);
//
//    //TRANSLATION
//    ImGui::Text("Translation");
//    ImGui::SliderFloat("X Pos", &xPos_var, -1.0f, 1.0f);
//    ImGui::SliderFloat("Y Pos", &yPos_var, -1.0f, 1.0f);
//    ImGui::SliderFloat("Z Pos", &zPos_var, -1.0f, 1.0f);
//    ImGui::Text(" ");
//
//    //CAMERA
//    ImGui::Text("Camera");
//    ImGui::SliderFloat("X Pivot", &xCamPos_var, -10.0f, 10.0f);
//    ImGui::SliderFloat("Y Pivot", &yCamPos_var, -10.0f, 10.0f);
//    ImGui::SliderFloat("Z Pivot", &zCamPos_var, -10.0f, 10.0f);
//    ImGui::Text(" ");
//
//    //FOV
//    ImGui::Text("Field of View");
//    ImGui::SliderFloat("FOV", &fov, 0.0f, 180.0f);
//
//    ImGui::End();
//}
//
////====================LIGHTING====================//
//
//
//void lighting()
//{
//    ImGui::Begin("Lighting");
//
//    //POINT LIGHT
//    ImGui::Text(" ");
//    ImGui::SliderFloat("Point Light Pos", &pointLightPos_var, 1.0f, 3.0f);
//
//    ImGui::Text(" ");
//    ImGui::Text("Shine");
//
//    ImGui::Text(" ");
//    ImGui::SliderFloat("Shininess", &specExp_var, 0.0f, 100.0f);
//
//    ImGui::End();
//}
//
////====================EFFECTS====================//
//void effects()
//{
//    ImGui::Begin("Effects");
//
//    if (ImGui::RadioButton("Chromatic Aberration", FALSE))
//    {
//        pass_var = 1;
//        cout << pass_var << endl;
//    }
//    else if (ImGui::RadioButton("Motion Blur", FALSE))
//    {
//        pass_var = 2;
//    }
//    else if (ImGui::RadioButton("Depth of Field", FALSE))
//    {
//        pass_var = 3;
//    }
//    else if (ImGui::RadioButton("Noise", FALSE))
//    {
//        pass_var = 4;
//    }
//    else if (ImGui::RadioButton("Bloom", FALSE))
//    {
//        pass_var = 5;
//    }
//    else
//    {
//        pass_var = 0;
//    }
//
//    ImGui::End();
//}