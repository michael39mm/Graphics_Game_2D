#ifndef TVSCARE_H
#define TVSCARE_H

// ==========================================
// El TV jump scare (fel beit bas) - kolo gowa interaction wa7da (E), b el wa2t:
//  0.0 -> 2.0 : el camera 3al TV, el shasha alwanha btet3'ayar w maktoob "LOOK BEHIND YOU"
//  2.0 -> 2.6 : el camera btelef wara lewa7daha (180 daraga)
//  2.6 -> 3.8 : bassa wara... mafeesh 7aga (w el mask byetla3 3al shasha w enta mesh shayfo)
//  3.8 -> 4.4 : el camera btelef terga3 3al TV: el mask 3al shasha 7amra
//  4.4 -> 5.0 : el mask byenot men el shasha le weshak (w el camera btetrese3 shwaya)
//  5.0 -> 5.6 : yefdal 2odamak shwaya
//  ba3d keda: el camera btrga3 lel player w el TV byerga3 zay ma kan (mafeesh shasha w mafeesh mask)
// ==========================================

#include "globals.h"
#include "scene.h"
#include "interaction.h"
#include "hud.h"

const float TV_MESSAGE_END = 2.0f;   // el kalam
const float TV_TURN_TIME   = 0.6f;   // el laffa bta5od 2ad eh
const float TV_BACK_START  = 3.8f;   // emta terga3 tbos 3al TV
const float TV_MASK_START  = 2.5f;   // el mask byetla3 3al shasha (wa2t ma enta bases wara)
const float TV_RUSH_START  = 4.4f;
const float TV_RUSH_TIME   = 0.6f;
const float TV_TOTAL       = 5.6f;   // el interaction kolaha (animDuration bta3 el TV)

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

// El TV shaghal delwa2ty? w ba2alo 2ad eh (t bel sawany)
bool tvTime(float& t)
{
    int i = findTV();
    if (i == -1 || !currentScene().objects[i].active)
        return false;

    t = currentScene().objects[i].animTime;
    return true;
}

// El laffa bta3et el camera (bel daraga): 0 = bassa 3al TV, 180 = bassa wara
float tvCameraTurn()
{
    float t;
    if (!tvTime(t))
        return 0.0f;

    if (t < TV_MESSAGE_END)
        return 0.0f;
    if (t < TV_MESSAGE_END + TV_TURN_TIME)
        return 180.0f * smoothStep((t - TV_MESSAGE_END) / TV_TURN_TIME);
    if (t < TV_BACK_START)
        return 180.0f;
    if (t < TV_BACK_START + TV_TURN_TIME)
        return 180.0f * (1.0f - smoothStep((t - TV_BACK_START) / TV_TURN_TIME));
    return 0.0f;
}

// Kol frame: nour el TV (point light 1) byeb2a nafs lon el shasha, w a7mar lama el mask yetla3
void updateTvScare()
{
    int i = findTV();
    float t;
    if (i == -1 || !tvTime(t))
        return;

    SceneObject& tv = currentScene().objects[i];

    // El mask byenot (4.4 sanya): el sreeka marra wa7da
    // masalan frame fat 4.38 w el ba3do 4.41 -> 3addena el 4.4 fa nshaghal el sot
    static float lastT = 0.0f;
    if (lastT < TV_RUSH_START && t >= TV_RUSH_START)
        playSound("mask_scream.wav");
    lastT = t;

    // Men 4.4 sanya (el mask byenot): el camera btetrese3 shwaya w el ra3sha bt2el le7ad el a5er
    if (t >= TV_RUSH_START)
        g_scareShake = 0.6f * (1.0f - (t - TV_RUSH_START) / (TV_TOTAL - TV_RUSH_START));

    if (tv.lightIndex == -1)
        return;

    if (t < TV_MASK_START)
    {
        g_lightTint[tv.lightIndex] = screenColor(t) * 1.3f;
        g_lightBoost[tv.lightIndex] = 0.6f;
    }
    else
    {
        g_lightTint[tv.lightIndex] = glm::vec3(1.0f, 0.15f, 0.1f);   // a7mar
    }
}

// Nersem el shasha (lon + kalam) bel HUD shader fo2 el TV (bas wa2t el interaction)
void drawTvScreen(const glm::mat4& view, const glm::mat4& projection)
{
    int i = findTV();
    float t;
    if (i == -1 || !tvTime(t))
        return;

    SceneObject& tv = currentScene().objects[i];

    g_hudShader->use();
    g_hudBase = projection * view * screenMatrix(tv);
    g_hudAspect = SCREEN_H / SCREEN_W;
    glDepthFunc(GL_LEQUAL);   // el kalam fe nafs makan el lon: lazem yetrsem fo2o

    if (t < TV_MASK_START)
    {
        glm::vec3 c = screenColor(t);
        drawRect(-1.0f, -1.0f, 2.0f, 2.0f, glm::vec4(c, 1.0f));

        // El kalam beyban w ye5tefy bboto2 (marra kol sanya)
        if (sin(t * 3.0f) > -0.6f)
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

// El mask: 3al shasha (ba3d TV_MASK_START) aw byenot men el shasha le weshak (ba3d TV_RUSH_START)
// byetrsem bel lighting shader zay ay model (el ma3moola fel render.h)
bool getTvMask(glm::vec3& position, float& rotationY, float& height)
{
    int i = findTV();
    float t;
    if (i == -1 || !tvTime(t) || t < TV_MASK_START)
        return false;

    SceneObject& tv = currentScene().objects[i];
    glm::vec3 forward(sin(glm::radians(tv.rotationY)), 0.0f, cos(glm::radians(tv.rotationY)));
    glm::vec3 start = screenCenter(tv) - glm::vec3(0.0f, 0.2f, 0.0f) + forward * 0.08f;   // ta7t el mask, 2odam el shasha shwaya
    float startHeight = 0.4f;

    position = start;
    rotationY = tv.rotationY;
    height = startHeight;

    if (t >= TV_RUSH_START)
    {
        // Men el shasha le 2odam el camera bel zabt (smoothStep 3ashan yebda2 bate2 w yesra3)
        t = smoothStep((t - TV_RUSH_START) / TV_RUSH_TIME);
        // g_viewDir = el camera bassa fein delwa2ty (fel interaction mesh g_cameraFront bta3 el player)
        glm::vec3 target = g_cameraPos + g_viewDir * 0.45f - glm::vec3(0.0f, 0.25f, 0.0f);
        position = glm::mix(start, target, t);
        height = glm::mix(startHeight, 0.5f, t);

        // Bybos 3aleek
        rotationY = glm::degrees(atan2(g_cameraPos.x - position.x, g_cameraPos.z - position.z));
    }

    return true;
}

#endif
