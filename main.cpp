// ==========================================
// Scream 3D - DMET 502 Project 2
// el player (Sidney) byelef f 2 scenes (beit Casey w el garage), w Ghostface barra...
//
// el files:
//  globals.h      el variables el moshtaraka (g_...)
//  shader.h       el Shader class (zay learnopengl / lab 5)
//  mesh.h         7etta men model (VAO/VBO/EBO + textures)
//  model.h        Assimp: ye2ra el .obj / .fbx / .gltf
//  textures.h     sowar el ard w el 7itan
//  shapes.h       cube / 7eta / ard bel code (zay createMesh fel lab 4)
//  scene.h        el 2 scenes: el objects w amakenhom w el nour
//  horror.h       el horror mode (H)
//  interaction.h  el E: el masafa w el zawya w el camera w el 7araka
//  lights.h       el directional + point + spot (zay lab 5)
//  camera.h       el player w el camera (zay lab 4) + el 4 views
//  hud.h          el buttons w el kalam 3al shasha
//  tvscare.h      el TV jump scare ("LOOK BEHIND YOU" -> el mask byenot 3aleek)
//  render.h       el rasm
// ==========================================

#include "globals.h"

// El implementation bta3 stb_image marra wa7da bas fel project kolo (zay model.h bta3 el lab)
// law 3amalt define tany f file tany hayetla3 "LNK2005: already defined"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#undef STB_IMAGE_IMPLEMENTATION

// Nafs el kalam lel miniaudio (el aswat): el implementation marra wa7da hena bas
#define MINIAUDIO_IMPLEMENTATION
#include "sound.h"
#undef MINIAUDIO_IMPLEMENTATION

#include "textures.h"
#include "shapes.h"
#include "scene.h"
#include "horror.h"
#include "interaction.h"
#include "lights.h"
#include "camera.h"
#include "hud.h"
#include "tvscare.h"
#include "render.h"
#include "collision.h"

// Kol scene fakra el player kan fein (3ashan lama nerga3laha nerga3 nafs el makan)

// ===== El views (el 4 buttons) =====

// Top / Front / Side: law dost 3al view elly enta feh terga3 lel 3adi
void setView(int view)
{
    if (g_interactState != INTERACT_NONE)
        return;

    if (g_viewMode == view)
        g_viewMode = VIEW_PLAYER;
    else
        g_viewMode = view;
}

// Perspective: yeb2a 1st <-> 3rd person w yerga3 lel 3adi
void togglePerspective()
{
    if (g_interactState != INTERACT_NONE)
        return;

    g_thirdPerson = !g_thirdPerson;
    g_viewMode = VIEW_PLAYER;
}

// ===== El scenes (5 / 6): ne2fez le ay ooda fe ay wa2t (wala nemshy men el bab) =====
// kol ooda befakar enta konta fen fiha: masalan sebt el garage 3and el 3arabeya -> 6 traga3ak 3and el 3arabeya
glm::vec3 g_savedPos[SCENE_COUNT];
float g_savedYaw[SCENE_COUNT];

void switchScene(int scene)
{
    if (scene == g_currentScene)
        return;

    cancelInteraction();

    g_savedPos[g_currentScene] = g_playerPos;
    g_savedYaw[g_currentScene] = g_yaw;

    g_currentScene = scene;
    g_playerPos = g_savedPos[scene];
    g_yaw = g_savedYaw[scene];
    g_pitch = 0.0f;
    updateCameraVectors();
}

// ===== Callbacks (zay el lab) =====

void framebufferSizeCallback(GLFWwindow* /*window*/, int width, int height)
{
    g_screenWidth = width;
    g_screenHeight = height;
    glViewport(0, 0, width, height);
}

void keyCallback(GLFWwindow* window, int key, int /*scancode*/, int action, int /*mods*/)
{
    if (action != GLFW_PRESS)
        return;

    switch (key)
    {
    case GLFW_KEY_ESCAPE:
        glfwSetWindowShouldClose(window, true);
        break;

    case GLFW_KEY_E:
        startInteraction();
        break;

    case GLFW_KEY_1:
        setView(VIEW_TOP);
        break;
    case GLFW_KEY_2:
        setView(VIEW_FRONT);
        break;
    case GLFW_KEY_3:
        setView(VIEW_SIDE);
        break;
    case GLFW_KEY_4:
    case GLFW_KEY_P:
        togglePerspective();
        break;

    case GLFW_KEY_5:
    case GLFW_KEY_F1:
        switchScene(SCENE_HOUSE);
        break;
    case GLFW_KEY_6:
    case GLFW_KEY_F2:
        switchScene(SCENE_GARAGE);
        break;

    case GLFW_KEY_H:
        toggleHorror();
        break;

    case GLFW_KEY_L:
        toggleLamp();
        break;
    case GLFW_KEY_M:
        cycleMoon();
        break;
    case GLFW_KEY_K:
        toggleFlashlight();
        break;

    case GLFW_KEY_R:
        cancelInteraction();
        resetPlayer();
        break;
    }
}

