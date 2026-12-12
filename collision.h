// ===== collision.h: box lekol model (marra wa7da ba3d el load) =====
// El fekra: kol object leh box men fo2 (x, z). el player dayra.
// 2abl ma net7arak: law el makan el gedeed gowa box -> manet7araksh (camera.h: hitsObject)
#ifndef COLLISION_H
#define COLLISION_H

#include "globals.h"
#include "scene.h"
#include "render.h"

// Box object wa7ed: nefs el matrix elly benersem beha (buildModelMatrix)
// nedrab el 8 arkan bta3et box el model fel matrix -> a2al w a3la x / y / z fel 3alam
// masalan el kanaba ba3d el laffa -90: men x -2.45 le -1.55 w z -1 le 1
void computeObjectBox(SceneObject& o)
{
    o.hasBox = false;
    if (!o.solid || o.horrorOnly)
        return;

    glm::mat4 m = buildModelMatrix(o.model, o.position, o.rotationY, o.size, glm::mat4(1.0f), o.layX, o.layZ);

    glm::vec3 boxMin(-0.5f), boxMax(0.5f);   // el placeholder cube
    if (o.model && o.model->loaded)
    {
        boxMin = o.model->boxMin;
        boxMax = o.model->boxMax;
    }

    glm::vec3 lo(1e9f), hi(-1e9f);
    for (int i = 0; i < 8; i++)
    {
        glm::vec3 corner((i & 1) ? boxMax.x : boxMin.x, (i & 2) ? boxMax.y : boxMin.y, (i & 4) ? boxMax.z : boxMin.z);
        glm::vec3 c = glm::vec3(m * glm::vec4(corner, 1.0f));
        lo = glm::min(lo, c);
        hi = glm::max(hi, c);
    }

    // Fo2 el ras (el marwa7a, el mask, el kotob fo2 el maktaba) -> mafeesh collision
    if (lo.y > 1.5f)
        return;

    o.hitMin = glm::vec2(lo.x, lo.z);
    o.hitMax = glm::vec2(hi.x, hi.z);
    o.hasBox = true;
}

// Kol el objects fel 2 scenes (ba3d loadSceneModels 3ashan ne3raf box kol model)
void computeCollisionBoxes()
{
    for (int i = 0; i < SCENE_COUNT; i++)
    {
        for (int j = 0; j < (int)g_scenes[i].objects.size(); j++)
            computeObjectBox(g_scenes[i].objects[j]);
    }
}

#endif
