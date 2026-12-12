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
const int ANIM_TRANSLATE = 2;   // yet7arak f etegah w yerga3 - amount = metr
const int ANIM_SCALE     = 3;   // yekbar w yerga3 - amount = el zyada (0.6 = 60%)
const int ANIM_SPIN      = 4;   // laffat kamla (el marwa7a) - amount = 3adad el laffat
const int ANIM_SHAKE     = 5;   // yetrese3 (el telephone, el 3arabeya) - amount = metr
const int ANIM_SWING     = 6;   // zay el bandool rayeh gay (el haykal, el korsy el hazaz) - amount = daraga
const int ANIM_FLASH     = 7;   // el TV: el shasha betnawar alwan w maktoob 3aleha (shoof tvscare.h) - mafeesh 7araka
const int ANIM_FALL      = 8;   // el kotob bto2a3 men el maktaba 3al ard w terga3 - amount = 2ad eh tetla3 le 2odam
const int ANIM_LIFT      = 9;   // el sekeena: tetla3 fo2 w telef w tenzel - amount = el ertefa3
const int ANIM_LUNGE     = 10;  // el haykal byenot 3aleek fag2a w yerga3 - amount = el masafa
const int ANIM_BOUNCE    = 11;  // el 3arabeya btenot fo2 w ta7t (horror) - amount = el ertefa3
const int ANIM_SLAM      = 12;  // bab el garage yetla3 bboto2 w yenzel fag2a (horror) - amount = el ertefa3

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
    bool swing;       // lamba mit3alla2a b selk: fel horror btetmargah (w el nour ma3aha)
    bool blinkInHorror; // fel horror tenawar w tetfy (fawanees el 3arabeya)
    glm::vec3 anchor;   // makan el selk fel sa2f (lel lamba el btetmargah)
    float swingLength;  // tool el selk
};

const int NR_POINT_LIGHTS = 4;   // lazem nafs el rakam elly fel lighting.fs

// ===== Kol object fel scene: el model bta3o + makano + law interactive bey3mel eh =====
// masalan el telephone: range 1.6 w lazem tebosloh b zawya a2al men 30 daraga
struct SceneObject
{
    std::string name;       // byeban fel HUD ("PRESS E: PHONE")
    std::string folder;     // el folder elly feh el model (ay .obj / .fbx / .gltf / .glb gowah)
    glm::vec3 position;     // makan el ta7t bta3o (el ard aw el tarabeeza elly 3aleha)
    float rotationY;        // el laffa (bel daraga): 0 = bayes na7yet +z
    float layX = 0.0f;      // nelef el model nafso 3ala x / z (masalan el sekeena wa2fa fel file -> nenayemha)
    float layZ = 0.0f;
    glm::vec3 size;         // (3ard, ertefa3, 3om2) bel metr: el model byetkabar le el ertefa3 da (2abl el layX/layZ)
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
    std::string sound;                       // el sot elly beyshtaghal ma3 E (masalan "phone.wav")
    int   lightIndex = -1;                   // nour byenawar ma3ah (-1 = mafeesh)
    bool  blinkLight = false;                // el nour beyrmesh (yenawar w yetfy) badal ma yenawar 3ala tool
    int   triggerGroup = 0;                  // law > 0: E 3aleh bey7arak kol el objects elly fel group da (el maktaba -> el kotob)
    int   group = 0;                         // el group bta3o (el kotob = 1)
    float animDelay = 0.0f;                  // yestana 2ad eh (men 0 le 1) 2abl ma yebda2 (kol ketab wara el tany)

    // ===== El horror (bey3mel eh lewa7do) =====
    int   horrorType = ANIM_NONE;
    glm::vec3 horrorAxis = glm::vec3(0.0f, 1.0f, 0.0f);
    float horrorAmount = 0.0f;
    glm::vec3 horrorPivot = glm::vec3(0.0f);
    glm::vec3 horrorTint = glm::vec3(1.0f);  // lono beynabad le eh fel horror
    bool  horrorOnly = false;                // byeban bas fel horror

