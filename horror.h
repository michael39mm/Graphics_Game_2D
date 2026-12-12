#ifndef HORROR_H
#define HORROR_H

// ==========================================
// El horror mode (H): lazem el 3 7agat ma3 ba3d
//  1) el camera btetrese3 (shake)
//  2) el nour beyrfrf w ye2a7mar w el kashaf beyetmargah
//  3) el objects bet-t7arak lewa7daha (el bab, el korsy, el badla, Ghostface ...)
// ==========================================

#include "globals.h"
#include "sound.h"

float g_horrorTime = 0.0f;   // ba2alo shaghal 2ad eh (3ashan el 7arakat tebda2 men el awel)
float g_scareShake = 0.0f;   // ra3sha fag2a men jump scare (el TV, el haykal) - men 0 le 1

void toggleHorror()
{
    g_horror = !g_horror;
    g_horrorTime = 0.0f;

    // Awel ma el horror yebda2: sot mor3 eb (w do2at el 2alb btebda2 fel updateSound)
    // law 7atena horror_start.mp3 fel assets/sounds nesta3melo, w law la2 7ad bey5abat 3al bab
    if (g_horror)
    {
        if (soundExists("horror_start.mp3"))
            playSound("horror_start.mp3");
        else
            playSound("door_knock.wav");
    }
}

void updateHorror()
{
    if (g_horror)
        g_horrorTime += g_deltaTime;
}

// 1) Ra3sha lel camera: 3 sin b sor3at mo5talefa (3ashan matb2ash mntazma)
// masalan fel wa2t 1.0: (0.03 * sin(37), ...) = ezaa7a soghayara 3ashwa2eya
glm::vec3 getCameraShake()
{
    // Jump scare: ra3sha 2aweya shwaya (7atta men 3'er horror)
    if (g_scareShake > 0.0f)
    {
        float s = 0.06f * g_scareShake;
        return glm::vec3(sin(g_time * 61.0f) * s, sin(g_time * 47.0f) * s, sin(g_time * 53.0f) * s);
    }

    if (!g_horror)
        return glm::vec3(0.0f);

    float t = g_horrorTime;
    float strength = 0.025f + 0.02f * (0.5f + 0.5f * sin(t * 0.9f));   // marra a2wa w marra a5af

    return glm::vec3(sin(t * 37.0f) * strength,
                     sin(t * 53.0f) * strength,
                     sin(t * 41.0f) * strength);
}

// 2) El nour: rakam men 0 le 1 beyedrab fel intensity
// beyrfrf b sor3a, w kol shwaya yetfy 5ales (blackout soghayar)
float getHorrorFlicker()
{
    if (!g_horror)
        return 1.0f;

    float t = g_horrorTime;
    float f = 0.6f + 0.4f * sin(t * 17.0f) * sin(t * 5.1f);

    if (sin(t * 1.3f) > 0.92f)
        f *= 0.1f;

    return f;
}

// El nour bey2a7mar: 0 = el lon el 3adi, 0.6 = a2rab lel a7mar
glm::vec3 applyHorrorColor(glm::vec3 color)
{
    if (!g_horror)
        return color;

    glm::vec3 red(1.0f, 0.12f, 0.08f);
    float brightness = (color.r + color.g + color.b) / 3.0f;
    return glm::mix(color, red * brightness * 1.5f, 0.6f);
}

// El kashaf beyetmargah lewa7do (zawya soghayara yemeen w shmal / fo2 w ta7t)
glm::vec2 getFlashlightWobble()
{
    if (!g_horror)
        return glm::vec2(0.0f);

    float t = g_horrorTime;
    return glm::vec2(sin(t * 2.1f) * 6.0f, sin(t * 1.7f) * 4.0f);   // (yaw, pitch) bel daraga
}

#endif
