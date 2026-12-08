#ifndef SCENE_H
#define SCENE_H

// ==========================================
// El scenes: el beit (Casey) w el garage
// kol scene: el objects (models) + el 7itan + el ard + el 7odood + el nour
// law 3ayez t3'ayar makan 7aga aw 7agmaha: hena bas (buildHouse / buildGarage)
// ==========================================

#include "globals.h"
#include "textures.h"

#include <cctype>

// ===== Anwa3 el 7araka (lel interaction w lel horror) =====
const int ANIM_NONE      = 0;
const int ANIM_ROTATE    = 1;   // yelef w yerga3 (el bab byetfete7 w ye2fel) - amount = daraga
const int ANIM_TRANSLATE = 2;   // yet7arak f etegah w yerga3 (bab el garage yetla3) - amount = metr
const int ANIM_SCALE     = 3;   // yekbar w yerga3 (el popcorn) - amount = el zyada (0.6 = 60%)
const int ANIM_SPIN      = 4;   // laffat kamla (el marwa7a) - amount = 3adad el laffat
const int ANIM_SHAKE     = 5;   // yetrese3 (el telephone) - amount = metr
const int ANIM_SWING     = 6;   // zay el bandool rayeh gay (el badla el mit3alla2a) - amount = daraga

// ===== El nour =====
struct DirLight
{
    glm::vec3 direction;   // el nour gay men fein (zay el 2amar)
    glm::vec3 color;
    float intensity;
};

struct PointLight
{
    glm::vec3 position;
    glm::vec3 color;
    float intensity;
    bool on;
    bool flicker;     // beyrfrf lewa7do (el TV)
    bool showBulb;    // nersem cube soghayar makano (zay el lamp fel lab 5)
};

const int NR_POINT_LIGHTS = 4;   // lazem nafs el rakam elly fel lighting.fs

// ===== Kol object fel scene: el model bta3o + makano + law interactive bey3mel eh =====
// masalan el telephone: range 1.5 w lazem tebosloh b zawya a2al men 30 daraga
struct SceneObject
{
    std::string name;       // byeban fel HUD ("PRESS E: PHONE")
    std::string folder;     // el folder elly feh el model (ay .obj / .fbx / .gltf / .glb gowah)
    glm::vec3 position;     // makan el ta7t bta3o (el ard elly 3aleha)
    float rotationY;        // el laffa (bel daraga): 0 = bayes na7yet +z
    glm::vec3 size;         // (3ard, ertefa3, 3om2) bel metr: el model byetkabar le el ertefa3 da
    glm::vec3 color;        // lon el placeholder (law el model mesh mawgood)
    Model* model = nullptr;

    // ===== El interaction =====
    bool  interactive = false;
    float range = 0.0f;         // a2sa masafa (metr) yenfa3 nedoos E menha
    float maxAngle = 0.0f;      // a2sa zawya ben el player w el object
    float camDistance = 2.0f;   // el camera btb2a b3eed 2ad eh
    float camAngle = 0.0f;      // w men anhy na7ya (0 = 2odamo, 90 = shmalo)
    float camHeight = 0.5f;     // w fo2 nos el object b 2ad eh
    int   animType = ANIM_NONE;
    glm::vec3 animAxis = glm::vec3(0.0f, 1.0f, 0.0f);
    float animAmount = 0.0f;
    glm::vec3 animPivot = glm::vec3(0.0f);   // byelef 7awalen eh (masalan el mafasla bta3et el bab)
    float animDuration = 3.0f;               // el 7araka bta5od 2ad eh
    glm::vec3 animTint = glm::vec3(1.0f);    // lono byet3'ayar le eh (1,1,1 = mafeesh)
    int   lightIndex = -1;                   // nour byenawar ma3ah (-1 = mafeesh)

    // ===== El horror (bey3mel eh lewa7do) =====
    int   horrorType = ANIM_NONE;
    glm::vec3 horrorAxis = glm::vec3(0.0f, 1.0f, 0.0f);
    float horrorAmount = 0.0f;
    glm::vec3 horrorPivot = glm::vec3(0.0f);
    bool  horrorOnly = false;                // byeban bas fel horror (Ghostface)

