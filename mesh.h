#ifndef MESH_H
#define MESH_H

// ==========================================
// El Mesh (zay learnopengl Model-Loading/Mesh)
// 7etta wa7da men el model: el vertices bta3etha + el indices + el textures
// w kol mesh leha VAO/VBO/EBO bta3ha
// masalan el kanaba momken tkoon 3 meshes: el 2a3da, el masnad, el regleen
// ==========================================

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <string>
#include <vector>
#include <cstddef>

#include "shader.h"

// Kol vertex: makano + el normal (lel lighting) + el texture coordinates
struct Vertex
{
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;
};

// Texture: el id 3al GPU + no3ha (diffuse aw specular) + el path (3ashan manloadhash marteen)
struct Texture
{
    unsigned int id;
    std::string type;
    std::string path;
};

class Mesh
{
public:
    std::vector<Vertex>       vertices;
    std::vector<unsigned int> indices;
    std::vector<Texture>      textures;
    glm::vec3 color;   // lon el material law mafeesh texture (Kd fel .mtl)
    unsigned int VAO;

    Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices,
         std::vector<Texture> textures, glm::vec3 color)
    {
        this->vertices = vertices;
        this->indices = indices;
        this->textures = textures;
        this->color = color;

        setupMesh();
    }

    // Nerbot el textures w nersem
    // el diffuse 3ala unit 0 w el specular 3ala unit 1 (zay lab 5: material.diffuse / material.specular)
    void Draw(Shader& shader)
    {
        bool hasDiffuse = false;
        bool hasSpecular = false;

        for (unsigned int i = 0; i < textures.size(); i++)
        {
            if (textures[i].type == "texture_diffuse" && !hasDiffuse)
            {
                glActiveTexture(GL_TEXTURE0);
                glBindTexture(GL_TEXTURE_2D, textures[i].id);
                hasDiffuse = true;
            }
            else if (textures[i].type == "texture_specular" && !hasSpecular)
            {
                glActiveTexture(GL_TEXTURE1);
                glBindTexture(GL_TEXTURE_2D, textures[i].id);
                hasSpecular = true;
            }
        }

        shader.setInt("material.diffuse", 0);
        shader.setInt("material.specular", 1);
        shader.setBool("material.hasDiffuse", hasDiffuse);
        shader.setBool("material.hasSpecular", hasSpecular);
        shader.setVec3("material.color", color);

        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, (GLsizei)indices.size(), GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);

        glActiveTexture(GL_TEXTURE0);
    }

private:
    unsigned int VBO, EBO;

    // Nafs el lab: VAO + VBO + EBO, w 3 attributes (0 position, 1 normal, 2 texcoords)
    void setupMesh()
    {
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        glGenBuffers(1, &EBO);

        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), &vertices[0], GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices[0], GL_STATIC_DRAW);

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);

        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Normal));

        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, TexCoords));

        glBindVertexArray(0);
    }
};

#endif
