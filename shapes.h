#ifndef SHAPES_H
#define SHAPES_H

// ==========================================
// El ashkal el basita elly bena3melha bel code (zay createMesh fel lab 4)
// bas kol vertex 8 floats badal 6: position (3) + normal (3) + texcoords (2)
// - el cube: lel placeholders w lel lamba el soghayara (zay lab 5)
// - el wall: lo7 wa2ef lel 7itan
// - el floor: lo7 nayem lel ard
// ==========================================

#include "globals.h"

struct Shape
{
    GLuint  vao = 0;
    GLuint  vbo = 0;
    GLsizei vertexCount = 0;
};

// Cube men -0.5 le 0.5 (6 wesh, kol wesh 2 triangles, w kol wesh leh normal bara)
const float CUBE_VERTICES[] = {
    // positions           // normals            // texcoords
    // Back (-Z)
    -0.5f, -0.5f, -0.5f,   0.0f,  0.0f, -1.0f,   0.0f, 0.0f,
     0.5f,  0.5f, -0.5f,   0.0f,  0.0f, -1.0f,   1.0f, 1.0f,
     0.5f, -0.5f, -0.5f,   0.0f,  0.0f, -1.0f,   1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,   0.0f,  0.0f, -1.0f,   1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,   0.0f,  0.0f, -1.0f,   0.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,   0.0f,  0.0f, -1.0f,   0.0f, 1.0f,
    // Front (+Z)
    -0.5f, -0.5f,  0.5f,   0.0f,  0.0f,  1.0f,   0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,   0.0f,  0.0f,  1.0f,   1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,   0.0f,  0.0f,  1.0f,   1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,   0.0f,  0.0f,  1.0f,   1.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,   0.0f,  0.0f,  1.0f,   0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,   0.0f,  0.0f,  1.0f,   0.0f, 0.0f,
    // Left (-X)
    -0.5f,  0.5f,  0.5f,  -1.0f,  0.0f,  0.0f,   1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,  -1.0f,  0.0f,  0.0f,   0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  -1.0f,  0.0f,  0.0f,   0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f,  -1.0f,  0.0f,  0.0f,   0.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,  -1.0f,  0.0f,  0.0f,   1.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,  -1.0f,  0.0f,  0.0f,   1.0f, 1.0f,
    // Right (+X)
     0.5f,  0.5f,  0.5f,   1.0f,  0.0f,  0.0f,   0.0f, 1.0f,
     0.5f, -0.5f, -0.5f,   1.0f,  0.0f,  0.0f,   1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,   1.0f,  0.0f,  0.0f,   1.0f, 1.0f,
     0.5f, -0.5f, -0.5f,   1.0f,  0.0f,  0.0f,   1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,   1.0f,  0.0f,  0.0f,   0.0f, 1.0f,
     0.5f, -0.5f,  0.5f,   1.0f,  0.0f,  0.0f,   0.0f, 0.0f,
    // Bottom (-Y)
    -0.5f, -0.5f, -0.5f,   0.0f, -1.0f,  0.0f,   0.0f, 1.0f,
     0.5f, -0.5f, -0.5f,   0.0f, -1.0f,  0.0f,   1.0f, 1.0f,
     0.5f, -0.5f,  0.5f,   0.0f, -1.0f,  0.0f,   1.0f, 0.0f,
     0.5f, -0.5f,  0.5f,   0.0f, -1.0f,  0.0f,   1.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,   0.0f, -1.0f,  0.0f,   0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f,   0.0f, -1.0f,  0.0f,   0.0f, 1.0f,
    // Top (+Y)
    -0.5f,  0.5f, -0.5f,   0.0f,  1.0f,  0.0f,   0.0f, 1.0f,
     0.5f,  0.5f,  0.5f,   0.0f,  1.0f,  0.0f,   1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,   0.0f,  1.0f,  0.0f,   1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,   0.0f,  1.0f,  0.0f,   1.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,   0.0f,  1.0f,  0.0f,   0.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,   0.0f,  1.0f,  0.0f,   0.0f, 0.0f,
};

// Lo7 wa2ef (7eta): x men -0.5 le 0.5, y men 0 le 1, bayes na7yet +z
// (el wesh bta3o bas elly byetrsem - el dahr byetshal bel culling)
const float WALL_VERTICES[] = {
    -0.5f, 0.0f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,
     0.5f, 0.0f, 0.0f,   0.0f, 0.0f, 1.0f,   1.0f, 0.0f,
     0.5f, 1.0f, 0.0f,   0.0f, 0.0f, 1.0f,   1.0f, 1.0f,
     0.5f, 1.0f, 0.0f,   0.0f, 0.0f, 1.0f,   1.0f, 1.0f,
    -0.5f, 1.0f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 1.0f,
    -0.5f, 0.0f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,
};

// Lo7 nayem (ard): x w z men -0.5 le 0.5, bayes fo2 (+y)
const float FLOOR_VERTICES[] = {
    -0.5f, 0.0f,  0.5f,   0.0f, 1.0f, 0.0f,   0.0f, 0.0f,
     0.5f, 0.0f,  0.5f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,
     0.5f, 0.0f, -0.5f,   0.0f, 1.0f, 0.0f,   1.0f, 1.0f,
     0.5f, 0.0f, -0.5f,   0.0f, 1.0f, 0.0f,   1.0f, 1.0f,
    -0.5f, 0.0f, -0.5f,   0.0f, 1.0f, 0.0f,   0.0f, 1.0f,
    -0.5f, 0.0f,  0.5f,   0.0f, 1.0f, 0.0f,   0.0f, 0.0f,
};

Shape g_cube;
Shape g_wallShape;
Shape g_floorShape;

// Nafs createMesh bta3 el lab 4 bas 3 attributes
Shape createShape(const float* data, size_t sizeInBytes)
{
    Shape shape;
    shape.vertexCount = (GLsizei)(sizeInBytes / (8 * sizeof(float)));

    glGenVertexArrays(1, &shape.vao);
    glGenBuffers(1, &shape.vbo);

    glBindVertexArray(shape.vao);
    glBindBuffer(GL_ARRAY_BUFFER, shape.vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeInBytes, data, GL_STATIC_DRAW);

    // 0 = position, 1 = normal, 2 = texcoords
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    return shape;
}

void createShapes()
{
    g_cube = createShape(CUBE_VERTICES, sizeof(CUBE_VERTICES));
    g_wallShape = createShape(WALL_VERTICES, sizeof(WALL_VERTICES));
    g_floorShape = createShape(FLOOR_VERTICES, sizeof(FLOOR_VERTICES));
}

// Nersem shakl b texture (el lighting shader lazem yeb2a shaghal)
// uvScale: el sora tetkarar kam marra (masalan ard 10 metr -> 5 marrat)
void drawShape(const Shape& shape, Shader& shader, const glm::mat4& model, GLuint texture,
               glm::vec2 uvScale, glm::vec3 tint)
{
    shader.setMat4("model", model);
    shader.setVec2("u_UVScale", uvScale);
    shader.setVec3("u_Tint", tint);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);
    shader.setInt("material.diffuse", 0);
    shader.setBool("material.hasDiffuse", true);
    shader.setBool("material.hasSpecular", false);
    shader.setVec3("material.color", glm::vec3(1.0f));

    glBindVertexArray(shape.vao);
    glDrawArrays(GL_TRIANGLES, 0, shape.vertexCount);
    glBindVertexArray(0);
}

void destroyShape(Shape& shape)
{
    glDeleteVertexArrays(1, &shape.vao);
    glDeleteBuffers(1, &shape.vbo);
}

#endif
