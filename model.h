#ifndef MODEL_H
#define MODEL_H

// ==========================================
// El Model (zay learnopengl Model-Loading/Model)
// beykalem Assimp: ye2ra el file (.obj / .fbx / .gltf / .glb), yemshy 3ala kol el meshes,
// y7awel kol wa7da le Vertex bta3na w ye3mel Mesh, w y-load el textures (marra wa7da bas lel sora)
// zeyada 3al lab:
//  - el box (boxMin / boxMax): 3ashan nkabar kol model le ertefa3 bel metr (kol model gay b 7agm mo5talef)
//  - el textures el embedded (fel .fbx / .glb el sowar momken tkoon gowa el file nafso)
// ==========================================

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "stb_image.h"
#include "mesh.h"
#include "shader.h"

#include <string>
#include <vector>
#include <iostream>

// Nefta7 sora (png / jpg) w n7otaha 3al GPU (nafs el texture recap fel lab 5)
inline unsigned int textureFromData(unsigned char* data, int width, int height, int nrComponents)
{
    GLenum format = GL_RGB;
    if (nrComponents == 1)
        format = GL_RED;
    else if (nrComponents == 3)
        format = GL_RGB;
    else if (nrComponents == 4)
        format = GL_RGBA;

    unsigned int textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    return textureID;
}

// Texture men file (law mesh mawgood nraga3 0)
// dayman neTlob 4 channels (RGBA): sowar ba3d el models feha channel wa7da aw 2 (masalan ramady + shafafeya)
// w lw sebnaha zay ma heya el GPU momken ye2ra ba3d el sora w el game ye2fel
inline unsigned int textureFromFile(const std::string& fullPath)
{
    int width, height, nrComponents;
    unsigned char* data = stbi_load(fullPath.c_str(), &width, &height, &nrComponents, 4);
    if (!data)
        return 0;

    unsigned int id = textureFromData(data, width, height, 4);
    stbi_image_free(data);
    return id;
}

class Model
{
public:
    std::vector<Texture> textures_loaded;   // el textures elly etloadet 5alas (3ashan mankararsh)
    std::vector<Mesh>    meshes;
    std::string directory;

    glm::vec3 boxMin = glm::vec3(1e9f);     // a2al no2ta fel model kolo
    glm::vec3 boxMax = glm::vec3(-1e9f);    // akbar no2ta
    bool loaded = false;                    // false = el file mesh mawgood (hanersem placeholder makano)

    Model()
    {
    }

    // skipName: law fe 7etta esmaha feh el kelma di mantersemhash (masalan el ard elly gaya ma3 el player)
    Model(const std::string& path, const std::string& skipName = "")
    {
        this->skipName = skipName;
        loadModel(path);
    }

    void Draw(Shader& shader)
    {
        for (unsigned int i = 0; i < meshes.size(); i++)
            meshes[i].Draw(shader);
    }

private:
    const aiScene* scene = nullptr;
    std::string skipName;

    void loadModel(const std::string& path)
    {
        if (path == "")
            return;

        Assimp::Importer importer;
        // Triangulate: kol 7aga triangles | GenSmoothNormals: law mafeesh normals ye3melha
        // FlipUVs: el sowar ma2loba | PreTransformVertices: y7ot kol mesh fe makano el sa7 (mohem lel .fbx)
        scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_GenSmoothNormals |
                                        aiProcess_FlipUVs | aiProcess_PreTransformVertices |
                                        aiProcess_JoinIdenticalVertices);

        if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
        {
            std::cerr << "ASSIMP error: " << importer.GetErrorString() << std::endl;
            return;
        }

        size_t slash = path.find_last_of("/\\");
        directory = (slash == std::string::npos) ? "." : path.substr(0, slash);

        processNode(scene->mRootNode);
        loaded = !meshes.empty();

