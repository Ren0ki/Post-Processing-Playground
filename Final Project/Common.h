#pragma once

#include <glm/glm.hpp>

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