    // ===== El 7ala delwa2ty =====
    bool  active = false;      // el interaction shaghala
    float animTime = 0.0f;     // ba2alha 2ad eh
};

// 7etta men 7eta (lo7): base = nos el 7erf el ta7tany
struct WallPiece
{
    glm::vec3 base;
    float width;
    float height;
    float rotationY;   // 0 = bayes +z, 180 = -z, 90 = +x, -90 = -x (lazem tbos gowa el ooda)
    int texture;
};

// 7etta ard
struct FloorPiece
{
    glm::vec3 center;
    float width;    // 3ala x
    float depth;    // 3ala z
    int texture;
    float tileSize; // el sora betkarar kol kam metr
};

struct Scene
{
    std::string name;
    std::vector<SceneObject> objects;
    std::vector<WallPiece> walls;
    std::vector<FloorPiece> floors;

    glm::vec2 boundMin;     // el 7odood (x, z): el player mayetla3sh barraha
    glm::vec2 boundMax;
    glm::vec3 playerStart;
    float startYaw;
    glm::vec3 viewCenter;   // nos el scene (lel top / front / side)
    glm::vec3 viewSize;     // 7agm el scene (3ard, ertefa3, 3om2)

    DirLight moon;
    PointLight points[NR_POINT_LIGHTS];

    glm::vec3 skyColor;     // lon el 5alfeya
};

Scene g_scenes[SCENE_COUNT];

// Nzawed object (w nraga3 reference 3ashan nkamel nzabat el ba2y)
SceneObject& addObject(Scene& scene, const std::string& name, const std::string& folder,
                       glm::vec3 position, float rotationY, glm::vec3 size, glm::vec3 color)
{
    SceneObject o;
    o.name = name;
    o.folder = folder;
    o.position = position;
    o.rotationY = rotationY;
    o.size = size;
    o.color = color;
    scene.objects.push_back(o);
    return scene.objects.back();
}

// Ne5aly el object interactive: masafto w zawyeto w makan el camera bta3to
void makeInteractive(SceneObject& o, float range, float maxAngle,
                     float camDistance, float camAngle, float camHeight)
{
    o.interactive = true;
    o.range = range;
    o.maxAngle = maxAngle;
    o.camDistance = camDistance;
    o.camAngle = camAngle;
    o.camHeight = camHeight;
}

// El 7araka lama nedoos E
void setInteraction(SceneObject& o, int type, glm::vec3 axis, float amount, glm::vec3 pivot)
{
    o.animType = type;
    o.animAxis = axis;
    o.animAmount = amount;
    o.animPivot = pivot;
}

// El 7araka lewa7do fel horror
void setHorror(SceneObject& o, int type, glm::vec3 axis, float amount, glm::vec3 pivot)
{
    o.horrorType = type;
    o.horrorAxis = axis;
    o.horrorAmount = amount;
    o.horrorPivot = pivot;
}

void addWall(Scene& scene, glm::vec3 base, float width, float height, float rotationY, int texture)
{
    WallPiece w = { base, width, height, rotationY, texture };
    scene.walls.push_back(w);
}

void addFloor(Scene& scene, glm::vec3 center, float width, float depth, int texture, float tileSize)
{
    FloorPiece f = { center, width, depth, texture, tileSize };
    scene.floors.push_back(f);
}

PointLight makePointLight(glm::vec3 position, glm::vec3 color, float intensity,
                          bool flicker, bool showBulb)
{
    PointLight p = { position, color, intensity, true, flicker, showBulb };
    return p;
}