        std::cout << "Loaded " << path << " (" << meshes.size() << " meshes, "
                  << textures_loaded.size() << " textures)" << std::endl;
    }

    // Nemshy 3al node tree: kol node feha meshes, w leha 3eyal
    void processNode(aiNode* node)
    {
        for (unsigned int i = 0; i < node->mNumMeshes; i++)
        {
            aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
            if (skipName != "" && std::string(mesh->mName.C_Str()).find(skipName) != std::string::npos)
                continue;
            meshes.push_back(processMesh(mesh));
        }

        for (unsigned int i = 0; i < node->mNumChildren; i++)
            processNode(node->mChildren[i]);
    }

    Mesh processMesh(aiMesh* mesh)
    {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        std::vector<Texture> textures;

        for (unsigned int i = 0; i < mesh->mNumVertices; i++)
        {
            Vertex vertex;
            vertex.Position = glm::vec3(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z);

            if (mesh->HasNormals())
                vertex.Normal = glm::vec3(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);
            else
                vertex.Normal = glm::vec3(0.0f, 1.0f, 0.0f);

            if (mesh->mTextureCoords[0])
                vertex.TexCoords = glm::vec2(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y);
            else
                vertex.TexCoords = glm::vec2(0.0f, 0.0f);

            // Nkabar el box
            boxMin = glm::min(boxMin, vertex.Position);
            boxMax = glm::max(boxMax, vertex.Position);

            vertices.push_back(vertex);
        }

        // Mesh malhash texture coordinates (masalan 7etta fel bab): ne3mel UV men el makan nafso
        // u = (x + z), v = y, ma2soomeen 3ala 7agm el mesh -> el sora tetfered 3aleh marra
        // masalan no2ta fel nos -> (0.5, 0.5)
        if (!mesh->mTextureCoords[0] && !vertices.empty())
        {
            glm::vec3 lo(1e9f), hi(-1e9f);
            for (unsigned int k = 0; k < vertices.size(); k++)
            {
                lo = glm::min(lo, vertices[k].Position);
                hi = glm::max(hi, vertices[k].Position);
            }
            glm::vec3 size = glm::max(hi - lo, glm::vec3(0.0001f));
            for (unsigned int k = 0; k < vertices.size(); k++)
            {
                glm::vec3 p = (vertices[k].Position - lo) / size;
                vertices[k].TexCoords = glm::vec2(p.x + p.z, p.y);
            }
        }

        for (unsigned int i = 0; i < mesh->mNumFaces; i++)
        {
            aiFace face = mesh->mFaces[i];
            for (unsigned int j = 0; j < face.mNumIndices; j++)
                indices.push_back(face.mIndices[j]);
        }

        aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];

        // El diffuse (lon el sora). Fel gltf esmo BASE_COLOR
        std::vector<Texture> diffuseMaps = loadMaterialTextures(material, aiTextureType_DIFFUSE, "texture_diffuse");
        if (diffuseMaps.empty())
            diffuseMaps = loadMaterialTextures(material, aiTextureType_BASE_COLOR, "texture_diffuse");
        textures.insert(textures.end(), diffuseMaps.begin(), diffuseMaps.end());

        std::vector<Texture> specularMaps = loadMaterialTextures(material, aiTextureType_SPECULAR, "texture_specular");
        textures.insert(textures.end(), specularMaps.begin(), specularMaps.end());

        // Lon el material (law mafeesh texture nesta3melo)
        aiColor4D kd(0.8f, 0.8f, 0.8f, 1.0f);
        aiGetMaterialColor(material, AI_MATKEY_COLOR_DIFFUSE, &kd);
        glm::vec3 color(kd.r, kd.g, kd.b);

        return Mesh(vertices, indices, textures, color);
    }

    std::vector<Texture> loadMaterialTextures(aiMaterial* mat, aiTextureType type, const std::string& typeName)
    {
        std::vector<Texture> textures;

        for (unsigned int i = 0; i < mat->GetTextureCount(type); i++)
        {
            aiString str;
            mat->GetTexture(type, i, &str);
            std::string name = str.C_Str();

            // Etloadet abl keda? nesta3melha tany
            bool skip = false;
            for (unsigned int j = 0; j < textures_loaded.size(); j++)
            {
                if (textures_loaded[j].path == name)
                {
                    textures.push_back(textures_loaded[j]);
                    skip = true;
                    break;
                }
            }
            if (skip)
                continue;

            Texture texture;
            texture.id = loadTexture(name);
            texture.type = typeName;
            texture.path = name;

            if (texture.id == 0)
            {
                std::cerr << "Could not load texture " << name << " (in " << directory << ")" << std::endl;
                continue;
            }

            textures.push_back(texture);
            textures_loaded.push_back(texture);
        }

        return textures;
    }

    // Ndawar 3al sora: gowa el file nafso (embedded) -> fel folder -> esm el file bas fel folder
    // (sa3at el .mtl feh path kamel men gehaz el artist zay C:\Users\...\wood.png)
    unsigned int loadTexture(const std::string& name)
    {
        const aiTexture* embedded = scene->GetEmbeddedTexture(name.c_str());
        if (embedded)
        {
            int width, height, nrComponents;
            unsigned char* data = nullptr;

            if (embedded->mHeight == 0)   // sora compressed (png/jpg) gowa el file
                data = stbi_load_from_memory((unsigned char*)embedded->pcData, embedded->mWidth,
                                             &width, &height, &nrComponents, 4);
            else                          // pixels 3adeya (BGRA)
                data = stbi_load_from_memory((unsigned char*)embedded->pcData,
                                             embedded->mWidth * embedded->mHeight * 4,
                                             &width, &height, &nrComponents, 4);

            if (!data)
                return 0;

            unsigned int id = textureFromData(data, width, height, 4);
            stbi_image_free(data);
            return id;
        }

        unsigned int id = textureFromFile(directory + "/" + name);
        if (id != 0)
            return id;

        size_t slash = name.find_last_of("/\\");
        std::string fileOnly = (slash == std::string::npos) ? name : name.substr(slash + 1);

        id = textureFromFile(directory + "/" + fileOnly);
        if (id != 0)
            return id;

        return textureFromFile(directory + "/textures/" + fileOnly);
    }
};

#endif
