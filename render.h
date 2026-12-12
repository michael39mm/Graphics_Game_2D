#ifndef RENDER_H
#define RENDER_H

// ==========================================
// El rasm: el ard, el 7itan, el objects, el player, w el lambat el soghayara
// kol object leh model matrix bta3o: translate * rotate * (el 7araka) * scale
// ==========================================

#include "globals.h"
#include "textures.h"
#include "shapes.h"
#include "scene.h"
#include "interaction.h"
#include "lights.h"
#include "tvscare.h"

Shader* g_lightingShader = nullptr;
Shader* g_lampShader = nullptr;
Model*  g_playerModel = nullptr;

const glm::vec3 PLAYER_SIZE = glm::vec3(0.5f, PLAYER_HEIGHT, 0.3f);
const glm::vec3 PLAYER_COLOR = glm::vec3(0.75f, 0.55f, 0.45f);

// El model matrix bta3 ay 7aga ( zay el lab: translate -> rotate -> scale )
// model mawgood: nkabaro le el ertefa3 elly 3ayzeeno w n7ot ta7to 3al ard
// masalan sofa.obj ertefa3ha 90 (cm) w e7na 3ayzeen 0.9 metr -> scale 0.01
// mesh mawgood: cube (placeholder) b el size
// layX / layZ: nelef el model nafso (masalan el sekeena wa2fa fel file -> nenayemha)
//   ba3d el laffa ne7seb el 8 arkan bta3et el box tany 3ashan el ta7t yefdal 3al ard
glm::mat4 buildModelMatrix(Model* model, glm::vec3 position, float rotationY, glm::vec3 size, glm::mat4 anim,
                           float layX, float layZ)
{
    glm::mat4 m = glm::mat4(1.0f);
    m = glm::translate(m, position);
    m = glm::rotate(m, glm::radians(rotationY), WORLD_UP);
    m = m * anim;

    // El box el asly: el model (boxMin / boxMax) aw el cube (-0.5 le 0.5)
    glm::vec3 boxMin(-0.5f), boxMax(0.5f);
    glm::vec3 scale = size;
    if (model && model->loaded)
    {
        boxMin = model->boxMin;
        boxMax = model->boxMax;
        float modelHeight = boxMax.y - boxMin.y;
        scale = glm::vec3((modelHeight > 0.0001f) ? size.y / modelHeight : 1.0f);
    }

    // inner = laffa * scale * (nos el box yeb2a 3and 0)
    glm::mat4 inner = glm::mat4(1.0f);
    inner = glm::rotate(inner, glm::radians(layX), glm::vec3(1.0f, 0.0f, 0.0f));
    inner = glm::rotate(inner, glm::radians(layZ), glm::vec3(0.0f, 0.0f, 1.0f));
    inner = glm::scale(inner, scale);
    inner = glm::translate(inner, -(boxMin + boxMax) * 0.5f);

    // El 8 arkan ba3d el inner: a2al y (3ashan n7oto 3al ard)
    float minY = 1e9f;
    for (int i = 0; i < 8; i++)
    {
        glm::vec3 corner((i & 1) ? boxMax.x : boxMin.x, (i & 2) ? boxMax.y : boxMin.y, (i & 4) ? boxMax.z : boxMin.z);
        glm::vec4 c = inner * glm::vec4(corner, 1.0f);
        minY = std::min(minY, c.y);
    }

    m = glm::translate(m, glm::vec3(0.0f, -minY, 0.0f));
    return m * inner;
}

// Nersem model (aw el placeholder makano)
void drawModelOrBox(Model* model, const glm::mat4& matrix, glm::vec3 placeholderColor, glm::vec3 tint)
{
    Shader& shader = *g_lightingShader;

    if (model && model->loaded)
    {
        shader.setMat4("model", matrix);
        shader.setVec2("u_UVScale", glm::vec2(1.0f));
        shader.setVec3("u_Tint", tint);
        model->Draw(shader);
    }
    else
    {
        drawShape(g_cube, shader, matrix, g_textures[TEX_CHECKER], glm::vec2(1.0f), placeholderColor * tint);
    }
}

