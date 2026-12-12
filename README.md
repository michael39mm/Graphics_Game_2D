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
| 5 / F1, 6 / F2 | Jump to scene 1 (house) / scene 2 (garage) at any time |
| Walk through the front door | Also goes between the house and the garage (they are one building) |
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
| `tvscare.h` | the TV jump scare (screen colors, text, the mask rushing at you) |
| `render.h` | drawing everything |
| `shaders/` | lighting (lab 5), lamp, hud |

## The interactions (press E when you are close enough and facing the object)
| Scene | Object | What happens | Motion |
|---|---|---|---|
| House | TV | the screen slowly changes colors and says LOOK BEHIND YOU, the camera turns around (nothing there), turns back, and the Scream mask rushes out of the screen at your face; then the TV is back to normal | color + light + camera turn + translation |
| House | Phone | rings: vibrates and turns red | shake + color |
| House | Bookshelf | the books on top fall to the floor one after another; when the interaction ends they are back on the shelf | fall (group) |
| House | Rocking chair | rocks forward and backward | swing |
| Garage | Knife | you "pick it up": it lifts, turns to show the blade, then goes back | lift + rotation |
| Garage | Garage door | goes up (the street shows) and comes down | translation |
| Garage | Car | the engine starts (shakes) and the headlights blink | shake + light |
| Garage | Ceiling fan | spins full turns | spin |
| Garage | Skeleton | lunges at you, then goes back | fast translation |

## Horror mode (H)
- **House:** the mask on the coat hanger turns to watch you and shakes, someone bangs on the front door,
  the books fall by themselves when you look at the shelf, the rocking chair rocks, the phone vibrates, the lights flicker red.
- **Garage:** the ceiling bulb swings and its light moves with it, the car bounces with its lights blinking red,
  the garage door creeps up and slams down, the fridge shakes, the knife rattles, the skeleton turns to watch you,
  the fan spins.
- Both: the camera shakes and the fog gets thicker.


## Models
Every model's folder is set in `scene.h` (`buildHouse` / `buildGarage`). Textures were shrunk to 1024 px
so the game loads fast. Unused folders: `kitchen_knife_1_t`, `low_poly_butcher_knife_1_t`, `barbershop_roll_up_door`,
`old_table_1_t`, `table_3_t`, `white_retro_computer_2.5_t` (safe to delete).

## Sounds (bonus)

miniaudio (`miniaudio.h`, one header like stb_image) plays the files in `assets/sounds`.
To change a sound, replace the file with a new one with the same name.

| Sound | When |
|---|---|
| ambient.wav | always, looping, quiet |
| heartbeat.wav | looping while horror mode is on |
| horror_start.mp3 | when horror mode starts (if it is missing, door_knock.wav plays instead) |
| door_knock.wav | when horror mode starts, if horror_start.mp3 is missing |
| tv_static.wav | TV interaction |
| mask_scream.wav | the TV mask rushes at you (4.4 s) |
| phone.wav | phone |
| chair.wav | rocking chair |
| books.wav | bookshelf |
| garage_door.wav | garage door |
| car_horn.wav | car |
| knife.wav | knife |
| bones.wav | skeleton |
| fan.wav | ceiling fan |