// Left click 3al buttons | right click + mouse = nbos (zay el lab)
void mouseButtonCallback(GLFWwindow* window, int button, int action, int /*mods*/)
{
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
    {
        double mx, my;
        glfwGetCursorPos(window, &mx, &my);

        // Men pixels le NDC (-1 le 1), w el y ma2loob (el pixels btebda2 men fo2)
        int winW, winH;
        glfwGetWindowSize(window, &winW, &winH);
        float x = (float)(mx / winW) * 2.0f - 1.0f;
        float y = 1.0f - (float)(my / winH) * 2.0f;

        int b = buttonAt(x, y);
        if (b != -1)
        {
            if (g_buttons[b].view == -1)
                togglePerspective();
            else
                setView(g_buttons[b].view);
        }
        return;
    }

    if (button != GLFW_MOUSE_BUTTON_RIGHT)
        return;

    if (action == GLFW_PRESS)
    {
        g_mouseLookActive = true;
        g_firstMouse = true;
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    }
    else if (action == GLFW_RELEASE)
    {
        g_mouseLookActive = false;
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }
}

void cursorPosCallback(GLFWwindow* /*window*/, double xpos, double ypos)
{
    if (!g_mouseLookActive || g_interactState != INTERACT_NONE)
        return;

    if (g_firstMouse)
    {
        g_lastMouseX = xpos;
        g_lastMouseY = ypos;
        g_firstMouse = false;
        return;
    }

    float xOffset = (float)(xpos - g_lastMouseX);
    float yOffset = (float)(g_lastMouseY - ypos);
    g_lastMouseX = xpos;
    g_lastMouseY = ypos;

    g_yaw += xOffset * MOUSE_SENSITIVITY;
    g_pitch += yOffset * MOUSE_SENSITIVITY;
    clampPitch();
    updateCameraVectors();
}

int main()
{
    if (!glfwInit())
        return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(g_screenWidth, g_screenHeight, "Scream 3D", nullptr, nullptr);
    if (!window)
    {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetKeyCallback(window, keyCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetCursorPosCallback(window, cursorPosCallback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to init GLAD\n";
        return -1;
    }

    glfwGetFramebufferSize(window, &g_screenWidth, &g_screenHeight);
    glViewport(0, 0, g_screenWidth, g_screenHeight);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // ===== Setup (marra wa7da) =====
    g_lightingShader = new Shader("shaders/lighting.vs", "shaders/lighting.fs");
    g_lampShader = new Shader("shaders/lamp.vs", "shaders/lamp.fs");
    initHud();

    createShapes();
    loadSceneTextures();
    buildScenes();
    loadSceneModels();
    computeCollisionBoxes();   // box lekol model (lazem ba3d el load)
    initSound();
    g_playerModel = new Model(findModelFile("assets/player"), "floor");   // el model gay ma3ah ard mdawara: mesh 3ayzeenha

    for (int i = 0; i < SCENE_COUNT; i++)
    {
        g_savedPos[i] = g_scenes[i].playerStart;
        g_savedYaw[i] = g_scenes[i].startYaw;
    }
    resetPlayer();

    float lastFrame = (float)glfwGetTime();

    std::cout <<
        "Controls:\n"
        "  W/A/S/D move   Shift = faster   Arrows (or hold right mouse) = look\n"
        "  E interact   1 top   2 front   3 side   4 / P = 1st <-> 3rd person\n"
        "  5 / F1 = house   6 / F2 = garage (or walk through the front door)   H = horror\n"
        "  L lamp   M moon   K flashlight   R reset   Esc quit\n\n";

    // ===== El game loop =====
    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = (float)glfwGetTime();
        g_deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        if (g_deltaTime > 0.05f)
            g_deltaTime = 0.05f;   // law frame et2a5ar awy (nafs el 2D project)
        g_time = currentFrame;

        processInput(window);
        updateInteraction();
        updateTvScare();
        updateHorror();
        updateWatchers();
        updateBooks();
        updateLights();
        updateSound();
        computeCamera();

        glm::vec3 sky = currentScene().skyColor;
        glClearColor(sky.r, sky.g, sky.b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        drawScene();
        drawHud();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    destroyShape(g_cube);
    destroyShape(g_wallShape);
    destroyShape(g_floorShape);
    cleanupSound();
    glfwTerminate();
    return 0;
}
