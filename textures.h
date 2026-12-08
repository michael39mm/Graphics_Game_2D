#ifndef TEXTURES_H
#define TEXTURES_H

// ==========================================
// El textures bta3et el ard w el 7itan
// law fe sora fel assets/textures (masalan wood_floor.jpg) nesta3melha
// law mafeesh: ne3mel sora bel code (5ashab, wallpaper, concrete, tob, zar3)
// 3ashan kol 7aga tkoon textured 7atta 2abl ma nenazel el sowar
// ==========================================

#include "globals.h"

const int TEX_WOOD      = 0;   // ard el beit
const int TEX_WALLPAPER = 1;   // 7itan el beit
const int TEX_CONCRETE  = 2;   // ard el garage
const int TEX_BRICK     = 3;   // 7itan el garage
const int TEX_GRASS     = 4;   // barra
const int TEX_ASPHALT   = 5;   // el share3 bara el garage
const int TEX_CHECKER   = 6;   // el placeholder (law el model lessa mash mawgood)
const int TEX_COUNT     = 7;

const char* TEXTURE_FILES[TEX_COUNT] = {
    "wood_floor", "wallpaper", "concrete", "brick", "grass", "asphalt", "checker"
};

GLuint g_textures[TEX_COUNT];

// Rakam "3ashwa2y" sabet men (x, y) - nafs el input = nafs el output
// 3ashan el sora tetla3 nafs el shakl kol marra
float hashNoise(int x, int y)
{
    unsigned int n = (unsigned int)(x * 374761393 + y * 668265263);
    n = (n ^ (n >> 13)) * 1274126177u;
    n = n ^ (n >> 16);
    return (float)(n & 0xFFFF) / 65535.0f;
}

// Ne3mel el sora pixel pixel (256 x 256, RGB)
GLuint makeProceduralTexture(int type)
{
    const int SIZE = 256;
    std::vector<unsigned char> data(SIZE * SIZE * 3);

    for (int y = 0; y < SIZE; y++)
    {
        for (int x = 0; x < SIZE; x++)
        {
            float n = hashNoise(x, y);
            glm::vec3 c(0.5f);

            if (type == TEX_WOOD)
            {
                // Alwa7 5ashab: kol lo7 32 pixel, kol lo7 lono mo5talef shwaya, w 5otoot el 5ashab b sin
                int plank = y / 32;
                float plankShade = 0.8f + 0.25f * hashNoise(plank, 7);
                float grain = 0.5f + 0.5f * sin((x + plank * 37) * 0.15f + sin(y * 0.3f) * 2.0f);
                c = glm::vec3(0.45f, 0.28f, 0.15f) * plankShade * (0.85f + 0.15f * grain) * (0.92f + 0.08f * n);
                if (y % 32 == 0)
                    c *= 0.4f;   // el fasl ben el alwa7
            }
            else if (type == TEX_WALLPAPER)
            {
                // 5otoot towal (2 alwan) + no2at soghayara
                bool stripe = (x / 16) % 2 == 0;
                c = stripe ? glm::vec3(0.55f, 0.50f, 0.42f) : glm::vec3(0.47f, 0.43f, 0.36f);
                if ((x % 16 == 8) && (y % 24 == 12))
                    c = glm::vec3(0.35f, 0.18f, 0.16f);
                c *= 0.93f + 0.07f * n;
            }
            else if (type == TEX_CONCRETE)
            {
                float big = hashNoise(x / 8, y / 8);
                c = glm::vec3(0.45f) * (0.8f + 0.12f * big + 0.08f * n);
                if (x % 128 == 0 || y % 128 == 0)
                    c *= 0.6f;   // fawasel el ard
            }
            else if (type == TEX_BRICK)
            {
                // Tob: kol saf 32 pixel, w kol saf ma2zoo7 nos toba
                int row = y / 32;
                int shift = (row % 2) * 32;
                bool mortar = (y % 32 < 3) || ((x + shift) % 64 < 3);
                float brickShade = 0.8f + 0.25f * hashNoise((x + shift) / 64, row);
                c = mortar ? glm::vec3(0.6f, 0.58f, 0.55f) : glm::vec3(0.5f, 0.22f, 0.16f) * brickShade;
                c *= 0.9f + 0.1f * n;
            }
            else if (type == TEX_GRASS)
            {
                float big = hashNoise(x / 6, y / 6);
                c = glm::vec3(0.15f, 0.32f, 0.12f) * (0.6f + 0.25f * big + 0.3f * n);
            }
            else if (type == TEX_ASPHALT)
            {
                c = glm::vec3(0.18f) * (0.7f + 0.5f * n);
                if (x > 122 && x < 134 && (y / 32) % 2 == 0)
                    c = glm::vec3(0.8f, 0.7f, 0.2f);   // 5at asfar fel nos
            }
            else
            {
                // Checker: morab3at abyad w ramady (zay el placeholders fel bramej)
                bool on = ((x / 32) + (y / 32)) % 2 == 0;
                c = on ? glm::vec3(0.9f) : glm::vec3(0.55f);
            }

            int i = (y * SIZE + x) * 3;
            data[i + 0] = (unsigned char)(glm::clamp(c.r, 0.0f, 1.0f) * 255.0f);
            data[i + 1] = (unsigned char)(glm::clamp(c.g, 0.0f, 1.0f) * 255.0f);
            data[i + 2] = (unsigned char)(glm::clamp(c.b, 0.0f, 1.0f) * 255.0f);
        }
    }

    return textureFromData(data.data(), SIZE, SIZE, 3);
}

// Law fe sora 7a2e2eya fel assets/textures nesta3melha, law la2 el procedural
void loadSceneTextures()
{
    const char* extensions[] = { ".jpg", ".png", ".jpeg" };

    for (int i = 0; i < TEX_COUNT; i++)
    {
        g_textures[i] = 0;

        for (int e = 0; e < 3 && g_textures[i] == 0; e++)
        {
            std::string path = findFile(std::string("assets/textures/") + TEXTURE_FILES[i] + extensions[e]);
            g_textures[i] = textureFromFile(path);
        }

        if (g_textures[i] == 0)
            g_textures[i] = makeProceduralTexture(i);
    }
}

#endif
