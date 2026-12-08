#ifndef INTERACTION_H
#define INTERACTION_H

// ==========================================
// El interaction (E)
//  1) lazem tkoon 2orayeb (masafa <= range) w bas 3aleh (zawya <= maxAngle)
//  2) el camera btro7 lel object fe sanya (GOING)
//  3) el object yet7arak (PLAYING)
//  4) el camera btrga3 (RETURNING) w el object byerga3 zay ma kan
// law dost E w enta ba3eed aw mesh bas: mafeesh 7aga
// ==========================================

#include "globals.h"
#include "scene.h"
#include "horror.h"

const int INTERACT_NONE      = 0;
const int INTERACT_GOING     = 1;
const int INTERACT_PLAYING   = 2;
const int INTERACT_RETURNING = 3;

const float CAMERA_MOVE_TIME = 1.0f;   // el camera bta5od sanya ro7 w sanya rogoo3

int   g_interactState = INTERACT_NONE;
int   g_interactObject = -1;    // rakam el object fel scene
float g_interactTimer = 0.0f;

float g_lightBoost[NR_POINT_LIGHTS] = { 0.0f, 0.0f, 0.0f, 0.0f };   // nour zyada men el interaction

Scene& currentScene()
{
    return g_scenes[g_currentScene];
}

// El player bayes fein 3al ard (men 3'er el pitch)
glm::vec3 playerFlatFront()
{
    float yawRad = glm::radians(g_yaw);
    return glm::normalize(glm::vec3(cos(yawRad), 0.0f, sin(yawRad)));
}

// Nos el object (el camera btbos 3aleh)
glm::vec3 objectCenter(const SceneObject& o)
{
    return o.position + glm::vec3(0.0f, o.size.y * 0.5f, 0.0f);
}

// El zawya ben "el player bayes fein" w "el object fein" (bel daraga)
// masalan el object 2odamo bel zabt = 0, 3ala gambo = 90
float angleToObject(const SceneObject& o)
{
    glm::vec3 toObject = o.position - g_playerPos;
    toObject.y = 0.0f;
    if (glm::length(toObject) < 0.001f)
        return 0.0f;

    float d = glm::dot(glm::normalize(toObject), playerFlatFront());
    return glm::degrees(acos(glm::clamp(d, -1.0f, 1.0f)));
}

bool canInteract(const SceneObject& o)
{
    if (!o.interactive)
        return false;

    return flatDistance(o.position, g_playerPos) <= o.range && angleToObject(o) <= o.maxAngle;
}

// A2rab object yenfa3 nedoos E 3aleh (-1 law mafeesh)
int findInteractable()
{
    Scene& s = currentScene();
    int best = -1;
    float bestDistance = 1e9f;

    for (int i = 0; i < (int)s.objects.size(); i++)
    {
        if (!canInteract(s.objects[i]))
            continue;

        float d = flatDistance(s.objects[i].position, g_playerPos);
        if (d < bestDistance)
        {
            bestDistance = d;
            best = i;
        }
    }

    return best;
}

// A2rab object interactive (7atta law mesh bas 3aleh) - lel HUD ("TURN TO FACE ...")
int findNearbyObject()
{
    Scene& s = currentScene();
    int best = -1;
    float bestDistance = 1e9f;

    for (int i = 0; i < (int)s.objects.size(); i++)
    {
        const SceneObject& o = s.objects[i];
        float d = flatDistance(o.position, g_playerPos);
        if (o.interactive && d <= o.range && d < bestDistance)
        {
            bestDistance = d;
            best = i;
        }
    }

    return best;
}

void startInteraction()
{
    if (g_interactState != INTERACT_NONE)
        return;

    int i = findInteractable();
    if (i == -1)
        return;

    g_interactObject = i;
    g_interactState = INTERACT_GOING;
    g_interactTimer = 0.0f;
}

// Kol frame: el timer + el anta2olat (GOING -> PLAYING -> RETURNING -> NONE)
void updateInteraction()
{
    for (int i = 0; i < NR_POINT_LIGHTS; i++)
        g_lightBoost[i] = 0.0f;

    if (g_interactState == INTERACT_NONE)
        return;

    SceneObject& o = currentScene().objects[g_interactObject];
    g_interactTimer += g_deltaTime;

    if (g_interactState == INTERACT_GOING && g_interactTimer >= CAMERA_MOVE_TIME)
    {
        g_interactState = INTERACT_PLAYING;
        g_interactTimer = 0.0f;
        o.active = true;
    }
    else if (g_interactState == INTERACT_PLAYING)
    {
        o.animTime = g_interactTimer;

        // El nour elly ma3ah: byenawar w yerga3 (sin men 0 le 1 le 0)
        if (o.lightIndex != -1)
            g_lightBoost[o.lightIndex] = 1.5f * sin(3.14159f * g_interactTimer / o.animDuration);

        if (g_interactTimer >= o.animDuration)
        {
            // Nraga3 el object zay ma kan
            o.active = false;
            o.animTime = 0.0f;
            g_interactState = INTERACT_RETURNING;
            g_interactTimer = 0.0f;
        }
    }
    else if (g_interactState == INTERACT_RETURNING && g_interactTimer >= CAMERA_MOVE_TIME)
    {
        g_interactState = INTERACT_NONE;
        g_interactObject = -1;
    }
}

