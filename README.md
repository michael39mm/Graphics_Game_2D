# Scream 3D (DMET 502, Project 2)

The player walks through two scenes from the movie Scream: **Casey's house** and **the party garage**.
Ghostface shows up when horror mode is on.

## Building it (VS Code + CMake)
1. Open this folder in VS Code (CMake Tools extension).
2. `Ctrl+Shift+P` → **CMake: Select Configure Preset** → **MSVC x64 (Ninja, Release)**.
   (Or choose a GCC kit if you don't have the Visual Studio Build Tools.)
3. Click **Build**. The first build downloads GLFW, GLM and Assimp from GitHub, so it takes 5–10 minutes.
4. Click ▷, or run `build-msvc/Scream3D.exe`.

## Setting it up in the lab template (Visual Studio)
1. Copy all the `.h` and `.cpp` files, plus the `shaders/` and `assets/` folders, into the lab template project.
   Use **our** `shader.h`, `mesh.h` and `model.h` in place of the template's versions.
2. Add the `.h` files to the project in Solution Explorer.
3. **C++17 is required** (for `std::filesystem`):
   Project → Properties → C/C++ → Language → C++ Language Standard → **ISO C++17**.
4. Keep Assimp, GLFW, GLAD and GLM linked the same way the model loading lab does.
5. If the template already defines `STB_IMAGE_IMPLEMENTATION` somewhere (for example in `stb_image.cpp`),
   delete the 3 stb lines at the top of `main.cpp`.

## Adding a model
Put the files in the object's folder, e.g. `assets/house/sofa/`. Use `.obj` + `.mtl` + textures, or `.fbx` / `.gltf` / `.glb`.
The game loads the first model file it finds in the folder. You don't need to change any code.
- Every model is scaled automatically to its height in meters (`size.y` in `scene.h`), and its bottom is placed on the floor.
- If the model faces the wrong way, change `rotationY` in `scene.h`.
- If a folder is empty, the game draws a checkered box in its place.
- Floor and wall textures are optional: `assets/textures/wood_floor.jpg`, `wallpaper`, `concrete`, `brick`, `grass`, `asphalt`.

## Controls
| Key | Action |
|---|---|
| W / A / S / D | move (Shift = faster) |
| Arrows (or hold the right mouse button) | look around |
| E | interact (only when you are close enough and facing the object) |
| 1 / 2 / 3 | Top / Front / Side view (press the same key again to go back) |
| 4 or P | Perspective: toggle 1st ↔ 3rd person |
| 5 / F1, 6 / F2 | Scene 1 (house) / Scene 2 (garage) |
| H | horror mode |
| L / M / K | lamp on/off / moon brightness / flashlight |
| R | reset the player |
| Esc | quit |

You can also click the 4 buttons on screen with the mouse.

## The files
| File | What's in it |
|---|---|
| `main.cpp` | the window, the callbacks, the game loop |
| `globals.h` | the shared variables (`g_...`) |
| `shader.h`, `mesh.h`, `model.h` | loading the shaders and models (Assimp), as in the labs |
| `textures.h`, `shapes.h` | the floor and wall textures; the cube, wall and floor shapes |
| `scene.h` | **the two scenes**: every object's position, size and interaction, plus the lights |
| `interaction.h` | E: distance + angle + camera + motion |
| `lights.h` | directional + 4 point lights + spotlight (lab 5) |
| `camera.h` | the player + 1st/3rd person + the 4 views + the boundaries |
| `horror.h` | horror mode |
| `hud.h` | the buttons and on-screen text |
| `render.h` | drawing everything |
| `shaders/` | lighting (lab 5), lamp, hud |

## The interactions (4 in each scene, each with its own range, angle and camera)
| Scene | Object | Motion |
|---|---|---|
| House | Front door | rotation around the hinge |
| House | Phone | shake + turns red |
| House | Floor lamp | swing + point light turns on |
| House | Popcorn pot | scaling |
| Garage | Garage door | translation up |
| Garage | Car | shake + turns red + headlights |
| Garage | Ceiling fan | full spins |
| Garage | Ghostface costume | pendulum swing |
