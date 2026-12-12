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
#include "sound.h"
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
glm::vec3 g_lightTint[NR_POINT_LIGHTS];                             // lon el nour byet3'ayar (el TV jump scare)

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

// El objects elly fel group (masalan el maktaba -> kol el kotob) yeb2o shaghaleen ma3ah
// active = shaghal wala la2, time = ba2alo 2ad eh
// lama el interaction ye5las el kotob btrga3 makanha 3ala tool (el object lazem yerga3 zay ma kan)
void setGroupActive(int group, bool active, float time)
{
    if (group == 0)
        return;

    Scene& s = currentScene();
    for (int i = 0; i < (int)s.objects.size(); i++)
    {
        if (s.objects[i].group == group)
        {
            s.objects[i].fallen = false;
            s.objects[i].horrorFall = -1.0f;
            s.objects[i].active = active;
            s.objects[i].animTime = active ? time : 0.0f;
        }
    }
}

// Kol frame: el timer + el anta2olat (GOING -> PLAYING -> RETURNING -> NONE)
void updateInteraction()
{
    for (int i = 0; i < NR_POINT_LIGHTS; i++)
    {
        g_lightBoost[i] = 0.0f;
        g_lightTint[i] = glm::vec3(1.0f);
    }
    g_scareShake = 0.0f;

    if (g_interactState == INTERACT_NONE)
        return;

    SceneObject& o = currentScene().objects[g_interactObject];
    g_interactTimer += g_deltaTime;

    if (g_interactState == INTERACT_GOING && g_interactTimer >= CAMERA_MOVE_TIME)
    {
        g_interactState = INTERACT_PLAYING;
        g_interactTimer = 0.0f;
        o.active = true;

        // El sot ma3 awel el 7araka (mesh ma3 E): el camera bta5od sanya l7ad ma tewsal
        // w kol sot ma3mool 3ala 2ad el animation bta3to (masalan el korsy 3 sawany, 4 hazzat)
        playSound(o.sound);
        setGroupActive(o.triggerGroup, true, 0.0f);
    }
    else if (g_interactState == INTERACT_PLAYING)
    {
        o.animTime = g_interactTimer;
        setGroupActive(o.triggerGroup, true, g_interactTimer);

        float p = g_interactTimer / o.animDuration;
        float wave = sin(3.14159f * p);   // 0 -> 1 -> 0

        // El nour elly ma3ah: byenawar w yerga3, aw beyrmesh (yenawar w yetfy)
        if (o.lightIndex != -1)
        {
            if (o.blinkLight)
                g_lightBoost[o.lightIndex] = (sin(p * 3.14159f * 8.0f) > 0.0f) ? 2.0f : 0.0f;
            else
                g_lightBoost[o.lightIndex] = 1.5f * wave;
        }


        // El haykal byenot: el camera btetrese3 fel awel
        if (o.animType == ANIM_LUNGE && p < 0.4f)
            g_scareShake = 1.0f - p / 0.4f;

        if (g_interactTimer >= o.animDuration)
        {
            // Nraga3 el object zay ma kan
            o.active = false;
            o.animTime = 0.0f;
            setGroupActive(o.triggerGroup, false, 0.0f);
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
        setGroupActive(o.triggerGroup, false, 0.0f);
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
    else if (type == ANIM_TRANSLATE || type == ANIM_SHAKE || type == ANIM_BOUNCE ||
             type == ANIM_SLAM || type == ANIM_LUNGE)
    {
        m = glm::translate(m, axis * value);
    }
    else if (type == ANIM_SCALE)
    {
        m = glm::scale(m, glm::vec3(1.0f + value));
    }

    return m;
}

// El ketab bey2a3: f men 0 (fel maktaba) le 1 (3al ard)
// byetla3 le 2odam (forward), yenzel le el ard (drop = ertefa3o), w ye2leb nos laffa (180) fel hawa
glm::mat4 fallMatrix(const SceneObject& o, float f, float forward)
{
    glm::vec3 center(0.0f, o.size.y * 0.5f, 0.0f);

    glm::mat4 m = glm::mat4(1.0f);
    m = glm::translate(m, glm::vec3(0.0f, -o.position.y * f, forward * f));
    m = glm::translate(m, center);
    m = glm::rotate(m, glm::radians(180.0f * f), glm::vec3(1.0f, 0.0f, 0.0f));
    m = glm::translate(m, -center);
    return m;
}

// El so2oot: p men 0 le 1, delay = yestana 2ad eh
// awel 30% ba3d el delay: bey2a3 (asra3 fel a5er zay el gravity: f = q * q) w ba3d keda yefdal 3al ard
float fallProgress(float p, float delay)
{
    float q = glm::clamp((p - delay) / 0.3f, 0.0f, 1.0f);
    return q * q;
}

// Fel horror: lama el player ybos 3al maktaba el kotob bto2a3 lewa7daha (wa7ed wara el tany) w tefdal 3al ard
// w btrga3 makanha lama ybos b3eed 3an el maktaba (aktar men 110 daraga)
void updateBooks()
{
    Scene& s = currentScene();

    for (int i = 0; i < (int)s.objects.size(); i++)
    {
        SceneObject& shelf = s.objects[i];
        if (shelf.triggerGroup == 0 || shelf.active)
            continue;

        float angle = angleToObject(shelf);

        for (int j = 0; j < (int)s.objects.size(); j++)
        {
            SceneObject& book = s.objects[j];
            if (book.group != shelf.triggerGroup || book.active)
                continue;

            // Basset b3eed -> el kotob terga3 el maktaba (mesh shayfha w heya btrga3)
            if (angle > 110.0f)
            {
                book.fallen = false;
                book.horrorFall = -1.0f;
                continue;
            }

            // Fel horror w enta bases 3al maktaba: bey2a3 lewa7do
            if (g_horror && !book.fallen && angle < 45.0f && book.horrorFall < 0.0f)
                book.horrorFall = 0.0f;

            if (book.horrorFall >= 0.0f)
            {
                book.horrorFall += g_deltaTime;
                if (book.horrorFall >= 1.5f)
                {
                    book.fallen = true;
                    book.horrorFall = -1.0f;
                }
            }
        }
    }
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
    if (o.animType == ANIM_LUNGE)
    {
        // Byenot b sor3a (awel 15%), yo2af shwaya, w yerga3 bboto2
        if (p < 0.15f)
            return o.animAmount * smoothStep(p / 0.15f);
        if (p < 0.5f)
            return o.animAmount;
        return o.animAmount * (1.0f - smoothStep((p - 0.5f) / 0.5f));
    }

    return 0.0f;
}

// El 2eema fel horror: mestamera tool ma el horror shaghal
float horrorValue(const SceneObject& o, float t)
{
    if (o.horrorType == ANIM_ROTATE)
        return o.horrorAmount * (0.5f + 0.5f * sin(t * 0.8f));          // el bab beyetfete7 w ye2fel bboto2
    if (o.horrorType == ANIM_TRANSLATE)
        return o.horrorAmount * sin(t * 0.35f);
    if (o.horrorType == ANIM_SCALE)
        return o.horrorAmount * (0.5f + 0.5f * sin(t * 2.0f));
    if (o.horrorType == ANIM_SPIN)
        return t * o.horrorAmount * 360.0f;                             // amount laffa fel sanya
    if (o.horrorType == ANIM_SHAKE)
        return o.horrorAmount * sin(t * 60.0f) * (sin(t * 1.7f) > 0.2f ? 1.0f : 0.0f);
    if (o.horrorType == ANIM_SWING)
        return o.horrorAmount * sin(t * 2.0f);
    if (o.horrorType == ANIM_BOUNCE)
    {
        // Byenot fo2 w ta7t (zay 7ad gowa), kol shwaya yehda
        float burst = (sin(t * 0.9f) > -0.2f) ? 1.0f : 0.0f;
        return o.horrorAmount * fabs(sin(t * 9.0f)) * burst;
    }
    if (o.horrorType == ANIM_SLAM)
    {
        // Kol 5 sawany: yetla3 bboto2 (4.6 sanya) w yenzel fag2a (0.4 sanya)
        float c = fmod(t, 5.0f);
        if (c < 4.6f)
            return o.horrorAmount * (c / 4.6f);
        return o.horrorAmount * (1.0f - (c - 4.6f) / 0.4f);
    }

    return 0.0f;
}

// El 7araka el kamla bta3et el object delwa2ty (horror + interaction)
glm::mat4 getObjectAnimMatrix(const SceneObject& o)
{
    glm::mat4 m = glm::mat4(1.0f);

    if (o.fallen && !o.active)
    {
        // We2e3 w fadel 3al ard
        m = m * fallMatrix(o, 1.0f, o.animAmount);
    }
    else if (o.horrorFall >= 0.0f && !o.active)
    {
        // Fel horror bey2a3 lewa7do (nafs so2oot el interaction bas fe 1.5 sanya)
        m = m * fallMatrix(o, fallProgress(o.horrorFall / 1.5f, o.animDelay), o.horrorAmount);
    }
    else if (g_horror && o.horrorType != ANIM_NONE && o.horrorType != ANIM_FALL)
    {
        m = m * motionMatrix(o.horrorType, o.horrorAxis, o.horrorPivot, horrorValue(o, g_horrorTime));
    }

    if (o.active)
    {
        float p = o.animTime / o.animDuration;

        if (o.animType == ANIM_FALL)
        {
            m = m * fallMatrix(o, fallProgress(p, o.animDelay), o.animAmount);
        }
        else if (o.animType == ANIM_LIFT)
        {
            // El sekeena: tetla3 (amount) w telef nos laffa 7awalen nafsaha w terga3
            float wave = sin(3.14159f * p);
            m = glm::translate(m, glm::vec3(0.0f, o.animAmount * wave, 0.0f));
            m = glm::rotate(m, glm::radians(180.0f * smoothStep(p * 2.0f) - 180.0f * smoothStep(p * 2.0f - 1.0f)),
                            glm::vec3(0.0f, 1.0f, 0.0f));
        }
        else
        {
            m = m * motionMatrix(o.animType, o.animAxis, o.animPivot, interactionValue(o, p));
        }
    }

    return m;
}

// Lon el object delwa2ty (1,1,1 = el 3adi)
glm::vec3 getObjectTint(const SceneObject& o)
{
    glm::vec3 tint(1.0f);

    // Fel horror: lono beynabad (masalan el 3arabeya te2a7mar w terga3)
    if (g_horror && o.horrorTint != glm::vec3(1.0f))
        tint = glm::mix(tint, o.horrorTint, 0.5f + 0.5f * sin(g_horrorTime * 5.0f));

    if (!o.active)
        return tint;

    float p = o.animTime / o.animDuration;
    float wave = sin(3.14159f * p);


    return glm::mix(tint, o.animTint, wave);
}

// El objects elly bybosso 3aleek (el mask, el haykal): kol frame yelefo shwaya na7yetak
// el zawya elly 3ayzinha = atan2(dx, dz) 3ashan el model bayes na7yet +z
// bboto2 fel 3adi (40 daraga fel sanya) w asra3 fel horror (200)
void updateWatchers()
{
    Scene& s = currentScene();

    for (int i = 0; i < (int)s.objects.size(); i++)
    {
        SceneObject& o = s.objects[i];
        if (o.watchPlayer == 0)
            continue;

        float target = o.rotationY;   // law mesh bybos: yerga3 makano
        if (o.watchPlayer == 1 || g_horror)
            target = glm::degrees(atan2(g_playerPos.x - o.position.x, g_playerPos.z - o.position.z));

        // El far2 ben -180 w 180 (3ashan yelef mel na7ya el 2orayeba)
        float diff = fmod(target - o.watchAngle + 540.0f, 360.0f) - 180.0f;
        float speed = (g_horror ? 200.0f : 40.0f) * g_deltaTime;
        o.watchAngle += glm::clamp(diff, -speed, speed);
    }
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