// Lw 3ayez nel3'y el interaction (masalan 3'ayarna el scene)
void cancelInteraction()
{
    if (g_interactObject != -1)
    {
        SceneObject& o = currentScene().objects[g_interactObject];
        o.active = false;
        o.animTime = 0.0f;
    }
    g_interactState = INTERACT_NONE;
    g_interactObject = -1;
}

// El matrix bta3 el 7araka: value = el daraga / el masafa / el zyada (7asab el no3)
// - laffa: translate(pivot) * rotate * translate(-pivot) -> byelef 7awalen el pivot mesh 7awalen nos el object
//   masalan el bab: el pivot 3ala el 7erf (-0.5, 0, 0) fa byelef 7awalen el mafasla
glm::mat4 motionMatrix(int type, glm::vec3 axis, glm::vec3 pivot, float value)
{
    glm::mat4 m = glm::mat4(1.0f);

    if (type == ANIM_ROTATE || type == ANIM_SWING || type == ANIM_SPIN)
    {
        m = glm::translate(m, pivot);
        m = glm::rotate(m, glm::radians(value), axis);
        m = glm::translate(m, -pivot);
    }
    else if (type == ANIM_TRANSLATE || type == ANIM_SHAKE)
    {
        m = glm::translate(m, axis * value);
    }
    else if (type == ANIM_SCALE)
    {
        m = glm::scale(m, glm::vec3(1.0f + value));
    }

    return m;
}

// El 2eema fel interaction: kolaha btebda2 men 0 w btrga3 0 fel a5er (3ashan el object yerga3 zay ma kan)
// p = men 0 le 1 (el 7araka ba2alha 2ad eh)
float interactionValue(const SceneObject& o, float p)
{
    float wave = sin(3.14159f * p);   // 0 -> 1 -> 0

    if (o.animType == ANIM_ROTATE || o.animType == ANIM_TRANSLATE || o.animType == ANIM_SCALE)
        return o.animAmount * wave;
    if (o.animType == ANIM_SPIN)
        return 360.0f * o.animAmount * smoothStep(p);           // laffat kamla -> byerga3 nafs el makan
    if (o.animType == ANIM_SHAKE)
        return o.animAmount * sin(p * 90.0f) * wave;
    if (o.animType == ANIM_SWING)
        return o.animAmount * sin(p * 6.2832f * 2.0f) * wave;   // rayeh gay marteen

    return 0.0f;
}

// El 2eema fel horror: mestamera tool ma el horror shaghal
float horrorValue(const SceneObject& o, float t)
{
    if (o.horrorType == ANIM_ROTATE)
        return o.horrorAmount * (0.5f + 0.5f * sin(t * 0.8f));          // el bab beyetfete7 w ye2fel bboto2
    if (o.horrorType == ANIM_TRANSLATE)
        return o.horrorAmount * sin(t * 0.35f);                         // Ghostface byemshy rayeh gay
    if (o.horrorType == ANIM_SCALE)
        return o.horrorAmount * (0.5f + 0.5f * sin(t * 2.0f));
    if (o.horrorType == ANIM_SPIN)
        return t * o.horrorAmount * 360.0f;                             // amount laffa fel sanya
    if (o.horrorType == ANIM_SHAKE)
        return o.horrorAmount * sin(t * 60.0f) * (sin(t * 1.7f) > 0.2f ? 1.0f : 0.0f);
    if (o.horrorType == ANIM_SWING)
        return o.horrorAmount * sin(t * 2.0f);

    return 0.0f;
}

// El 7araka el kamla bta3et el object delwa2ty (horror + interaction)
glm::mat4 getObjectAnimMatrix(const SceneObject& o)
{
    glm::mat4 m = glm::mat4(1.0f);

    if (g_horror && o.horrorType != ANIM_NONE)
        m = m * motionMatrix(o.horrorType, o.horrorAxis, o.horrorPivot, horrorValue(o, g_horrorTime));

    if (o.active)
    {
        float p = o.animTime / o.animDuration;
        m = m * motionMatrix(o.animType, o.animAxis, o.animPivot, interactionValue(o, p));
    }

    return m;
}

// Lon el object delwa2ty (1,1,1 = el 3adi)
glm::vec3 getObjectTint(const SceneObject& o)
{
    if (!o.active)
        return glm::vec3(1.0f);

    float wave = sin(3.14159f * o.animTime / o.animDuration);
    return glm::mix(glm::vec3(1.0f), o.animTint, wave);
}

// Makan el camera bta3 el object: b3eed camDistance, men na7yet camAngle, w fo2 b camHeight
// el zawya ma7soobaa men wesh el object (0 = 2odamo bel zabt)
void getObjectCamera(const SceneObject& o, glm::vec3& eye, glm::vec3& target)
{
    float a = glm::radians(o.rotationY + o.camAngle);
    target = objectCenter(o);
    eye = target + glm::vec3(sin(a) * o.camDistance, o.camHeight, cos(a) * o.camDistance);
}

#endif