// ==========================================
// Scene 1: beit Casey bel leil (salon + matba5)
// el ooda: x men -6 le 6, z men -5 le 5, el sa2f 3 metr
// fel 7eta el wara feh shebak kebeer (Ghostface byeban barra fel horror)
// ==========================================
void buildHouse()
{
    Scene& s = g_scenes[SCENE_HOUSE];
    s.name = "SCENE 1: CASEY HOUSE";
    s.boundMin = glm::vec2(-5.6f, -4.6f);
    s.boundMax = glm::vec2(5.6f, 4.6f);
    s.playerStart = glm::vec3(-1.0f, 0.0f, 3.0f);
    s.startYaw = -90.0f;
    s.viewCenter = glm::vec3(0.0f, 1.5f, 0.0f);
    s.viewSize = glm::vec3(12.0f, 3.0f, 10.0f);
    s.skyColor = glm::vec3(0.02f, 0.03f, 0.06f);

    // ===== El ard =====
    addFloor(s, glm::vec3(0.0f, -0.01f, -4.0f), 40.0f, 40.0f, TEX_GRASS, 4.0f);   // barra
    addFloor(s, glm::vec3(0.0f, 0.0f, 0.0f), 12.0f, 10.0f, TEX_WOOD, 2.0f);       // gowa

    // ===== El 7itan (kol wa7da btbos gowa) =====
    // El wara (z = -5) feh shebak: x men -1.5 le 1.5, y men 1 le 2.4
    addWall(s, glm::vec3(-3.75f, 0.0f, -5.0f), 4.5f, 3.0f, 0.0f, TEX_WALLPAPER);
    addWall(s, glm::vec3(3.75f, 0.0f, -5.0f), 4.5f, 3.0f, 0.0f, TEX_WALLPAPER);
    addWall(s, glm::vec3(0.0f, 0.0f, -5.0f), 3.0f, 1.0f, 0.0f, TEX_WALLPAPER);    // ta7t el shebak
    addWall(s, glm::vec3(0.0f, 2.4f, -5.0f), 3.0f, 0.6f, 0.0f, TEX_WALLPAPER);    // fo2 el shebak

    // El 2odam (z = 5) feh el bab: x men 2.45 le 3.55, ertefa3 2.1
    addWall(s, glm::vec3(-1.775f, 0.0f, 5.0f), 8.45f, 3.0f, 180.0f, TEX_WALLPAPER);
    addWall(s, glm::vec3(4.775f, 0.0f, 5.0f), 2.45f, 3.0f, 180.0f, TEX_WALLPAPER);
    addWall(s, glm::vec3(3.0f, 2.1f, 5.0f), 1.1f, 0.9f, 180.0f, TEX_WALLPAPER);   // fo2 el bab

    addWall(s, glm::vec3(-6.0f, 0.0f, 0.0f), 10.0f, 3.0f, 90.0f, TEX_WALLPAPER);  // shmal
    addWall(s, glm::vec3(6.0f, 0.0f, 0.0f), 10.0f, 3.0f, -90.0f, TEX_WALLPAPER);  // yemeen

    // ===== El objects =====
    // 1) El bab: byetfete7 (laffa 7awalen el mafasla)
    SceneObject& door = addObject(s, "FRONT DOOR", "assets/house/door",
                                  glm::vec3(3.0f, 0.0f, 4.95f), 180.0f, glm::vec3(1.0f, 2.1f, 0.08f),
                                  glm::vec3(0.45f, 0.28f, 0.15f));
    makeInteractive(door, 2.0f, 35.0f, 2.4f, 0.0f, 0.1f);
    setInteraction(door, ANIM_ROTATE, glm::vec3(0.0f, 1.0f, 0.0f), 80.0f, glm::vec3(-0.5f, 0.0f, 0.0f));
    setHorror(door, ANIM_ROTATE, glm::vec3(0.0f, 1.0f, 0.0f), 25.0f, glm::vec3(-0.5f, 0.0f, 0.0f));

    // 2) El telephone: byetrese3 w ye2a7mar (byerenn)
    addObject(s, "SIDE TABLE", "assets/house/side_table",
              glm::vec3(-2.5f, 0.0f, 2.3f), 0.0f, glm::vec3(0.5f, 0.6f, 0.5f), glm::vec3(0.35f, 0.22f, 0.12f));
    SceneObject& phone = addObject(s, "PHONE", "assets/house/phone",
                                   glm::vec3(-2.5f, 0.6f, 2.3f), -90.0f, glm::vec3(0.22f, 0.12f, 0.12f),
                                   glm::vec3(0.9f, 0.9f, 0.85f));
    makeInteractive(phone, 1.6f, 30.0f, 0.75f, 0.0f, 0.3f);
    setInteraction(phone, ANIM_SHAKE, glm::vec3(1.0f, 0.0f, 0.0f), 0.02f, glm::vec3(0.0f));
    phone.animTint = glm::vec3(1.0f, 0.2f, 0.2f);
    setHorror(phone, ANIM_SHAKE, glm::vec3(1.0f, 0.0f, 0.0f), 0.015f, glm::vec3(0.0f));

    // 3) El lamba el wa2fa: el nour byenawar (point light 0)
    SceneObject& lamp = addObject(s, "FLOOR LAMP", "assets/house/floor_lamp",
                                  glm::vec3(-4.8f, 0.0f, 3.8f), 45.0f, glm::vec3(0.5f, 1.7f, 0.5f),
                                  glm::vec3(0.9f, 0.85f, 0.6f));
    makeInteractive(lamp, 1.8f, 35.0f, 1.8f, 0.0f, 0.4f);
    setInteraction(lamp, ANIM_SWING, glm::vec3(1.0f, 0.0f, 0.0f), 4.0f, glm::vec3(0.0f));
    lamp.animTint = glm::vec3(1.6f, 1.4f, 0.6f);
    lamp.lightIndex = 0;

    // 4) El popcorn 3al botagaz: byekbar (scaling)
    addObject(s, "STOVE", "assets/house/stove",
              glm::vec3(4.8f, 0.0f, -4.35f), 0.0f, glm::vec3(0.8f, 0.9f, 0.7f), glm::vec3(0.8f, 0.8f, 0.8f));
    SceneObject& pot = addObject(s, "POPCORN", "assets/house/popcorn_pot",
                                 glm::vec3(4.8f, 0.9f, -4.35f), 0.0f, glm::vec3(0.35f, 0.25f, 0.35f),
                                 glm::vec3(0.75f, 0.75f, 0.8f));
    makeInteractive(pot, 1.8f, 35.0f, 1.0f, 0.0f, 0.45f);
    setInteraction(pot, ANIM_SCALE, glm::vec3(0.0f), 0.8f, glm::vec3(0.0f));
    setHorror(pot, ANIM_SCALE, glm::vec3(0.0f), 0.15f, glm::vec3(0.0f));

    // ===== El ba2y (mesh interactive) =====
    addObject(s, "SOFA", "assets/house/sofa",
              glm::vec3(-2.6f, 0.0f, 0.5f), -90.0f, glm::vec3(2.0f, 0.9f, 0.9f), glm::vec3(0.5f, 0.12f, 0.12f));
    addObject(s, "TV", "assets/house/tv",
              glm::vec3(-5.5f, 0.0f, 0.5f), 90.0f, glm::vec3(1.2f, 1.2f, 0.5f), glm::vec3(0.15f, 0.15f, 0.15f));
    addObject(s, "FRIDGE", "assets/house/fridge",
              glm::vec3(3.5f, 0.0f, -4.4f), 0.0f, glm::vec3(0.8f, 1.8f, 0.7f), glm::vec3(0.9f, 0.9f, 0.92f));
    addObject(s, "KITCHEN TABLE", "assets/house/kitchen_table",
              glm::vec3(2.5f, 0.0f, -1.5f), 0.0f, glm::vec3(1.4f, 0.75f, 0.9f), glm::vec3(0.55f, 0.38f, 0.2f));
    SceneObject& chair = addObject(s, "CHAIR", "assets/house/chair",
                                   glm::vec3(2.5f, 0.0f, -0.6f), 180.0f, glm::vec3(0.5f, 0.95f, 0.5f),
                                   glm::vec3(0.5f, 0.33f, 0.18f));
    setHorror(chair, ANIM_SWING, glm::vec3(1.0f, 0.0f, 0.0f), 7.0f, glm::vec3(0.0f));   // betetmargah lewa7daha
    addObject(s, "BOOKSHELF", "assets/house/bookshelf",
              glm::vec3(5.7f, 0.0f, 2.0f), -90.0f, glm::vec3(1.0f, 1.9f, 0.35f), glm::vec3(0.4f, 0.25f, 0.12f));

    // Ghostface barra el shebak: byeban bas fel horror w byemshy shmal w yemeen
    SceneObject& ghost = addObject(s, "GHOSTFACE", "assets/house/ghostface",
                                   glm::vec3(0.0f, 0.0f, -8.0f), 0.0f, glm::vec3(0.6f, 1.85f, 0.4f),
                                   glm::vec3(0.05f, 0.05f, 0.05f));
    ghost.horrorOnly = true;
    setHorror(ghost, ANIM_TRANSLATE, glm::vec3(1.0f, 0.0f, 0.0f), 2.5f, glm::vec3(0.0f));

    // ===== El nour =====
    s.moon.direction = glm::vec3(0.2f, -0.6f, 1.0f);   // gay men wara el beit (men el shebak)
    s.moon.color = glm::vec3(0.45f, 0.5f, 0.75f);
    s.moon.intensity = 0.75f;

    s.points[0] = makePointLight(glm::vec3(-4.8f, 1.6f, 3.8f), glm::vec3(1.0f, 0.75f, 0.45f), 1.0f, false, false); // el lamba
    s.points[1] = makePointLight(glm::vec3(-4.9f, 1.0f, 0.5f), glm::vec3(0.45f, 0.6f, 1.0f), 0.9f, true, false);   // el TV
    s.points[2] = makePointLight(glm::vec3(3.5f, 2.8f, -2.5f), glm::vec3(0.9f, 0.85f, 0.7f), 0.6f, false, true);   // el matba5
    s.points[3] = makePointLight(glm::vec3(2.5f, 2.3f, -6.5f), glm::vec3(1.0f, 0.55f, 0.2f), 0.9f, false, true);   // barra
}

