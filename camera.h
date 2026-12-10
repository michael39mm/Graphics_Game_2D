#ifndef CAMERA_H
#define CAMERA_H

// ==========================================
// El player w el camera (zay lab 4)
//  - el 7araka: W/S/A/D (b deltaTime 3ashan nafs el sor3a 3ala ay gehaz)
//  - el laffa: el arrows (yaw w pitch)
//  - el 7odood: el player mayetla3sh barra el scene
//  - el camera: 1st person / 3rd person / top / front / side / interaction
// ==========================================

#include "globals.h"
#include "scene.h"
#include "horror.h"
#include "interaction.h"
#include "tvscare.h"

// Nafs el lab: men yaw w pitch ne7seb front, w ba3den right w up b cross
void updateCameraVectors()
{
    float yawRad = glm::radians(g_yaw);
    float pitchRad = glm::radians(g_pitch);

    glm::vec3 front;
    front.x = std::cos(yawRad) * std::cos(pitchRad);
    front.y = std::sin(pitchRad);
    front.z = std::sin(yawRad) * std::cos(pitchRad);
    g_cameraFront = glm::normalize(front);

    g_cameraRight = glm::normalize(glm::cross(g_cameraFront, WORLD_UP));
    g_cameraUp = glm::normalize(glm::cross(g_cameraRight, g_cameraFront));
}

// El pitch lazem a2al men 90 (law 90 bel zabt el lookAt byeboz - zay el lab)
void clampPitch()
{
    if (g_pitch > 89.0f)
        g_pitch = 89.0f;
    if (g_pitch < -89.0f)
        g_pitch = -89.0f;
}

// El player yerga3 le awel el scene
void resetPlayer()
{
    Scene& s = currentScene();
    g_playerPos = s.playerStart;
    g_yaw = s.startYaw;
    g_pitch = 0.0f;
    updateCameraVectors();
}

// El 7odood: law 3adda el 7ad yerga3 3aleh
// masalan el ooda men -5.6 le 5.6 w enta ro7t 5.8 -> terga3 5.6
bool applyBoundaries()
{
    Scene& s = currentScene();
    glm::vec3 before = g_playerPos;

    g_playerPos.x = glm::clamp(g_playerPos.x, s.boundMin.x, s.boundMax.x);
    g_playerPos.z = glm::clamp(g_playerPos.z, s.boundMin.y, s.boundMax.y);

    return before != g_playerPos;   // true = 5abat fel 7eta
}

