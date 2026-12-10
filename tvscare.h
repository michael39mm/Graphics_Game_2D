#ifndef TVSCARE_H
#define TVSCARE_H

// ==========================================
// El TV jump scare (fel beit bas)
//  1) E 3al TV: el camera btro7 lel TV, el shasha alwanha btet3'ayar w maktoob "LOOK BEHIND YOU"
//  2) ba3d ma el camera terga3: el kalam fadel 3al shasha (TV_MESSAGE)
//  3) lama tbos wara (b3eed 3an el TV aktar men 120 daraga): el mask yetla3 3al shasha (TV_MASK)
//  4) lama terga3 tbos 3al TV: el mask byenot men el shasha le weshak (TV_RUSH)
//  5) ba3d keda el TV byerga3 zay ma kan (TV_OFF) - el object raga3 le 7alto el asleya
// ==========================================

#include "globals.h"
#include "scene.h"
#include "interaction.h"
#include "hud.h"

const int TV_OFF     = 0;
const int TV_MESSAGE = 1;
const int TV_MASK    = 2;
const int TV_RUSH    = 3;

int   g_tvState = TV_OFF;
float g_tvTimer = 0.0f;
float g_tvColorTime = 0.0f;   // el wa2t bta3 el alwan (3ashan tet3'ayar bboto2)

const float RUSH_TIME = 0.6f;   // el mask byewsal le weshak f 2ad eh
const float RUSH_HOLD = 0.5f;   // w yefdal 2odamak 2ad eh

// Makan el shasha 3al TV (bel metr, nesba le nos el TV men ta7t):
// el TV 3ard-o ~0.89 w ertefa3o 0.55, w el shasha 3al shmal shwaya (el zoraayer 3al yemeen)
const float SCREEN_X = -0.077f;   // shmal / yemeen (men 2odam el TV)
const float SCREEN_Y = 0.275f;    // nos el shasha fo2 ta7t el TV
const float SCREEN_Z = 0.27f;     // 2odam el TV b 2ad eh (2odam el ezaaz el ma7doob bta3 el shasha)
const float SCREEN_W = 0.62f;
const float SCREEN_H = 0.46f;

// El TV object fel scene el 7alya (-1 law mesh mawgood, masalan fel garage)
int findTV()
{
    Scene& s = currentScene();
    for (int i = 0; i < (int)s.objects.size(); i++)
    {
        if (s.objects[i].animType == ANIM_FLASH)
            return i;
    }
    return -1;
}

// El mask (nesta3mel nafs el model bta3 el mask elly 3al shama3a)
Model* findMaskModel()
{
    Scene& s = g_scenes[SCENE_HOUSE];
    for (int i = 0; i < (int)s.objects.size(); i++)
    {
        if (s.objects[i].name == "MASK")
            return s.objects[i].model;
    }
    return nullptr;
}

// Matrix el shasha: men (-1..1, -1..1) le makan el shasha 3al TV fel world
glm::mat4 screenMatrix(const SceneObject& tv)
{
    glm::mat4 m = glm::translate(glm::mat4(1.0f), tv.position);
    m = glm::rotate(m, glm::radians(tv.rotationY), WORLD_UP);
    m = glm::translate(m, glm::vec3(SCREEN_X, SCREEN_Y, SCREEN_Z));
    m = glm::scale(m, glm::vec3(SCREEN_W * 0.5f, SCREEN_H * 0.5f, 1.0f));
    return m;
}

