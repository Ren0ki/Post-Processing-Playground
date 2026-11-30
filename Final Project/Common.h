#pragma once
#include <glm/glm.hpp>

//====================GLOBAL VARIABLES====================//

//INTS
extern int autoFlag = 0;
extern int pass_var = 0;
extern int frames = 5;

//FLOATS
extern float aspect;
extern float angle = 0.0f;
extern float xPos_var = 0.001f;
extern float yPos_var = 0.001f;
extern float zPos_var = 0.001f;
extern float scale = 1.0f;
extern float shine = 1.0f;
extern float fov = 90.0f;
extern float vpWidth = 1024;
extern float vpHeight = 512;


//STATIC FLOATS
extern float xCamPos_var = 0.0f;
extern float yCamPos_var = 0.0f;
extern float zCamPos_var = 0.0f;
extern float specExp_var = 50.0f;
extern float pointLightPos_var = 2.0f;

//STATIC INTS
extern int tex_var = 1;

//DOUBLES
extern double xoffset = 0.0;
extern double yoffset = 0.0;

//GLOBAL PVM VARS
glm::mat4 trans = glm::mat4(xPos_var);
glm::mat4 M = glm::mat4(1.0f);
glm::mat4 V = glm::mat4(1.0f);
glm::mat4 P = glm::mat4(1.0f);

//POST PROCESSING BOOLS
extern bool auto_rotate = false;
extern bool chromatic = false;
extern bool motion = false;
extern bool depth = false;
extern bool noise = false;
extern bool bloom = false;