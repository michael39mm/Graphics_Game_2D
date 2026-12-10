#ifndef HUD_H
#define HUD_H

// ==========================================
// El HUD (2D fo2 el 3D): el 4 buttons + el kalam
// nafs fekret el 2D project: morab3 wa7ed (0..1) fel VBO, w el u_Transform bey7arako w yekabaro
// w el kalam pixel font (kol 7arf 5 x 7 morab3at soghayara)
// ==========================================

#include "globals.h"
#include "scene.h"
#include "interaction.h"
#include "lights.h"

#include <cstring>

GLuint g_hudVAO = 0;
GLuint g_hudVBO = 0;
Shader* g_hudShader = nullptr;

// 3ashan nersem nafs el morab3at w el kalam 3ala 7aga fel 3D (shashet el TV):
// g_hudBase = matrix bta3 el makan (projection * view * model) w g_hudAspect = nesbet el ertefa3 lel 3ard
// fel HUD el 3adi: g_hudBase = identity w g_hudAspect = 0 (yesta3mel nesbet el shasha)
glm::mat4 g_hudBase = glm::mat4(1.0f);
float g_hudAspect = 0.0f;

// Morab3 men (0,0) le (1,1): 2 triangles
const float HUD_QUAD[] = {
    0.0f, 0.0f,
    1.0f, 0.0f,
    1.0f, 1.0f,
    1.0f, 1.0f,
    0.0f, 1.0f,
    0.0f, 0.0f,
};

// ===== El 4 buttons (fo2 3al yemeen) =====
struct Button
{
    float x, y, w, h;       // bel NDC (-1 le 1): x, y = el rokn el shmal el ta7tany
    const char* label;
    int view;               // VIEW_TOP / FRONT / SIDE, aw -1 = el perspective toggle
};

const int BUTTON_COUNT = 4;
Button g_buttons[BUTTON_COUNT] = {
    { 0.26f, 0.86f, 0.17f, 0.09f, "1 TOP",   VIEW_TOP },
    { 0.44f, 0.86f, 0.17f, 0.09f, "2 FRONT", VIEW_FRONT },
    { 0.62f, 0.86f, 0.17f, 0.09f, "3 SIDE",  VIEW_SIDE },
    { 0.80f, 0.86f, 0.17f, 0.09f, "4 PERSP", -1 },
};