// ==========================================
// Scene 2: el garage (el party)
// el ooda: x men -5 le 5, z men -6 le 6, el sa2f 3.2 metr
// el 7eta el 2odam feha bab el garage (lama yetfete7 el share3 byeban)
// ==========================================
void buildGarage()
{
    Scene& s = g_scenes[SCENE_GARAGE];
    s.name = "SCENE 2: THE GARAGE";
    s.boundMin = glm::vec2(-4.6f, -5.6f);
    s.boundMax = glm::vec2(4.6f, 5.6f);
    s.playerStart = glm::vec3(-2.8f, 0.0f, 4.5f);
    s.startYaw = -90.0f;
    s.viewCenter = glm::vec3(0.0f, 1.6f, 0.0f);
    s.viewSize = glm::vec3(10.0f, 3.2f, 12.0f);
    s.skyColor = glm::vec3(0.03f, 0.02f, 0.04f);

    addFloor(s, glm::vec3(0.0f, -0.01f, 11.0f), 20.0f, 10.0f, TEX_ASPHALT, 4.0f);   // el share3 barra
    addFloor(s, glm::vec3(0.0f, -0.02f, 0.0f), 40.0f, 40.0f, TEX_GRASS, 4.0f);      // ard ba3eeda
    addFloor(s, glm::vec3(0.0f, 0.0f, 0.0f), 10.0f, 12.0f, TEX_CONCRETE, 3.0f);    // gowa

    // El 2odam (z = 6) feha fat7et bab el garage: x men -2.5 le 2.5, ertefa3 2.6
    addWall(s, glm::vec3(-3.75f, 0.0f, 6.0f), 2.5f, 3.2f, 180.0f, TEX_BRICK);
    addWall(s, glm::vec3(3.75f, 0.0f, 6.0f), 2.5f, 3.2f, 180.0f, TEX_BRICK);
    addWall(s, glm::vec3(0.0f, 2.6f, 6.0f), 5.0f, 0.6f, 180.0f, TEX_BRICK);
    addWall(s, glm::vec3(0.0f, 0.0f, -6.0f), 10.0f, 3.2f, 0.0f, TEX_BRICK);   // wara
    addWall(s, glm::vec3(-5.0f, 0.0f, 0.0f), 12.0f, 3.2f, 90.0f, TEX_BRICK);  // shmal
    addWall(s, glm::vec3(5.0f, 0.0f, 0.0f), 12.0f, 3.2f, -90.0f, TEX_BRICK);  // yemeen

    // 1) Bab el garage: yetla3 fo2 (translation)
    SceneObject& gdoor = addObject(s, "GARAGE DOOR", "assets/garage/garage_door",
                                   glm::vec3(0.0f, 0.0f, 5.95f), 180.0f, glm::vec3(5.0f, 2.6f, 0.1f),
                                   glm::vec3(0.7f, 0.7f, 0.72f));
    makeInteractive(gdoor, 3.0f, 35.0f, 5.0f, 0.0f, 0.2f);
    setInteraction(gdoor, ANIM_TRANSLATE, glm::vec3(0.0f, 1.0f, 0.0f), 2.4f, glm::vec3(0.0f));
    setHorror(gdoor, ANIM_SHAKE, glm::vec3(1.0f, 0.0f, 0.0f), 0.03f, glm::vec3(0.0f));

    // 2) El 3arabeya: tetrese3 (el motor) w te2a7mar w el fawanees tenawar (point light 2)
    SceneObject& car = addObject(s, "CAR", "assets/garage/car",
                                 glm::vec3(0.0f, 0.0f, 1.2f), 0.0f, glm::vec3(1.9f, 1.45f, 4.4f),
                                 glm::vec3(0.2f, 0.25f, 0.45f));
    makeInteractive(car, 3.2f, 40.0f, 5.0f, 35.0f, 0.6f);
    setInteraction(car, ANIM_SHAKE, glm::vec3(0.0f, 1.0f, 0.0f), 0.015f, glm::vec3(0.0f));
    car.animTint = glm::vec3(1.6f, 0.4f, 0.4f);
    car.lightIndex = 2;

    // 3) El marwa7a fel sa2f: btlef laffat kamla (spin)
    SceneObject& fan = addObject(s, "CEILING FAN", "assets/garage/ceiling_fan",
                                 glm::vec3(0.0f, 2.7f, -3.5f), 0.0f, glm::vec3(1.2f, 0.45f, 1.2f),
                                 glm::vec3(0.6f, 0.5f, 0.4f));
    makeInteractive(fan, 2.2f, 45.0f, 1.8f, 0.0f, -0.9f);
    setInteraction(fan, ANIM_SPIN, glm::vec3(0.0f, 1.0f, 0.0f), 3.0f, glm::vec3(0.0f));
    setHorror(fan, ANIM_SPIN, glm::vec3(0.0f, 1.0f, 0.0f), 0.5f, glm::vec3(0.0f));

    // 4) Badlet Ghostface el mit3alla2a: btetmargah zay el bandool (swing 7awalen el shama3a fo2)
    SceneObject& costume = addObject(s, "GHOSTFACE COSTUME", "assets/garage/costume",
                                     glm::vec3(-4.7f, 0.9f, -2.0f), 90.0f, glm::vec3(0.6f, 1.6f, 0.3f),
                                     glm::vec3(0.05f, 0.05f, 0.05f));
    makeInteractive(costume, 2.0f, 35.0f, 2.0f, 0.0f, 0.2f);
    setInteraction(costume, ANIM_SWING, glm::vec3(1.0f, 0.0f, 0.0f), 25.0f, glm::vec3(0.0f, 1.6f, 0.0f));
    setHorror(costume, ANIM_SWING, glm::vec3(1.0f, 0.0f, 0.0f), 12.0f, glm::vec3(0.0f, 1.6f, 0.0f));

    // ===== El ba2y =====
    addObject(s, "WORKBENCH", "assets/garage/workbench",
              glm::vec3(4.4f, 0.0f, -3.5f), -90.0f, glm::vec3(2.0f, 0.95f, 0.8f), glm::vec3(0.5f, 0.35f, 0.2f));
    addObject(s, "OLD TV", "assets/garage/old_tv",
              glm::vec3(4.5f, 0.95f, -3.9f), -90.0f, glm::vec3(0.6f, 0.5f, 0.5f), glm::vec3(0.2f, 0.18f, 0.15f));
    addObject(s, "TOOL SHELF", "assets/garage/tool_shelf",
              glm::vec3(4.6f, 0.0f, 1.5f), -90.0f, glm::vec3(1.5f, 2.0f, 0.5f), glm::vec3(0.35f, 0.35f, 0.4f));
    addObject(s, "COOLER", "assets/garage/cooler",
              glm::vec3(-4.0f, 0.0f, 3.5f), 90.0f, glm::vec3(0.7f, 0.5f, 0.45f), glm::vec3(0.2f, 0.4f, 0.8f));
    addObject(s, "TRASH BIN", "assets/garage/trash_bin",
              glm::vec3(-4.3f, 0.0f, 5.0f), 0.0f, glm::vec3(0.5f, 0.9f, 0.5f), glm::vec3(0.25f, 0.3f, 0.25f));
    addObject(s, "TIRES", "assets/garage/tires",
              glm::vec3(-4.1f, 0.0f, -4.9f), 0.0f, glm::vec3(0.7f, 0.8f, 0.7f), glm::vec3(0.1f, 0.1f, 0.1f));
    addObject(s, "LADDER", "assets/garage/ladder",
              glm::vec3(2.0f, 0.0f, -5.8f), 0.0f, glm::vec3(0.6f, 2.4f, 0.2f), glm::vec3(0.7f, 0.6f, 0.3f));

    // ===== El nour =====
    s.moon.direction = glm::vec3(-0.2f, -0.8f, -0.6f);
    s.moon.color = glm::vec3(0.4f, 0.45f, 0.7f);
    s.moon.intensity = 0.65f;

    s.points[0] = makePointLight(glm::vec3(0.0f, 2.9f, 0.5f), glm::vec3(1.0f, 0.85f, 0.6f), 1.0f, false, true);  // el lamba fel sa2f
    s.points[1] = makePointLight(glm::vec3(3.9f, 1.3f, -3.9f), glm::vec3(0.45f, 0.6f, 1.0f), 0.8f, true, false); // el TV el adeem
    s.points[2] = makePointLight(glm::vec3(0.0f, 0.7f, 3.8f), glm::vec3(1.0f, 1.0f, 0.85f), 0.0f, false, false); // fawanees el 3arabeya (ma2foola)
    s.points[3] = makePointLight(glm::vec3(3.0f, 3.0f, 10.0f), glm::vec3(1.0f, 0.55f, 0.2f), 1.0f, false, true); // 3amood el share3
}

