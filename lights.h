#ifndef LIGHTS_H
#define LIGHTS_H

// ==========================================
// El nour (zay lab 5, chapter 6 - multiple lights)
//  - directional: el 2amar (etegah bas)
//  - point: el lambat (makan + attenuation)
//  - spot: el kashaf (makan + etegah + cutOff)
// kol frame neb3at kol el uniforms lel lighting shader
// ==========================================

#include "globals.h"
#include "scene.h"
#include "horror.h"
#include "interaction.h"

// ===== El kashaf (spotlight) - ma3 el player f kol el scenes =====
bool  g_flashlightOn = true;
const float FLASHLIGHT_CUTOFF = 12.5f;        // el nos el monawar 3al ta5
const float FLASHLIGHT_OUTER_CUTOFF = 17.5f;  // el 7erf el na3em (zay el lab)
const glm::vec3 FLASHLIGHT_COLOR = glm::vec3(1.0f, 0.95f, 0.85f);

// ===== El 2amar: M btenawar / tdalem (3 mostawayat) =====
const float MOON_LEVELS[3] = { 0.35f, 1.0f, 1.8f };
int g_moonLevel = 1;

// L: el lamba (point light 0) tefta7 / te2fel
void toggleLamp()
{
    currentScene().points[0].on = !currentScene().points[0].on;
}

void cycleMoon()
{
    g_moonLevel = (g_moonLevel + 1) % 3;
}

void toggleFlashlight()
{
    g_flashlightOn = !g_flashlightOn;
}

// El TV beyrfrf lewa7do (men 3'er ma nedoos 7aga)
float tvFlicker()
{
    return 0.55f + 0.3f * sin(g_time * 13.0f) * sin(g_time * 7.3f) + 0.15f * sin(g_time * 31.0f);
}

// El intensity el nehayeya bta3et point light (on/off + flicker + interaction + horror)
float pointIntensity(const PointLight& p, int index)
{
    float intensity = p.on ? p.intensity : 0.0f;

    if (p.flicker)
        intensity *= tvFlicker();

    intensity += g_lightBoost[index];

    // Fel horror: fawanees el 3arabeya tenawar w tetfy lewa7daha
    if (g_horror && p.blinkInHorror && sin(g_horrorTime * 7.0f) > 0.3f)
        intensity += 1.8f;

    intensity *= getHorrorFlicker();
    return intensity;
}

// El lamba el mit3alla2a: fel horror btetmargah zay el bandool (35 daraga) w el nour byet7arak ma3aha
// el zawya theta -> el makan = anchor + (sin(theta) * L, -cos(theta) * L, 0)
// masalan theta = 0 -> ta7t el anchor bel zabt, theta = 35 -> ma2looba le el yemeen
void updateLights()
{
    Scene& s = currentScene();

    for (int i = 0; i < NR_POINT_LIGHTS; i++)
    {
        PointLight& p = s.points[i];
        if (!p.swing)
            continue;

        float theta = g_horror ? glm::radians(35.0f * sin(g_horrorTime * 2.2f)) : 0.0f;
        p.position = p.anchor + glm::vec3(sin(theta) * p.swingLength, -cos(theta) * p.swingLength, 0.0f);
    }
}

// El kashaf: men el player (sader) w bayes zay el camera
void getFlashlight(glm::vec3& position, glm::vec3& direction)
{
    glm::vec2 wobble = getFlashlightWobble();
    float yawRad = glm::radians(g_yaw + wobble.x);
    float pitchRad = glm::radians(g_pitch + wobble.y);

    direction = glm::normalize(glm::vec3(cos(yawRad) * cos(pitchRad), sin(pitchRad), sin(yawRad) * cos(pitchRad)));
    position = g_playerPos + glm::vec3(0.0f, 1.45f, 0.0f) + playerFlatFront() * 0.25f;
}

// Neb3at kol el nour lel shader (zay el 28 setter line fel lab bas b loop)
void applyLights(Shader& shader)
{
    Scene& s = currentScene();
    float horror = getHorrorFlicker();

    // ===== Directional (el 2amar) =====
    float moon = s.moon.intensity * MOON_LEVELS[g_moonLevel] * (g_horror ? 0.5f : 1.0f);
    glm::vec3 moonColor = applyHorrorColor(s.moon.color) * moon;
    shader.setVec3("dirLight.direction", s.moon.direction);
    shader.setVec3("dirLight.ambient", moonColor * 0.3f);
    shader.setVec3("dirLight.diffuse", moonColor * 0.6f);
    shader.setVec3("dirLight.specular", moonColor * 0.3f);

    // ===== Point lights (Kc = 1, Kl = 0.22, Kq = 0.2 -> range ~20 metr men gadwal el lab) =====
    for (int i = 0; i < NR_POINT_LIGHTS; i++)
    {
        const PointLight& p = s.points[i];
        float intensity = pointIntensity(p, i);
        glm::vec3 color = applyHorrorColor(p.color * g_lightTint[i]) * intensity;

        std::string base = "pointLights[" + std::to_string(i) + "].";
        shader.setVec3(base + "position", p.position);
        shader.setFloat(base + "constant", 1.0f);
        shader.setFloat(base + "linear", 0.22f);
        shader.setFloat(base + "quadratic", 0.20f);
        shader.setVec3(base + "ambient", color * 0.05f);
        shader.setVec3(base + "diffuse", color);
        shader.setVec3(base + "specular", color * 0.5f);
    }

    // ===== Spot light (el kashaf) =====
    glm::vec3 position, direction;
    getFlashlight(position, direction);
    float flash = g_flashlightOn ? 1.3f * horror : 0.0f;
    glm::vec3 flashColor = applyHorrorColor(FLASHLIGHT_COLOR) * flash;

    shader.setVec3("spotLight.position", position);
    shader.setVec3("spotLight.direction", direction);
    shader.setFloat("spotLight.cutOff", glm::cos(glm::radians(FLASHLIGHT_CUTOFF)));
    shader.setFloat("spotLight.outerCutOff", glm::cos(glm::radians(FLASHLIGHT_OUTER_CUTOFF)));
    shader.setFloat("spotLight.constant", 1.0f);
    shader.setFloat("spotLight.linear", 0.09f);
    shader.setFloat("spotLight.quadratic", 0.032f);
    shader.setVec3("spotLight.ambient", glm::vec3(0.0f));
    shader.setVec3("spotLight.diffuse", flashColor);
    shader.setVec3("spotLight.specular", flashColor);
}

#endif