    // ===== Bybos 3aleek (el mask, el haykal) =====
    int   watchPlayer = 0;          // 0 = la2, 1 = dayman, 2 = fel horror bas
    float watchAngle = 0.0f;        // el zawya delwa2ty (btelef bboto2 na7yet el player)

    // ===== El collision: el player mayed5olsh gowah =====
    bool  solid = true;          // false = nemshy gowah 3ady (masalan el bab elly lazee2 fel 7eta)
    bool  hasBox = false;        // et7asablo box wala la2 (el 7agat elly fo2 el ras malhash box)
    glm::vec2 hitMin = glm::vec2(0.0f);   // el box men fo2 (x, z) bel metr
    glm::vec2 hitMax = glm::vec2(0.0f);

    // ===== El 7ala delwa2ty =====
    bool  active = false;      // el interaction shaghala
    float animTime = 0.0f;     // ba2alha 2ad eh
    bool  fallen = false;      // el ketab we2e3 3al ard w fadel hnak (lel kotob bas)
    float horrorFall = -1.0f;  // fel horror: el ketab bey2a3 lewa7do (-1 = mesh bey2a3)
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

// 7etta 5ashab (cube): bert7at el bab ben el ooda w el garage
// center = nos el cube, size = (3ard, ertefa3, 3om2) bel metr
struct BoxPiece
{
    glm::vec3 center;
    glm::vec3 size;
    int texture;
    glm::vec3 tint;     // n3'ammaq lon el 5ashab shwaya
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
    std::vector<BoxPiece> boxes;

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
    o.watchAngle = rotationY;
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

void addBox(Scene& scene, glm::vec3 center, glm::vec3 size, int texture, glm::vec3 tint)
{
    BoxPiece b;
    b.center = center;
    b.size = size;
    b.texture = texture;
    b.tint = tint;
    scene.boxes.push_back(b);
}

PointLight makePointLight(glm::vec3 position, glm::vec3 color, float intensity,
                          bool flicker, bool showBulb)
{
    PointLight p;
    p.position = position;
    p.color = color;
    p.intensity = intensity;
    p.on = true;
    p.flicker = flicker;
    p.showBulb = showBulb;
    p.swing = false;
    p.blinkInHorror = false;
    p.anchor = position;
    p.swingLength = 0.0f;
    return p;
}

// ==========================================
// Scene 1: beit Casey bel leil (el salon)
// el ooda: x men -6 le 6, z men -5 le 5, el sa2f 3 metr
// fel 7eta el wara feh shebak kebeer
// el TV 3al shmal, el kanaba odamo, el maktaba 3al yemeen, el bab w el shama3a 2odam
// el interactions: el TV, el telephone, el maktaba (el kotob), el korsy el hazaz
// ==========================================
void buildHouse()
{
    Scene& s = g_scenes[SCENE_HOUSE];
    s.name = "SCENE 1: CASEY HOUSE";
    s.boundMin = glm::vec2(-5.6f, -4.6f);
    s.boundMax = glm::vec2(5.6f, 4.6f);
    s.playerStart = glm::vec3(1.0f, 0.0f, 3.2f);
    s.startYaw = -110.0f;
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

    // ===== Bert7et el bab elly beywadeek el garage (x men 2.45 le 3.55, ertefa3 2.1) =====
    // 2 3awameed + 3arda fo2: 3om2hom 22 cm 3ashan ye3'ato 7etet el ooda (z = 5) w 7etet el garage (z = 5.05)
    // masalan el 3amood el shmal: nosso 3and x = 2.45 -> men 2.39 le 2.51 (nosso fel 7eta w nosso bayen)
    glm::vec3 frameColor(0.55f, 0.4f, 0.3f);
    addBox(s, glm::vec3(2.45f, 1.05f, 5.025f), glm::vec3(0.12f, 2.1f, 0.22f), TEX_WOOD, frameColor);
    addBox(s, glm::vec3(3.55f, 1.05f, 5.025f), glm::vec3(0.12f, 2.1f, 0.22f), TEX_WOOD, frameColor);
    addBox(s, glm::vec3(3.0f, 2.16f, 5.025f), glm::vec3(1.22f, 0.12f, 0.22f), TEX_WOOD, frameColor);

    // ===== El TV fo2 el dresser (3al 7eta el shmal) =====
    addObject(s, "DRESSER", "assets/house/side_table_dresser",
              glm::vec3(-5.6f, 0.0f, 0.0f), 90.0f, glm::vec3(0.75f, 0.7f, 0.45f), glm::vec3(0.4f, 0.25f, 0.15f));

    // 2) El TV: el shasha alwan w maktoob "LOOK BEHIND YOU" -> tbos wara -> el mask yetla3 3al shasha -> ynot 3aleek
    SceneObject& tv = addObject(s, "TV", "assets/house/old_tv",
                                glm::vec3(-5.6f, 0.7f, 0.0f), 90.0f, glm::vec3(0.8f, 0.55f, 0.5f),
                                glm::vec3(0.15f, 0.15f, 0.15f));
    makeInteractive(tv, 2.6f, 35.0f, 1.5f, 0.0f, 0.1f);
    tv.sound = "tv_static.wav";
    setInteraction(tv, ANIM_FLASH, glm::vec3(0.0f), 0.0f, glm::vec3(0.0f));
    tv.animDuration = 5.6f;   // nafs TV_TOTAL fel tvscare.h (el 4 marahel kolaha)
    tv.lightIndex = 1;

    // ===== El kanaba bassa 3al TV w el tarabeeza fel nos =====
    addObject(s, "SOFA", "assets/house/old_sofa",
              glm::vec3(-2.0f, 0.0f, 0.0f), -90.0f, glm::vec3(2.0f, 0.95f, 0.9f), glm::vec3(0.5f, 0.12f, 0.12f));
    addObject(s, "COFFEE TABLE", "assets/house/wooden_coffee_table",
              glm::vec3(-3.6f, 0.0f, 0.0f), 0.0f, glm::vec3(0.7f, 0.5f, 0.7f), glm::vec3(0.55f, 0.38f, 0.2f));

    // 3) El telephone 3al tarabeeza: byetrese3 w ye2a7mar (byerenn)
    SceneObject& phone = addObject(s, "PHONE", "assets/house/vintage_telephone",
                                   glm::vec3(-3.6f, 0.5f, 0.15f), 90.0f, glm::vec3(0.28f, 0.13f, 0.15f),
                                   glm::vec3(0.9f, 0.9f, 0.85f));
    makeInteractive(phone, 1.8f, 30.0f, 0.8f, 0.0f, 0.35f);
    phone.sound = "phone.wav";
    setInteraction(phone, ANIM_SHAKE, glm::vec3(1.0f, 0.0f, 0.0f), 0.02f, glm::vec3(0.0f));
    phone.animTint = glm::vec3(1.0f, 0.2f, 0.2f);
    setHorror(phone, ANIM_SHAKE, glm::vec3(1.0f, 0.0f, 0.0f), 0.015f, glm::vec3(0.0f));

    // El lamba el wa2fa gamb el kanaba (point light 0)
    addObject(s, "FLOOR LAMP", "assets/house/floor_lamp",
              glm::vec3(-2.0f, 0.0f, 1.7f), 0.0f, glm::vec3(0.45f, 1.7f, 0.45f), glm::vec3(0.9f, 0.85f, 0.6f));

    // ===== 1) El korsy el hazaz fel rokn gamb el shebak: E -> byehtaz. fel horror byehtaz lewa7do =====
    SceneObject& chair = addObject(s, "ROCKING CHAIR", "assets/house/rocking_chair",
                                   glm::vec3(3.3f, 0.0f, -3.6f), -30.0f, glm::vec3(0.8f, 1.0f, 0.5f),
                                   glm::vec3(0.5f, 0.33f, 0.18f));
    makeInteractive(chair, 2.2f, 35.0f, 2.0f, 90.0f, 0.2f);
    chair.sound = "chair.wav";
    // byehtaz le 2odam w wara (7awalen z 3ashan el model wesho na7yet x)
    setInteraction(chair, ANIM_SWING, glm::vec3(0.0f, 0.0f, 1.0f), 14.0f, glm::vec3(0.0f));
    setHorror(chair, ANIM_SWING, glm::vec3(0.0f, 0.0f, 1.0f), 9.0f, glm::vec3(0.0f));

    // ===== 4) El maktaba (3al 7eta el yemeen): E -> el kotob bto2a3 3al ard =====
    // w lama el interaction ye5las btrga3 makanha 3ala tool
    SceneObject& shelf = addObject(s, "BOOKSHELF", "assets/house/dusty_old_bookshelf_free",
                                   glm::vec3(5.75f, 0.0f, 0.5f), 90.0f, glm::vec3(0.9f, 2.0f, 0.38f),
                                   glm::vec3(0.4f, 0.25f, 0.12f));
    makeInteractive(shelf, 2.4f, 35.0f, 2.8f, 180.0f, -0.1f);   // el model wesho na7yet -z fa el camera 180
    shelf.sound = "books.wav";
    shelf.triggerGroup = 1;
    shelf.animDuration = 4.0f;

    // El kotob: 5 models mo5talefa (mafeesh model mettakarar), 2 kawmat nayma fo2 el maktaba - group 1
    // kol ketab b ma2aso el 7a2y2y (nesbet el model nafsaha 3ashan mayetmaṭṭash)
    // masalan el ketab el gild el kebeer 3om2o 8 cm, w el ba3do fo2o yebda2 men 2.00 + 0.081
    const char* BOOK_FILES[5] = {
        "assets/house/antique_leather_book_big",
        "assets/house/book_-_encyclopedia",
        "assets/house/old_book",
        "assets/house/old_bookk",
        "assets/house/simple_book",
    };
    // { x (b3eed 3an el 7eta), ertefa3, z (3ala tool el maktaba), delay, 3ard, 3om2, tool }
    const float BOOKS[5][7] = {
        { 5.70f, 2.000f, 0.25f, 0.00f, 0.300f, 0.081f, 0.238f },   // kawma 1: el gild el kebeer ta7t
        { 5.70f, 2.081f, 0.27f, 0.08f, 0.207f, 0.041f, 0.280f },   //          el mawsoo3a
        { 5.70f, 2.122f, 0.24f, 0.16f, 0.178f, 0.044f, 0.250f },   //          el ketab el adeem fo2
        { 5.70f, 2.000f, 0.72f, 0.04f, 0.167f, 0.028f, 0.260f },   // kawma 2
        { 5.70f, 2.028f, 0.70f, 0.12f, 0.199f, 0.039f, 0.250f },
    };
    for (int i = 0; i < 5; i++)
    {
        SceneObject& book = addObject(s, "BOOK", BOOK_FILES[i],
                                      glm::vec3(BOOKS[i][0], BOOKS[i][1], BOOKS[i][2]), -90.0f + i * 7.0f,
                                      glm::vec3(BOOKS[i][4], BOOKS[i][5], BOOKS[i][6]), glm::vec3(0.5f, 0.1f, 0.1f));
        book.group = 1;
        book.animType = ANIM_FALL;
        book.animAmount = 0.45f;
        book.animDelay = BOOKS[i][3];
        book.animDuration = shelf.animDuration;
        setHorror(book, ANIM_FALL, glm::vec3(0.0f), 0.45f, glm::vec3(0.0f));
    }

    // ===== El shama3a gamb el bab w el mask 3aleha: fel horror el mask byelef yebos 3aleek =====
    addObject(s, "COAT HANGER", "assets/house/coat_hanger",
              glm::vec3(4.7f, 0.0f, 4.2f), 0.0f, glm::vec3(0.5f, 1.8f, 0.5f), glm::vec3(0.35f, 0.22f, 0.12f));
    SceneObject& mask = addObject(s, "MASK", "assets/house/scream_mask",
                                  glm::vec3(4.55f, 1.4f, 4.05f), 180.0f, glm::vec3(0.2f, 0.34f, 0.12f),
                                  glm::vec3(0.95f, 0.95f, 0.95f));
    mask.watchPlayer = 2;   // bas fel horror (zay el haykal)
    setHorror(mask, ANIM_SHAKE, glm::vec3(1.0f, 0.0f, 0.0f), 0.01f, glm::vec3(0.0f));

    // ===== El nour =====
    s.moon.direction = glm::vec3(0.2f, -0.6f, 1.0f);   // gay men wara el beit (men el shebak)
    s.moon.color = glm::vec3(0.45f, 0.5f, 0.75f);
    s.moon.intensity = 0.75f;

    s.points[0] = makePointLight(glm::vec3(-2.0f, 1.55f, 1.7f), glm::vec3(1.0f, 0.75f, 0.45f), 1.0f, false, false); // el lamba
    s.points[1] = makePointLight(glm::vec3(-5.0f, 1.0f, 0.0f), glm::vec3(0.45f, 0.6f, 1.0f), 0.9f, true, false);    // el TV
    // el sa2f w barra: el nour bas men 3'er cube (mafeesh model lel lamba di wala lel 2amar)
    s.points[2] = makePointLight(glm::vec3(2.5f, 2.8f, 0.5f), glm::vec3(0.9f, 0.85f, 0.7f), 0.5f, false, false);    // el sa2f
    s.points[3] = makePointLight(glm::vec3(2.5f, 2.3f, -6.5f), glm::vec3(1.0f, 0.55f, 0.2f), 0.9f, false, false);   // barra
}

// ==========================================
// Scene 2: el garage (makhba2 el 2atel)
// el ooda: x men -5 le 5, z men -6 le 6, el sa2f 3.2 metr
// el 7eta el 2odam feha bab el garage (lama yetfete7 el share3 byeban)
// ==========================================
void buildGarage()
{
    Scene& s = g_scenes[SCENE_GARAGE];
    s.name = "SCENE 2: THE GARAGE";
    s.boundMin = glm::vec2(-4.6f, -5.6f);
    s.boundMax = glm::vec2(4.6f, 5.6f);
    s.playerStart = glm::vec3(-2.6f, 0.0f, 4.5f);
    s.startYaw = -80.0f;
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
    // El wara (z = -6) feha fat7a lel bab elly gay men el ooda: x men 2.45 le 3.55, ertefa3 2.1
    addWall(s, glm::vec3(-1.225f, 0.0f, -6.0f), 7.55f, 3.2f, 0.0f, TEX_BRICK);
    addWall(s, glm::vec3(4.275f, 0.0f, -6.0f), 1.45f, 3.2f, 0.0f, TEX_BRICK);
    addWall(s, glm::vec3(3.0f, 2.1f, -6.0f), 1.1f, 1.1f, 0.0f, TEX_BRICK);    // fo2 el bab
    addWall(s, glm::vec3(-5.0f, 0.0f, 0.0f), 12.0f, 3.2f, 90.0f, TEX_BRICK);  // shmal
    addWall(s, glm::vec3(5.0f, 0.0f, 0.0f), 12.0f, 3.2f, -90.0f, TEX_BRICK);  // yemeen

    // ===== 1) Bab el garage: yetla3 fo2 (translation) =====
    SceneObject& gdoor = addObject(s, "GARAGE DOOR", "assets/garage/garage_door_527",
                                   glm::vec3(0.0f, 0.0f, 5.95f), 180.0f, glm::vec3(4.6f, 2.6f, 0.15f),
                                   glm::vec3(0.7f, 0.7f, 0.72f));
    makeInteractive(gdoor, 3.0f, 35.0f, 5.0f, 0.0f, 0.2f);
    gdoor.sound = "garage_door.wav";
    setInteraction(gdoor, ANIM_TRANSLATE, glm::vec3(0.0f, 1.0f, 0.0f), 2.4f, glm::vec3(0.0f));
    setHorror(gdoor, ANIM_SLAM, glm::vec3(0.0f, 1.0f, 0.0f), 0.6f, glm::vec3(0.0f));

    // ===== 2) El 3arabeya: el motor (btetrese3) + el fawanees beyrmeshoo (point light 2) =====
    SceneObject& car = addObject(s, "CAR", "assets/garage/abandoned_car_bmw_e30_sedan_13.1_t",
                                 glm::vec3(0.2f, 0.0f, 0.6f), 90.0f, glm::vec3(1.75f, 1.3f, 4.3f),
                                 glm::vec3(0.2f, 0.25f, 0.45f));
    makeInteractive(car, 3.3f, 40.0f, 5.0f, 35.0f, 0.6f);
    car.sound = "car_horn.wav";
    setInteraction(car, ANIM_SHAKE, glm::vec3(0.0f, 1.0f, 0.0f), 0.015f, glm::vec3(0.0f));
    car.lightIndex = 2;
    car.blinkLight = true;
    setHorror(car, ANIM_BOUNCE, glm::vec3(0.0f, 1.0f, 0.0f), 0.08f, glm::vec3(0.0f));
    car.horrorTint = glm::vec3(1.5f, 0.45f, 0.45f);

    // ===== 3) El marwa7a fel sa2f: btlef laffat kamla =====
    SceneObject& fan = addObject(s, "CEILING FAN", "assets/garage/ceiling_fan",
                                 glm::vec3(0.0f, 2.85f, -3.2f), 0.0f, glm::vec3(1.4f, 0.35f, 1.4f),
                                 glm::vec3(0.6f, 0.5f, 0.4f));
    makeInteractive(fan, 2.4f, 45.0f, 1.9f, 0.0f, -1.0f);
    setInteraction(fan, ANIM_SPIN, glm::vec3(0.0f, 1.0f, 0.0f), 4.0f, glm::vec3(0.0f));
    fan.sound = "fan.wav";
    setHorror(fan, ANIM_SPIN, glm::vec3(0.0f, 1.0f, 0.0f), 0.6f, glm::vec3(0.0f));

    // ===== El workbench (3al yemeen) w 3aleh el sekeena w el TV =====
    addObject(s, "WORKBENCH", "assets/garage/workbench_2_t",
              glm::vec3(4.3f, 0.0f, -3.0f), -90.0f, glm::vec3(1.55f, 1.55f, 1.35f), glm::vec3(0.5f, 0.35f, 0.2f));

    // 4) El sekeena: E -> nesheelha (tetla3 w telef w tenzel). fel horror btetrese3 lewa7daha
    SceneObject& knife = addObject(s, "KNIFE", "assets/garage/butcher_knife_blood_1_t",
                                   glm::vec3(4.3f, 1.045f, -2.55f), 0.0f, glm::vec3(0.18f, 0.38f, 0.02f),
                                   glm::vec3(0.8f, 0.8f, 0.8f));
    knife.layX = -90.0f;  // el sekeena wa2fa fel file -> nenayemha mafroda 3al tarabeeza (el nasl lfo2)
    makeInteractive(knife, 1.8f, 35.0f, 0.9f, 0.0f, 0.35f);
    knife.sound = "knife.wav";
    setInteraction(knife, ANIM_LIFT, glm::vec3(0.0f, 1.0f, 0.0f), 0.35f, glm::vec3(0.0f));
    setHorror(knife, ANIM_SHAKE, glm::vec3(0.0f, 0.0f, 1.0f), 0.01f, glm::vec3(0.0f));

    addObject(s, "OLD TV", "assets/garage/black_tv_2_t (1)",
              glm::vec3(4.45f, 0.92f, -3.55f), -90.0f, glm::vec3(0.45f, 0.4f, 0.45f), glm::vec3(0.2f, 0.18f, 0.15f));

    // ===== 5) El haykal fel rokn: E -> byenot 3aleek. fel horror byelef yebos 3aleek =====
    SceneObject& skeleton = addObject(s, "SKELETON", "assets/garage/undead_skeleton_character_10_t",
                                      glm::vec3(-4.2f, 0.0f, -1.5f), 90.0f, glm::vec3(0.8f, 1.8f, 0.6f),
                                      glm::vec3(0.85f, 0.85f, 0.8f));
    makeInteractive(skeleton, 2.4f, 35.0f, 2.2f, 0.0f, 0.0f);
    skeleton.sound = "bones.wav";
    setInteraction(skeleton, ANIM_LUNGE, glm::vec3(0.0f, 0.0f, 1.0f), 1.0f, glm::vec3(0.0f));
    skeleton.animDuration = 2.0f;
    skeleton.watchPlayer = 2;

    // ===== El ba2y =====
    addObject(s, "METAL SHELF", "assets/garage/metal_shelf_2_t",
              glm::vec3(4.48f, 0.0f, 1.8f), -90.0f, glm::vec3(0.6f, 2.0f, 1.0f), glm::vec3(0.35f, 0.35f, 0.4f));   // 3om2o ~1 metr: nosso 0.5 b3eed 3an el 7eta
    SceneObject& fridge = addObject(s, "FRIDGE", "assets/garage/refrigerator_2_t",
                                    glm::vec3(-3.4f, 0.0f, -5.5f), 0.0f, glm::vec3(0.9f, 1.8f, 0.8f),
                                    glm::vec3(0.9f, 0.9f, 0.92f));
    setHorror(fridge, ANIM_SHAKE, glm::vec3(1.0f, 0.0f, 0.0f), 0.02f, glm::vec3(0.0f));   // 7aga gowa 3ayza tetla3
    addObject(s, "TIRES", "assets/garage/old_dirty_stacked_tires_pbr_textures_free_2,5_t",
              glm::vec3(-4.2f, 0.0f, 2.2f), 0.0f, glm::vec3(0.8f, 1.0f, 0.8f), glm::vec3(0.1f, 0.1f, 0.1f));
    addObject(s, "TRASH BIN", "assets/garage/trash_can__garbage_can__1_t",
              glm::vec3(-4.3f, 0.0f, 5.0f), 0.0f, glm::vec3(0.6f, 0.9f, 0.6f), glm::vec3(0.25f, 0.3f, 0.25f));
    addObject(s, "LADDER", "assets/garage/old_wooden_ladder_3_t",
              glm::vec3(1.6f, 0.0f, -5.26f), 0.0f, glm::vec3(0.6f, 2.2f, 0.3f), glm::vec3(0.7f, 0.6f, 0.3f));   // mayla: 3om2-ha ~1.4 metr

    // ===== El nour =====
    s.moon.direction = glm::vec3(-0.2f, -0.8f, -0.6f);
    s.moon.color = glm::vec3(0.4f, 0.45f, 0.7f);
    s.moon.intensity = 0.65f;

    // El lamba el mit3alla2a fel sa2f: fel horror btetmargah w el nour byet7arak ma3aha
    s.points[0] = makePointLight(glm::vec3(0.0f, 2.5f, 1.5f), glm::vec3(1.0f, 0.85f, 0.6f), 1.1f, false, true);
    s.points[0].swing = true;
    s.points[0].anchor = glm::vec3(0.0f, 3.2f, 1.5f);
    s.points[0].swingLength = 0.7f;
    s.points[1] = makePointLight(glm::vec3(3.9f, 1.4f, -3.55f), glm::vec3(0.45f, 0.6f, 1.0f), 0.8f, true, false); // el TV
    s.points[2] = makePointLight(glm::vec3(0.2f, 0.7f, 3.3f), glm::vec3(1.0f, 1.0f, 0.85f), 0.0f, false, false);  // fawanees el 3arabeya
    s.points[2].blinkInHorror = true;
    s.points[3] = makePointLight(glm::vec3(3.0f, 3.0f, 10.0f), glm::vec3(1.0f, 0.55f, 0.2f), 1.0f, false, true); // 3amood el share3
}

// Ndawar 3ala awel file model fel folder (masalan sofa.obj aw scene.gltf)
// 3ashan t7ot el model fel folder bas men 3'er ma t3'ayar el code
std::string findModelFile(const std::string& folder)
{
    const char* prefixes[] = { "", "../", "../../", "../../../", PROJECT_DIR };
    const char* extensions[] = { ".glb", ".gltf", ".fbx", ".obj", ".dae", ".3ds" };

    for (int p = 0; p < 5; p++)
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
// law nafs el folder metkarar (el kotob) nload el model marra wa7da w kolohom yesta3meloh
void loadSceneModels()
{
    std::vector<std::string> loadedFolders;
    std::vector<Model*> loadedModels;

    for (int i = 0; i < SCENE_COUNT; i++)
    {
        for (int j = 0; j < (int)g_scenes[i].objects.size(); j++)
        {
            SceneObject& o = g_scenes[i].objects[j];

            for (int k = 0; k < (int)loadedFolders.size(); k++)
            {
                if (loadedFolders[k] == o.folder)
                    o.model = loadedModels[k];
            }
            if (o.model)
                continue;

            std::string path = findModelFile(o.folder);
            if (path == "")
                std::cout << "No model in " << o.folder << " (drawing a placeholder box)" << std::endl;

            o.model = new Model(path);
            loadedFolders.push_back(o.folder);
            loadedModels.push_back(o.model);
        }
    }
}

// Nezo2 scene kamla b offset (kol 7aga fiha: el objects, el 7itan, el ard, el nour, el 7odood)
// masalan el garage kan men z -6 le 6 -> ba3d (0, 0, 11.05) yeb2a men 5.05 le 17.05 (wara bab el ooda)
void moveScene(Scene& s, glm::vec3 offset)
{
    for (int i = 0; i < (int)s.objects.size(); i++)
        s.objects[i].position += offset;
    for (int i = 0; i < (int)s.walls.size(); i++)
        s.walls[i].base += offset;
    for (int i = 0; i < (int)s.floors.size(); i++)
        s.floors[i].center += offset;
    for (int i = 0; i < (int)s.boxes.size(); i++)
        s.boxes[i].center += offset;
    for (int i = 0; i < NR_POINT_LIGHTS; i++)
    {
        s.points[i].position += offset;
        s.points[i].anchor += offset;
    }

    s.boundMin += glm::vec2(offset.x, offset.z);
    s.boundMax += glm::vec2(offset.x, offset.z);
    s.playerStart += offset;
    s.viewCenter += offset;
}

// El 2 scenes gamb ba3d zay beit kebeer: bab el ooda (x = 3, z = 5) beyfta7 3ala el garage
// el garage byetzo2 le wara el bab: el 7eta el wara bta3to (z = -6) tela2y 7etet el ooda (z = 5)
// (5 cm zyada 3ashan el 7etteen mayerkabosh 3ala ba3d)
const glm::vec3 GARAGE_OFFSET = glm::vec3(0.0f, 0.0f, 11.05f);

void buildScenes()
{
    buildHouse();
    buildGarage();
    moveScene(g_scenes[SCENE_GARAGE], GARAGE_OFFSET);
}

#endif
