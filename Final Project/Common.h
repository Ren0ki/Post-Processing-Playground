#pragma once
#include <glm/glm.hpp>

//====================GLOBAL VARIABLES====================//

//INTS
extern int autoFlag = 0;

//FLOATS
extern float aspect;
extern float angle = 0.0f;
extern float autoAngle = 0.0f;
extern float xPos_var = 0.001f;
extern float yPos_var = -0.25f;
extern float zPos_var = 0.001f;
extern float scale = 1.0f;
extern float vpWidth = 1024;
extern float vpHeight = 512;
extern float crystal_var = 0.25f;
extern float bloom_var = 1.5f;
extern float b_var = 0.01f;
extern float g_var = -0.001f;
extern  float r_var = 0.0f;
extern float motion_var = 30.0f;


//STATIC FLOATS
extern float xCamPos_var = 0.0f;
extern float yCamPos_var = 0.0f;
extern float zCamPos_var = 0.0f;

//STATIC INTS
extern int tex_var = 1;
extern int currPos = 0;
extern int lastPos = 0;
extern int deltaPos = 0;
extern int sign_var = 0;
extern int lastSign = 0;
extern int currSign = 0;

//DOUBLES
double currTime = 0;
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
extern bool disabled = false;
extern bool isGrav = false;
extern bool music = true;

//GRAVITY
float gravity = -0.98f;
float vy = 0.0f;
float y = 0.0f;