// Ndawar 3ala awel file model fel folder (masalan sofa.obj aw scene.gltf)
// 3ashan t7ot el model fel folder bas men 3'er ma t3'ayar el code
std::string findModelFile(const std::string& folder)
{
    const char* prefixes[] = { "", "../", "../../", "../../../" };
    const char* extensions[] = { ".glb", ".gltf", ".fbx", ".obj", ".dae", ".3ds" };

    for (int p = 0; p < 4; p++)
    {
        std::string dir = std::string(prefixes[p]) + folder;
        std::error_code ec;
        if (!std::filesystem::is_directory(dir, ec))
            continue;

        for (int e = 0; e < 6; e++)
        {
            for (const auto& entry : std::filesystem::directory_iterator(dir, ec))
            {
                std::string ext = entry.path().extension().string();
                for (char& c : ext)
                    c = (char)tolower(c);

                if (ext == extensions[e])
                    return entry.path().string();
            }
        }
    }

    return "";
}

// Nload kol el models (law folder fady: el model "loaded = false" w byetrsem placeholder)
void loadSceneModels()
{
    for (int i = 0; i < SCENE_COUNT; i++)
    {
        for (int j = 0; j < (int)g_scenes[i].objects.size(); j++)
        {
            SceneObject& o = g_scenes[i].objects[j];
            std::string path = findModelFile(o.folder);

            if (path == "")
                std::cout << "No model in " << o.folder << " (drawing a placeholder box)" << std::endl;

            o.model = new Model(path);
        }
    }
}

void buildScenes()
{
    buildHouse();
    buildGarage();
}

#endif
