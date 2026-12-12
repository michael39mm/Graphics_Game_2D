// ===== sound.h: el aswat (miniaudio, header wa7ed zay stb_image) =====
// El fekra:
//  - engine wa7ed beyshaghal kol el aswat
//  - playSound("phone.wav") -> sot yeshtaghal marra wa7da w ye5las lewa7do
//  - 2 aswat bey-loop (yetkarar): el 5alfeya (barra el horror) w sot el horror (fel horror bas, badal el 5alfeya)
// Law mafeesh speakers (aw el engine fesheel) el le3ba btshtaghal 3ady men 3'er sot
#ifndef SOUND_H
#define SOUND_H

#include "globals.h"
#include "miniaudio.h"
#include <fstream>

ma_engine g_audio;
bool g_audioOk = false;

ma_sound g_ambientSound;     // el 5alfeya (re7 w sot ta2eel)
ma_sound g_heartSound;       // sot el horror (horror_start.mp3, w law mesh mawgood do2at el 2alb)
bool g_ambientOk = false;
bool g_heartOk = false;

// Sot bey-loop: nload el file w ne5aleeh yetkarar
// masalan "ambient.wav" b volume 0.35 = wate shwaya 3ashan mayeghatteesh 3al ba2y
bool loadLoop(ma_sound& sound, const std::string& name, float volume)
{
    std::string path = findFile("assets/sounds/" + name);
    if (ma_sound_init_from_file(&g_audio, path.c_str(), 0, NULL, NULL, &sound) != MA_SUCCESS)
    {
        std::cout << "Could not load sound " << name << std::endl;
        return false;
    }
    ma_sound_set_looping(&sound, MA_TRUE);
    ma_sound_set_volume(&sound, volume);
    return true;
}

// El file mawgood fel assets/sounds wala la2? (masalan law lessa ma7atenash horror_start.mp3)
bool soundExists(const std::string& name)
{
    std::ifstream f(findFile("assets/sounds/" + name));
    return f.good();
}

// Marra wa7da fel awel (ba3d el window)
void initSound()
{
    if (ma_engine_init(NULL, &g_audio) != MA_SUCCESS)
    {
        std::cout << "No audio device (the game runs without sound)" << std::endl;
        return;
    }
    g_audioOk = true;

    g_ambientOk = loadLoop(g_ambientSound, "ambient.wav", 0.35f);
    // Sot el horror: law 7atena horror_start.mp3 nesta3melo, w law la2 do2at el 2alb
    if (soundExists("horror_start.mp3"))
        g_heartOk = loadLoop(g_heartSound, "horror_start.mp3", 0.9f);
    else
        g_heartOk = loadLoop(g_heartSound, "heartbeat.wav", 0.9f);

    if (g_ambientOk)
        ma_sound_start(&g_ambientSound);
}

// Sot marra wa7da (el phone, el korsy, el sekeena ...)
// masalan playSound("knife.wav") -> beyshtaghal w ye5las lewa7do
void playSound(const std::string& name)
{
    if (!g_audioOk || name == "")
        return;

    std::string path = findFile("assets/sounds/" + name);
    ma_engine_play_sound(&g_audio, path.c_str(), NULL);
}

// Kol frame: fel horror sot el horror bas (bey-loop), w barra el horror el 5alfeya el 3adeya
// masalan dost H -> el 5alfeya tos2ot w sot el horror yeshtaghal, dost H tany -> el 3aks
void updateSound()
{
    if (g_heartOk)
    {
        bool playing = ma_sound_is_playing(&g_heartSound);
        if (g_horror && !playing)
            ma_sound_start(&g_heartSound);
        if (!g_horror && playing)
            ma_sound_stop(&g_heartSound);
    }

    if (g_ambientOk)
    {
        bool playing = ma_sound_is_playing(&g_ambientSound);
        if (!g_horror && !playing)
            ma_sound_start(&g_ambientSound);
        if (g_horror && playing)
            ma_sound_stop(&g_ambientSound);
    }
}

// Fel a5er (2abl glfwTerminate)
void cleanupSound()
{
    if (!g_audioOk)
        return;

    if (g_ambientOk)
        ma_sound_uninit(&g_ambientSound);
    if (g_heartOk)
        ma_sound_uninit(&g_heartSound);
    ma_engine_uninit(&g_audio);
}

#endif