void drawObjects()
{
    Scene& s = currentScene();

    for (int i = 0; i < (int)s.objects.size(); i++)
    {
        SceneObject& o = s.objects[i];
        if (o.horrorOnly && !g_horror)
            continue;

        float rotation = (o.watchPlayer != 0) ? o.watchAngle : o.rotationY;   // el mask byelef na7yetak
        glm::mat4 m = buildModelMatrix(o.model, o.position, rotation, o.size, getObjectAnimMatrix(o),
                                       o.layX, o.layZ);
        drawModelOrBox(o.model, m, o.color, getObjectTint(o));
    }
}

// El player: bayen fel 3rd person w fel top/front/side
// (mesh bayen fel 1st person, w mesh bayen fel interaction 3ashan mayed5olsh ben el camera w el object)
// el model bayes na7yet +z, fa nelefo (90 - yaw) 3ashan yebos zay el yaw
void drawPlayer()
{
    bool firstPersonView = (g_viewMode == VIEW_PLAYER && !g_thirdPerson);
    if (firstPersonView || g_interactState != INTERACT_NONE)
        return;

    glm::mat4 m = buildModelMatrix(g_playerModel, g_playerPos, 90.0f - g_yaw, PLAYER_SIZE, glm::mat4(1.0f),
                                   0.0f, 0.0f);
    drawModelOrBox(g_playerModel, m, PLAYER_COLOR, glm::vec3(1.0f));
}

void drawFloorsAndWalls()
{
    Scene& s = currentScene();
    Shader& shader = *g_lightingShader;

    for (int i = 0; i < (int)s.floors.size(); i++)
    {
        FloorPiece& f = s.floors[i];
        glm::mat4 m = glm::translate(glm::mat4(1.0f), f.center);
        m = glm::scale(m, glm::vec3(f.width, 1.0f, f.depth));
        drawShape(g_floorShape, shader, m, g_textures[f.texture],
                  glm::vec2(f.width / f.tileSize, f.depth / f.tileSize), glm::vec3(1.0f));
    }

    // El 7itan: nersem el wesh bas (cull) -> men barra (3rd person / front / side) nshoof gowa
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    for (int i = 0; i < (int)s.walls.size(); i++)
    {
        WallPiece& w = s.walls[i];
        glm::mat4 m = glm::translate(glm::mat4(1.0f), w.base);
        m = glm::rotate(m, glm::radians(w.rotationY), WORLD_UP);
        m = glm::scale(m, glm::vec3(w.width, w.height, 1.0f));
        drawShape(g_wallShape, shader, m, g_textures[w.texture],
                  glm::vec2(w.width / 2.0f, w.height / 2.0f), glm::vec3(1.0f));
    }

    glDisable(GL_CULL_FACE);

    // Bert7et el bab: cube b sora el 5ashab
    for (int i = 0; i < (int)s.boxes.size(); i++)
    {
        BoxPiece& b = s.boxes[i];
        glm::mat4 m = glm::translate(glm::mat4(1.0f), b.center);
        m = glm::scale(m, b.size);
        drawShape(g_cube, shader, m, g_textures[b.texture], glm::vec2(1.0f, b.size.y), b.tint);
    }
}

