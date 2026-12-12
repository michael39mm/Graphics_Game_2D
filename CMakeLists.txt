cmake_minimum_required(VERSION 3.16)
project(Scream3D C CXX)

# C++17 (3ashan std::filesystem)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# El libraries btetnezel men GitHub awel marra bas (el build el awel by5od 5-10 de2aye2)
include(FetchContent)
set(FETCHCONTENT_QUIET OFF)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

# ===== GLFW =====
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "" FORCE)
FetchContent_Declare(glfw URL https://github.com/glfw/glfw/releases/download/3.4/glfw-3.4.zip)

# ===== GLM =====
FetchContent_Declare(glm URL https://github.com/g-truc/glm/archive/refs/tags/1.0.1.zip)

# ===== Assimp (bas el formats elly m7tageenha 3ashan el build yeb2a asra3) =====
set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ASSIMP_TOOLS OFF CACHE BOOL "" FORCE)
set(ASSIMP_INSTALL OFF CACHE BOOL "" FORCE)
set(ASSIMP_NO_EXPORT ON CACHE BOOL "" FORCE)
set(ASSIMP_WARNINGS_AS_ERRORS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ZLIB ON CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_DRACO OFF CACHE BOOL "" FORCE)
set(ASSIMP_INJECT_DEBUG_POSTFIX OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ALL_IMPORTERS_BY_DEFAULT OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_OBJ_IMPORTER ON CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_FBX_IMPORTER ON CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_GLTF_IMPORTER ON CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_COLLADA_IMPORTER ON CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_3DS_IMPORTER ON CACHE BOOL "" FORCE)
FetchContent_Declare(assimp URL https://github.com/assimp/assimp/archive/refs/tags/v6.0.2.zip)

FetchContent_MakeAvailable(glfw glm assimp)

# MinGW: el files el kbeera fel assimp m7taga big-obj
if(MINGW)
    target_compile_options(assimp PRIVATE -Wa,-mbig-obj)
endif()

find_package(OpenGL REQUIRED)

add_executable(Scream3D
    main.cpp
    external/glad/src/glad.c
)

target_include_directories(Scream3D PRIVATE external/glad/include ${CMAKE_SOURCE_DIR})

# Makan el project (3ashan el game yela2y shaders/ w assets/ men ay folder yeshta3'al meno)
target_compile_definitions(Scream3D PRIVATE PROJECT_DIR="${CMAKE_SOURCE_DIR}/")
target_link_libraries(Scream3D PRIVATE glfw glm::glm assimp OpenGL::GL)

# main.cpp kebeer (stb_image + miniaudio gowah) -> Visual Studio me7tag /bigobj
if(MSVC)
    target_compile_options(Scream3D PRIVATE /bigobj)
endif()

# miniaudio 3ala Linux me7tag pthread w dl
if(UNIX)
    target_link_libraries(Scream3D PRIVATE pthread dl m)
endif()

# 3ashan el .exe yeshta3'al men 3'er ma ydawar 3ala dlls bta3et el compiler
if(MINGW)
    target_link_options(Scream3D PRIVATE -static-libgcc -static-libstdc++ -static)
endif()
