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

Shader* g_lightingShader = nullptr;
Shader* g_lampShader = nullptr;
Model*  g_playerModel = nullptr;

const glm::vec3 PLAYER_SIZE = glm::vec3(0.5f, PLAYER_HEIGHT, 0.3f);
const glm::vec3 PLAYER_COLOR = glm::vec3(0.75f, 0.55f, 0.45f);

// El model matrix bta3 ay 7aga ( zay el lab: translate -> rotate -> scale )
// model mawgood: nkabaro le el ertefa3 elly 3ayzeeno w n7ot ta7to 3al ard
// masalan sofa.obj ertefa3ha 90 (cm) w e7na 3ayzeen 0.9 metr -> scale 0.01
// mesh mawgood: cube (placeholder) b el size
glm::mat4 buildModelMatrix(Model* model, glm::vec3 position, float rotationY, glm::vec3 size, glm::mat4 anim)
{
    glm::mat4 m = glm::mat4(1.0f);
    m = glm::translate(m, position);
    m = glm::rotate(m, glm::radians(rotationY), WORLD_UP);
    m = m * anim;

    if (model && model->loaded)
    {
        float modelHeight = model->boxMax.y - model->boxMin.y;
        float s = (modelHeight > 0.0001f) ? size.y / modelHeight : 1.0f;
        glm::vec3 bottomCenter((model->boxMin.x + model->boxMax.x) * 0.5f, model->boxMin.y,
                               (model->boxMin.z + model->boxMax.z) * 0.5f);

        m = glm::scale(m, glm::vec3(s));
        m = glm::translate(m, -bottomCenter);
    }
    else
    {
        m = glm::scale(m, size);
        m = glm::translate(m, glm::vec3(0.0f, 0.5f, 0.0f));   // el cube men -0.5 -> nerfa3o yeb2a 3al ard
    }

    return m;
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

        glm::mat4 m = buildModelMatrix(o.model, o.position, o.rotationY, o.size, getObjectAnimMatrix(o));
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

    glm::mat4 m = buildModelMatrix(g_playerModel, g_playerPos, 90.0f - g_yaw, PLAYER_SIZE, glm::mat4(1.0f));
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
    }
    glBindVertexArray(0);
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

    drawFloorsAndWalls();
    drawObjects();
    drawPlayer();
    drawLightBulbs();
}

#endif