// El lambat el soghayara (zay lab 5): cube soghayar b lon el nour makan kol point light
void drawLightBulbs()
{
    Scene& s = currentScene();
    g_lampShader->use();
    g_lampShader->setMat4("view", g_view);
    g_lampShader->setMat4("projection", g_projection);

    for (int i = 0; i < NR_POINT_LIGHTS; i++)
    {
        const PointLight& p = s.points[i];
        float intensity = pointIntensity(p, i);
        if (!p.showBulb || intensity < 0.05f)
            continue;

        glm::mat4 m = glm::translate(glm::mat4(1.0f), p.position);
        m = glm::scale(m, glm::vec3(0.15f));
        g_lampShader->setMat4("model", m);
        g_lampShader->setVec3("u_Color", glm::min(applyHorrorColor(p.color) * (0.4f + intensity), glm::vec3(1.0f)));

        glBindVertexArray(g_cube.vao);
        glDrawArrays(GL_TRIANGLES, 0, g_cube.vertexCount);

        // El selk bta3 el lamba el mit3alla2a: cube rafee3 men el sa2f lel lamba
        // theta = el mayl, w el cube by2ef 3ala y fa nelefo 3ala z b theta
        if (p.swing)
        {
            glm::vec3 d = p.position - p.anchor;
            float theta = atan2(d.x, -d.y);
            glm::mat4 cord = glm::translate(glm::mat4(1.0f), (p.anchor + p.position) * 0.5f);
            cord = glm::rotate(cord, theta, glm::vec3(0.0f, 0.0f, 1.0f));
            cord = glm::scale(cord, glm::vec3(0.02f, glm::length(d), 0.02f));
            g_lampShader->setMat4("model", cord);
            g_lampShader->setVec3("u_Color", glm::vec3(0.05f));
            glDrawArrays(GL_TRIANGLES, 0, g_cube.vertexCount);
        }
    }
    glBindVertexArray(0);
}

// El ooda el tanya (masalan el garage wara el bab): nersemha b el nour bta3ha hya
// el fekra: ne3'ayar g_currentScene shwaya, nersem, w nraga3o
// (el nour elly beynawar ma3 el interaction (boost / tint) bta3 el ooda elly enta fiha bas, fa nesfaro)
void drawOtherRoom(Shader& shader)
{
    int here = g_currentScene;
    g_currentScene = (here == SCENE_HOUSE) ? SCENE_GARAGE : SCENE_HOUSE;

    float savedBoost[NR_POINT_LIGHTS];
    glm::vec3 savedTint[NR_POINT_LIGHTS];
    for (int i = 0; i < NR_POINT_LIGHTS; i++)
    {
        savedBoost[i] = g_lightBoost[i];
        savedTint[i] = g_lightTint[i];
        g_lightBoost[i] = 0.0f;
        g_lightTint[i] = glm::vec3(1.0f);
    }

    applyLights(shader);
    drawFloorsAndWalls();
    drawObjects();
    drawLightBulbs();   // dah beyesta3mel el lamp shader

    for (int i = 0; i < NR_POINT_LIGHTS; i++)
    {
        g_lightBoost[i] = savedBoost[i];
        g_lightTint[i] = savedTint[i];
    }
    g_currentScene = here;

    shader.use();
    applyLights(shader);   // nraga3 nour el ooda elly enta fiha
}

void drawScene()
{
    Scene& s = currentScene();
    Shader& shader = *g_lightingShader;

    shader.use();
    shader.setMat4("view", g_view);
    shader.setMat4("projection", g_projection);
    shader.setVec3("viewPos", g_cameraPos);
    shader.setFloat("material.shininess", 32.0f);
    applyLights(shader);

    // El dalma: fel horror a2rab. fel top/front/side mafeesh (el camera ba3eeda)
    bool orthoView = (g_viewMode != VIEW_PLAYER && g_interactState == INTERACT_NONE);
    shader.setVec3("u_FogColor", s.skyColor);
    shader.setFloat("u_FogStart", orthoView ? 1000.0f : (g_horror ? 3.0f : 8.0f));
    shader.setFloat("u_FogEnd", orthoView ? 2000.0f : (g_horror ? 14.0f : 26.0f));

    drawOtherRoom(shader);
    drawFloorsAndWalls();
    drawObjects();
    drawPlayer();

    // El mask elly 3al shashet el TV (aw byenot 3aleek) - nafs model el mask
    glm::vec3 maskPos;
    float maskRotation, maskHeight;
    if (getTvMask(maskPos, maskRotation, maskHeight))
    {
        Model* mask = findMaskModel();
        glm::mat4 m = buildModelMatrix(mask, maskPos, maskRotation,
                                       glm::vec3(maskHeight * 0.6f, maskHeight, maskHeight * 0.35f),
                                       glm::mat4(1.0f), 0.0f, 0.0f);
        drawModelOrBox(mask, m, glm::vec3(0.95f), glm::vec3(1.6f));
    }

    drawLightBulbs();
    drawTvScreen(g_view, g_projection);
}

#endif