// Nos el shasha fel world
glm::vec3 screenCenter(const SceneObject& tv)
{
    return glm::vec3(screenMatrix(tv) * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
}

// Lon el shasha: alwan btet3'ayar bboto2 (laffa kamla 3al alwan kol 3 sawany ta2reeban)
// mesh flashes: kol lon bey3'ayar lel tany b na3ooma
glm::vec3 screenColor(float t)
{
    float h = t * 0.35f;
    return glm::vec3(0.5f + 0.5f * cos(6.2832f * h),
                     0.5f + 0.5f * cos(6.2832f * (h + 0.33f)),
                     0.5f + 0.5f * cos(6.2832f * (h + 0.67f))) * 0.85f + glm::vec3(0.1f);
}

// Kol frame: el anta2olat ben el 7alat + nour el TV
void updateTvScare()
{
    int i = findTV();
    if (i == -1)
        return;

    SceneObject& tv = currentScene().objects[i];
    g_tvColorTime += g_deltaTime;

    // Wa2t el interaction: el shasha shaghala, w ba3d ma ye5las yefdal el kalam
    if (tv.active)
        g_tvState = TV_MESSAGE;

    float angle = angleToObject(tv);
    float distance = flatDistance(tv.position, g_playerPos);

    if (g_tvState == TV_MESSAGE && !tv.active && g_interactState == INTERACT_NONE && angle > 120.0f)
    {
        // Bast wara: el mask yetla3 3al shasha (enta mesh shayfo)
        g_tvState = TV_MASK;
    }
    else if (g_tvState == TV_MASK && angle < 25.0f && distance < 8.0f)
    {
        // Rege3t bast 3al TV: el mask byenot 3aleek
        g_tvState = TV_RUSH;
        g_tvTimer = 0.0f;
    }
    else if (g_tvState == TV_RUSH)
    {
        g_tvTimer += g_deltaTime;
        if (g_tvTimer > RUSH_TIME + RUSH_HOLD)
            g_tvState = TV_OFF;   // el TV byerga3 zay ma kan
    }

    // Nour el TV (point light 1) byeb2a nafs lon el shasha
    if (g_tvState == TV_MESSAGE && tv.lightIndex != -1)
    {
        g_lightTint[tv.lightIndex] = screenColor(g_tvColorTime) * 1.3f;
        g_lightBoost[tv.lightIndex] = 0.6f;
    }
    else if ((g_tvState == TV_MASK || g_tvState == TV_RUSH) && tv.lightIndex != -1)
    {
        g_lightTint[tv.lightIndex] = glm::vec3(1.0f, 0.15f, 0.1f);   // a7mar
    }
}

void resetTvScare()
{
    g_tvState = TV_OFF;
    g_tvTimer = 0.0f;
}

// Nersem el shasha (lon + kalam) bel HUD shader fo2 el TV
void drawTvScreen(const glm::mat4& view, const glm::mat4& projection)
{
    int i = findTV();
    if (i == -1 || g_tvState == TV_OFF)
        return;

    SceneObject& tv = currentScene().objects[i];

    g_hudShader->use();
    g_hudBase = projection * view * screenMatrix(tv);
    g_hudAspect = SCREEN_H / SCREEN_W;
    glDepthFunc(GL_LEQUAL);   // el kalam fe nafs makan el lon: lazem yetrsem fo2o

    if (g_tvState == TV_MESSAGE)
    {
        glm::vec3 c = screenColor(g_tvColorTime);
        drawRect(-1.0f, -1.0f, 2.0f, 2.0f, glm::vec4(c, 1.0f));

        // El kalam beyban w ye5tefy bboto2 (marra kol sanya)
        if (sin(g_tvColorTime * 3.0f) > -0.6f)
        {
            drawTextShadow("LOOK", 0.0f, 0.12f, 0.042f, glm::vec4(1.0f), true);
            drawTextShadow("BEHIND YOU", 0.0f, -0.42f, 0.042f, glm::vec4(1.0f), true);
        }
    }
    else
    {
        drawRect(-1.0f, -1.0f, 2.0f, 2.0f, glm::vec4(0.08f, 0.0f, 0.0f, 1.0f));   // shasha 7amra 2atma
    }

    glDepthFunc(GL_LESS);
    g_hudBase = glm::mat4(1.0f);
    g_hudAspect = 0.0f;
}

// El mask: 3al shasha (TV_MASK) aw byenot men el shasha le weshak (TV_RUSH)
// byetrsem bel lighting shader zay ay model (el ma3moola fel render.h)
bool getTvMask(glm::vec3& position, float& rotationY, float& height)
{
    int i = findTV();
    if (i == -1 || (g_tvState != TV_MASK && g_tvState != TV_RUSH))
        return false;

    SceneObject& tv = currentScene().objects[i];
    glm::vec3 forward(sin(glm::radians(tv.rotationY)), 0.0f, cos(glm::radians(tv.rotationY)));
    glm::vec3 start = screenCenter(tv) - glm::vec3(0.0f, 0.2f, 0.0f) + forward * 0.08f;   // ta7t el mask, 2odam el shasha shwaya
    float startHeight = 0.4f;

    position = start;
    rotationY = tv.rotationY;
    height = startHeight;

    if (g_tvState == TV_RUSH)
    {
        // Men el shasha le 2odam el camera bel zabt (smoothStep 3ashan yebda2 bate2 w yesra3)
        float t = smoothStep(g_tvTimer / RUSH_TIME);
        glm::vec3 target = g_cameraPos + g_cameraFront * 0.45f - glm::vec3(0.0f, 0.25f, 0.0f);
        position = glm::mix(start, target, t);
        height = glm::mix(startHeight, 0.5f, t);

        // Bybos 3aleek
        rotationY = glm::degrees(atan2(g_cameraPos.x - position.x, g_cameraPos.z - position.z));
    }

    return true;
}

#endif