void initHud()
{
    g_hudShader = new Shader("shaders/hud.vs", "shaders/hud.fs");

    glGenVertexArrays(1, &g_hudVAO);
    glGenBuffers(1, &g_hudVBO);
    glBindVertexArray(g_hudVAO);
    glBindBuffer(GL_ARRAY_BUFFER, g_hudVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(HUD_QUAD), HUD_QUAD, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
}

// Morab3 b lon (x, y = el rokn el shmal el ta7tany bel NDC)
void drawRect(float x, float y, float w, float h, glm::vec4 color)
{
    glm::mat4 transform = glm::translate(glm::mat4(1.0f), glm::vec3(x, y, 0.0f));
    transform = glm::scale(transform, glm::vec3(w, h, 1.0f));

    g_hudShader->setMat4("u_Transform", g_hudBase * transform);
    g_hudShader->setVec4("u_Color", color);
    glBindVertexArray(g_hudVAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

// ===== El pixel font: kol 7arf 7 sotoor x 5 (# = pixel menawar) =====
const char* getGlyph(char c)
{
    switch (c)
    {
    case 'A': return ".###.#...##...#######...##...##...#";
    case 'B': return "####.#...##...#####.#...##...#####.";
    case 'C': return ".###.#...##....#....#....#...#.###.";
    case 'D': return "####.#...##...##...##...##...#####.";
    case 'E': return "######....#....####.#....#....#####";
    case 'F': return "######....#....####.#....#....#....";
    case 'G': return ".###.#...##....#.####...##...#.####";
    case 'H': return "#...##...##...#######...##...##...#";
    case 'I': return ".###...#....#....#....#....#...###.";
    case 'J': return "..###...#....#....#....#.#..#..##..";
    case 'K': return "#...##..#.#.#..##...#.#..#..#.#...#";
    case 'L': return "#....#....#....#....#....#....#####";
    case 'M': return "#...###.###.#.##.#.##...##...##...#";
    case 'N': return "#...##...###..##.#.##..###...##...#";
    case 'O': return ".###.#...##...##...##...##...#.###.";
    case 'P': return "####.#...##...#####.#....#....#....";
    case 'Q': return ".###.#...##...##...##.#.##..#..##.#";
    case 'R': return "####.#...##...#####.#.#..#..#.#...#";
    case 'S': return ".#####....#.....###.....#....#####.";
    case 'T': return "#####..#....#....#....#....#....#..";
    case 'U': return "#...##...##...##...##...##...#.###.";
    case 'V': return "#...##...##...##...##...#.#.#...#..";
    case 'W': return "#...##...##...##.#.##.#.##.#.#.#.#.";
    case 'X': return "#...##...#.#.#...#...#.#.#...##...#";
    case 'Y': return "#...##...#.#.#...#....#....#....#..";
    case 'Z': return "#####....#...#...#...#...#....#####";
    case '0': return ".###.#...##..###.#.###..##...#.###.";
    case '1': return "..#...##....#....#....#....#...###.";
    case '2': return ".###.#...#....#...#...#...#...#####";
    case '3': return "####.....#....#.###.....#....#####.";
    case '4': return "...#...##..#.#.#..#.#####...#....#.";
    case '5': return "######....####.....#....##...#.###.";
    case '6': return ".###.#....#....####.#...##...#.###.";
    case '7': return "#####....#...#...#...#....#....#...";
    case '8': return ".###.#...##...#.###.#...##...#.###.";
    case '9': return ".###.#...##...#.####....#....#.###.";
    case ':': return ".......#....#.........#....#.......";
    case '-': return "...............#####...............";
    case '.': return "...........................#....#..";
    case '/': return "....#....#...#...#...#...#....#....";
    case '!': return "..#....#....#....#....#.........#..";
    case '(': return "...#...#...#....#....#.....#.....#.";
    case ')': return ".#.....#.....#....#....#...#...#...";
    case '+': return ".......#....#..#####..#....#.......";
    default:  return "";
    }
}

// Ketaba b el pixel font. size = 7agm el pixel el wa7ed (ertefa3) bel NDC
// centered: x howa nos el kalam (law false: x howa awel el kalam)
// masalan drawText("TOP", 0.5, 0.9, 0.006, ...) -> 7oroof ertefa3ha 7 * 0.006 = 0.042
void drawText(const std::string& text, float x, float y, float size, glm::vec4 color, bool centered)
{
    float aspect = (g_hudAspect > 0.0f) ? g_hudAspect : (float)g_screenHeight / (float)g_screenWidth;
    float pxW = size * aspect;   // 3ashan el pixel yeb2a morab3 mesh mestateel
    float pxH = size;
    float charW = 6.0f * pxW;    // 5 pixels + 1 masafa

    float startX = centered ? x - text.size() * charW * 0.5f : x;

    for (int i = 0; i < (int)text.size(); i++)
    {
        const char* glyph = getGlyph(text[i]);
        if (glyph[0] == '\0')
            continue;   // space aw 7arf mesh 3andena

        int len = (int)strlen(glyph);
        for (int p = 0; p < 35 && p < len; p++)
        {
            if (glyph[p] != '#')
                continue;

            int col = p % 5;
            int row = p / 5;
            float px = startX + i * charW + col * pxW;
            float py = y + (6 - row) * pxH;
            drawRect(px, py, pxW, pxH, color);
        }
    }
}

// Kalam b dell eswed wara (3ashan yeb2a wade7 fo2 ay 7aga)
void drawTextShadow(const std::string& text, float x, float y, float size, glm::vec4 color, bool centered)
{
    float aspect = (g_hudAspect > 0.0f) ? g_hudAspect : (float)g_screenHeight / (float)g_screenWidth;
    drawText(text, x + size * aspect * 0.6f, y - size * 0.6f, size, glm::vec4(0.0f, 0.0f, 0.0f, 0.8f), centered);
    drawText(text, x, y, size, color, centered);
}

// Anhy button ta7t el mouse (-1 law mafeesh) - x, y bel NDC
int buttonAt(float x, float y)
{
    for (int i = 0; i < BUTTON_COUNT; i++)
    {
        Button& b = g_buttons[i];
        if (x >= b.x && x <= b.x + b.w && y >= b.y && y <= b.y + b.h)
            return i;
    }
    return -1;
}

bool isButtonActive(int i)
{
    if (g_buttons[i].view == -1)
        return g_viewMode == VIEW_PLAYER;
    return g_viewMode == g_buttons[i].view;
}

const char* viewName()
{
    if (g_interactState != INTERACT_NONE)
        return "INTERACTION CAMERA";
    if (g_viewMode == VIEW_TOP)
        return "TOP VIEW";
    if (g_viewMode == VIEW_FRONT)
        return "FRONT VIEW";
    if (g_viewMode == VIEW_SIDE)
        return "SIDE VIEW";
    return g_thirdPerson ? "3RD PERSON" : "1ST PERSON";
}

void drawHud()
{
    glDisable(GL_DEPTH_TEST);
    g_hudShader->use();

    // ===== El buttons =====
    for (int i = 0; i < BUTTON_COUNT; i++)
    {
        Button& b = g_buttons[i];
        bool active = isButtonActive(i);
        glm::vec4 border = active ? glm::vec4(0.85f, 0.1f, 0.1f, 1.0f) : glm::vec4(0.5f, 0.5f, 0.5f, 0.9f);
        glm::vec4 fill = active ? glm::vec4(0.35f, 0.02f, 0.02f, 0.85f) : glm::vec4(0.05f, 0.05f, 0.07f, 0.8f);

        drawRect(b.x, b.y, b.w, b.h, border);
        drawRect(b.x + 0.004f, b.y + 0.007f, b.w - 0.008f, b.h - 0.014f, fill);
        drawText(b.label, b.x + b.w * 0.5f, b.y + b.h * 0.5f - 0.0175f, 0.005f, glm::vec4(1.0f), true);
    }

    // ===== Esm el scene w el camera =====
    Scene& s = currentScene();
    drawTextShadow(s.name, -0.97f, 0.9f, 0.006f, glm::vec4(0.95f, 0.9f, 0.85f, 1.0f), false);
    drawTextShadow(viewName(), -0.97f, 0.83f, 0.0045f, glm::vec4(0.7f, 0.7f, 0.75f, 1.0f), false);

    // ===== Horror =====
    if (g_horror && sin(g_time * 6.0f) > -0.3f)
        drawTextShadow("HORROR MODE", -0.97f, 0.76f, 0.006f, glm::vec4(0.9f, 0.05f, 0.05f, 1.0f), false);

    // ===== El interaction prompt (ta7t fel nos) =====
    if (g_interactState == INTERACT_NONE)
    {
        int ready = findInteractable();
        int nearby = findNearbyObject();

        if (ready != -1)
            drawTextShadow("PRESS E: " + s.objects[ready].name, 0.0f, -0.72f, 0.007f,
                           glm::vec4(1.0f, 0.85f, 0.3f, 1.0f), true);
        else if (nearby != -1)
            drawTextShadow("FACE THE " + s.objects[nearby].name, 0.0f, -0.72f, 0.006f,
                           glm::vec4(0.7f, 0.7f, 0.7f, 1.0f), true);
    }

    // ===== El keys =====
    drawText("WASD MOVE  ARROWS LOOK  E USE  P CAMERA  5/6 SCENE  H HORROR  L LAMP  M MOON  K TORCH",
             0.0f, -0.96f, 0.0035f, glm::vec4(0.75f, 0.75f, 0.78f, 0.9f), true);

    glEnable(GL_DEPTH_TEST);
}

#endif
