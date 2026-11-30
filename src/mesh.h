#pragma once
#include <vector>

#include "glfuncs.h"

// VAO + VBO + EBO. Формат вершины: позиция (3 float), нормаль (3 float)
struct Mesh {
    GLuint vao = 0, vbo = 0, ebo = 0;
    GLsizei indexCount = 0;

    void upload(const std::vector<float>& verts, const std::vector<unsigned>& indices);
    void draw() const;
    void release();
};

Mesh makeCube();                         // куб 1x1x1 с центром в нуле
Mesh makeSphere(int slices, int stacks); // сфера радиуса 0.5