// Kol frame (zay processInput fel lab): el zoraar mdoos -> net7arak
void processInput(GLFWwindow* window)
{
    // Fel interaction el camera mash bta3etna
    if (g_interactState != INTERACT_NONE)
        return;

    float speed = PLAYER_SPEED * g_deltaTime;
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        speed *= SPRINT_MULTIPLIER;

    // Net7arak 3al ard bas (men 3'er el pitch) 3ashan manetla3sh fel hawa
    glm::vec3 front = playerFlatFront();
    glm::vec3 right = glm::normalize(glm::cross(front, WORLD_UP));

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        g_playerPos += front * speed;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        g_playerPos -= front * speed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        g_playerPos += right * speed;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        g_playerPos -= right * speed;

    applyBoundaries();

    float turn = ARROW_TURN_SPEED * g_deltaTime;
    bool turned = false;
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
    {
        g_yaw -= turn;
        turned = true;
    }
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
    {
        g_yaw += turn;
        turned = true;
    }
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
    {
        g_pitch += turn;
        turned = true;
    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
    {
        g_pitch -= turn;
        turned = true;
    }

    if (turned)
    {
        clampPitch();
        updateCameraVectors();
    }
}

// El camera el 3adeya (1st aw 3rd person)
void getPlayerCamera(glm::vec3& eye, glm::vec3& target)
{
    if (!g_thirdPerson)
    {
        // 1st person: el camera = 3en el player
        eye = g_playerPos + glm::vec3(0.0f, EYE_HEIGHT, 0.0f);
        target = eye + g_cameraFront;
    }
    else
    {
        // 3rd person: wara el player w fo2 kataf el yemeen shwaya (nos el player el fo2any bayen)
        glm::vec3 front = playerFlatFront();
        glm::vec3 right = glm::normalize(glm::cross(front, WORLD_UP));
        eye = g_playerPos + glm::vec3(0.0f, 2.0f, 0.0f) - front * 2.6f + right * 0.45f;
        target = g_playerPos + glm::vec3(0.0f, 1.5f, 0.0f) + g_cameraFront * 3.0f;
    }
}

// Ortho bel 7agm elly byesa3 el scene kolaha (zay el ortho fel lab 4)
// halfW / halfH: nos el 3ard w nos el ertefa3 elly 3ayzeen nshofhom
glm::mat4 fitOrtho(float halfW, float halfH)
{
    float aspect = (g_screenHeight > 0) ? (float)g_screenWidth / (float)g_screenHeight : 1.0f;

    // Nekabar wa7ed menhom 3ashan el nesba tetzabat ma3 el shasha (mayetmattash)
    if (halfW / aspect > halfH)
        halfH = halfW / aspect;
    else
        halfW = halfH * aspect;

    return glm::ortho(-halfW, halfW, -halfH, halfH, 0.1f, FAR_PLANE);
}

// Ne7seb el view w el projection (kol frame)
void computeCamera()
{
    Scene& s = currentScene();
    float aspect = (g_screenHeight > 0) ? (float)g_screenWidth / (float)g_screenHeight : 1.0f;

    glm::vec3 eye, target;
    glm::vec3 up = WORLD_UP;
    getPlayerCamera(eye, target);
    g_projection = glm::perspective(glm::radians(FOV), aspect, NEAR_PLANE, FAR_PLANE);

    if (g_interactState != INTERACT_NONE)
    {
        // El camera btro7 lel object (lerp) w btrga3
        glm::vec3 objEye, objTarget;
        getObjectCamera(currentScene().objects[g_interactObject], objEye, objTarget);

        float t = 1.0f;
        if (g_interactState == INTERACT_GOING)
            t = smoothStep(g_interactTimer / CAMERA_MOVE_TIME);
        else if (g_interactState == INTERACT_RETURNING)
            t = 1.0f - smoothStep(g_interactTimer / CAMERA_MOVE_TIME);

        // El TV: el camera btelef wara w terga3 (gowa el interaction) - nelef el etegah 7awalen el eye
        float turn = tvCameraTurn();
        if (turn != 0.0f)
        {
            glm::vec3 dir = objTarget - objEye;
            dir = glm::vec3(glm::rotate(glm::mat4(1.0f), glm::radians(turn), WORLD_UP) * glm::vec4(dir, 0.0f));
            objTarget = objEye + dir;
        }

        eye = glm::mix(eye, objEye, t);
        target = glm::mix(target, objTarget, t);
    }
    else if (g_viewMode == VIEW_TOP)
    {
        // Men fo2: el up lazem mayeb2ash (0,1,0) 3ashan el camera bassa ta7t (nafs moshkelet el pitch 90)
        eye = s.viewCenter + glm::vec3(0.0f, 30.0f, 0.0f);
        target = glm::vec3(s.viewCenter.x, 0.0f, s.viewCenter.z);
        up = glm::vec3(0.0f, 0.0f, -1.0f);
        g_projection = fitOrtho(s.viewSize.x * 0.55f, s.viewSize.z * 0.55f);
    }
    else if (g_viewMode == VIEW_FRONT)
    {
        // Men 2odam (men na7yet +z bassa le -z)
        eye = s.viewCenter + glm::vec3(0.0f, 0.0f, 30.0f);
        target = s.viewCenter;
        g_projection = fitOrtho(s.viewSize.x * 0.55f, s.viewSize.y * 0.7f);
    }
    else if (g_viewMode == VIEW_SIDE)
    {
        // Men el gamb (men na7yet +x bassa le -x)
        eye = s.viewCenter + glm::vec3(30.0f, 0.0f, 0.0f);
        target = s.viewCenter;
        g_projection = fitOrtho(s.viewSize.z * 0.55f, s.viewSize.y * 0.7f);
    }

    // El horror: el camera btetrese3
    glm::vec3 shake = getCameraShake();
    eye += shake;
    target += shake * 0.5f;

    g_cameraPos = eye;
    g_viewDir = glm::normalize(target - eye);
    g_view = glm::lookAt(eye, target, up);
}

#endif
