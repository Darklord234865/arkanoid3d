#include "mesh.h"
#include "mathlib.h"

void Mesh::upload(const std::vector<float>& verts, const std::vector<unsigned>& indices)
{
    indexCount = (GLsizei)indices.size();

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(float), verts.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned), indices.data(), GL_STATIC_DRAW);

    const GLsizei stride = 6 * sizeof(float);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void Mesh::draw() const
{
    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, nullptr);
}

void Mesh::release()
{
    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &ebo);
    glDeleteVertexArrays(1, &vao);
    vao = vbo = ebo = 0;
}

Mesh makeCube()
{
    // у каждой грани свои 4 вершины, иначе нормали усреднятся и куб станет "мыльным"
    const float faces[6][3] = {
        { 1, 0, 0}, {-1, 0, 0},
        { 0, 1, 0}, { 0,-1, 0},
        { 0, 0, 1}, { 0, 0,-1},
    };

    std::vector<float> v;
    std::vector<unsigned> idx;

    for (int f = 0; f < 6; f++) {
        vec3 n(faces[f][0], faces[f][1], faces[f][2]);
        // два вектора, лежащих в плоскости грани
        vec3 a = (std::fabs(n.z) > 0.5f) ? vec3(1, 0, 0) : vec3(0, 0, 1);
        vec3 b = cross(n, a);

        vec3 corners[4] = {
            n * 0.5f - a * 0.5f - b * 0.5f,
            n * 0.5f + a * 0.5f - b * 0.5f,
            n * 0.5f + a * 0.5f + b * 0.5f,
            n * 0.5f - a * 0.5f + b * 0.5f,
        };

        unsigned base = (unsigned)(v.size() / 6);
        for (const vec3& c : corners) {
            v.insert(v.end(), {c.x, c.y, c.z, n.x, n.y, n.z});
        }

        // порядок обхода против часовой, если смотреть снаружи
        if (dot(cross(corners[1] - corners[0], corners[2] - corners[0]), n) > 0)
            idx.insert(idx.end(), {base, base + 1, base + 2, base, base + 2, base + 3});
        else
            idx.insert(idx.end(), {base, base + 2, base + 1, base, base + 3, base + 2});
    }

    Mesh m;
    m.upload(v, idx);
    return m;
}

Mesh makeSphere(int slices, int stacks)
{
    std::vector<float> v;
    std::vector<unsigned> idx;

    for (int i = 0; i <= stacks; i++) {
        float phi = PI * i / stacks;  // от северного полюса к южному
        for (int j = 0; j <= slices; j++) {
            float theta = 2 * PI * j / slices;
            vec3 n(std::sin(phi) * std::cos(theta),
                   std::sin(phi) * std::sin(theta),
                   std::cos(phi));
            vec3 p = n * 0.5f;
            v.insert(v.end(), {p.x, p.y, p.z, n.x, n.y, n.z});
        }
    }

    for (int i = 0; i < stacks; i++) {
        for (int j = 0; j < slices; j++) {
            unsigned a = i * (slices + 1) + j;
            unsigned b = a + slices + 1;
            idx.insert(idx.end(), {a, b, a + 1, a + 1, b, b + 1});
        }
    }

    Mesh m;
    m.upload(v, idx);
    return m;
}
