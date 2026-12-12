#ifndef GLOBALS_H
#define GLOBALS_H

// ==========================================
// El 7agat el moshtaraka ben kol el modules (zay awel Lab4Camera.cpp)
// kol variable global beyebda2 b g_ (zay el lab)
// ==========================================

// Windows: glad byeshel <windows.h> elly feh macros esmaha min / max (btboz glm::min) - NOMINMAX byelghehom
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <algorithm>

#include "shader.h"
#include "model.h"

// ===== El shasha =====
int g_screenWidth = 1280;
int g_screenHeight = 720;

// ===== El wa2t =====
float g_deltaTime = 0.0f;   // el wa2t men a5er frame (bel sanya)
float g_time = 0.0f;        // el wa2t men awel el game

// ===== El player =====
glm::vec3 g_playerPos = glm::vec3(0.0f);   // makan el rgleen (y = 0 3al ard)
float g_yaw = -90.0f;                      // el player bayes fein (zay el lab: -90 = na7yet -z)
float g_pitch = 0.0f;                      // fo2 / ta7t (bas lel camera)

const float PLAYER_SPEED = 2.5f;           // metr fel sanya
const float SPRINT_MULTIPLIER = 2.0f;      // Shift = asra3
const float ARROW_TURN_SPEED = 90.0f;      // daraga fel sanya
const float MOUSE_SENSITIVITY = 0.1f;
const float PLAYER_RADIUS = 0.25f;         // el player dayra nos 2otrha 25 cm (lel collision)
const float EYE_HEIGHT = 1.6f;             // ertefa3 3en el player
const float PLAYER_HEIGHT = 1.75f;

// ===== El camera (zay el lab) =====
glm::vec3 g_cameraPos = glm::vec3(0.0f, EYE_HEIGHT, 0.0f);
glm::vec3 g_cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 g_cameraRight = glm::vec3(1.0f, 0.0f, 0.0f);
glm::vec3 g_cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
const glm::vec3 WORLD_UP = glm::vec3(0.0f, 1.0f, 0.0f);

const float FOV = 60.0f;
const float NEAR_PLANE = 0.05f;
const float FAR_PLANE = 100.0f;

glm::vec3 g_viewDir = glm::vec3(0.0f, 0.0f, -1.0f);   // el camera bassa fein bel zabt (7atta fel interaction)
glm::mat4 g_view = glm::mat4(1.0f);
glm::mat4 g_projection = glm::mat4(1.0f);

// ===== El views (el 4 buttons) =====
const int VIEW_PLAYER = 0;   // el 3adi (1st aw 3rd person)
const int VIEW_TOP    = 1;   // men fo2
const int VIEW_FRONT  = 2;   // men 2odam
const int VIEW_SIDE   = 3;   // men el gamb
int  g_viewMode = VIEW_PLAYER;
bool g_thirdPerson = false;  // false = 1st person (3en el player), true = wara el kataf

// ===== El scenes =====
const int SCENE_HOUSE  = 0;
const int SCENE_GARAGE = 1;
const int SCENE_COUNT  = 2;
int g_currentScene = SCENE_HOUSE;   // el ooda elly enta fiha delwa2ty (btet3'ayar lewa7daha lama te3dy el bab)

// El bab ben el ooda w el garage: nos el bab x = 3, 3ardo 1.1 metr, el 7eta 3and z = 5
const float DOOR_X = 3.0f;
const float DOOR_HALF = 0.24f;      // nos el fat7a ben el 3awameed (0.49) na2es nos 2otr el player (0.25)
const float DOOR_Z = 5.02f;         // law z akbar men keda -> enta fel garage

// ===== El horror =====
bool g_horror = false;

// ===== El mouse (zay el lab: right click + move = look) =====
bool   g_mouseLookActive = false;
bool   g_firstMouse = true;
double g_lastMouseX = 0.0;
double g_lastMouseY = 0.0;

// Masafa 3ala el ard bas (x w z), mesh bel ertefa3
float flatDistance(glm::vec3 a, glm::vec3 b)
{
    return glm::length(glm::vec2(a.x - b.x, a.z - b.z));
}

// Men 0 le 1 bena3ooma (bteb2a bate2a fel awel w el a5er)
// masalan 0.5 -> 0.5, 0.1 -> 0.028
float smoothStep(float t)
{
    t = glm::clamp(t, 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

#endif
