#pragma once
// Минимум линейной алгебры, который нужен для сцены.
// Матрицы хранятся по столбцам (column-major), как ожидает OpenGL.

#include <cmath>

const float PI = 3.14159265f;

struct vec3 {
    float x = 0, y = 0, z = 0;

    vec3() = default;
    vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    vec3 operator+(const vec3& v) const { return vec3(x + v.x, y + v.y, z + v.z); }
    vec3 operator-(const vec3& v) const { return vec3(x - v.x, y - v.y, z - v.z); }
    vec3 operator*(float k) const { return vec3(x * k, y * k, z * k); }
    vec3& operator+=(const vec3& v) { x += v.x; y += v.y; z += v.z; return *this; }
};

inline float dot(const vec3& a, const vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float length(const vec3& v) { return std::sqrt(dot(v, v)); }

inline vec3 cross(const vec3& a, const vec3& b)
{
    return vec3(a.y * b.z - a.z * b.y,
                a.z * b.x - a.x * b.z,
                a.x * b.y - a.y * b.x);
}

inline vec3 normalize(const vec3& v)
{
    float len = length(v);
    if (len < 1e-6f)
        return v;
    return v * (1.0f / len);
}

struct mat4 {
    float m[16];

    mat4()
    {
        for (int i = 0; i < 16; i++)
            m[i] = (i % 5 == 0) ? 1.0f : 0.0f;  // единичная
    }

    float& at(int row, int col) { return m[col * 4 + row]; }
    float at(int row, int col) const { return m[col * 4 + row]; }

    mat4 operator*(const mat4& b) const
    {
        mat4 r;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) {
                float s = 0;
                for (int k = 0; k < 4; k++)
                    s += at(i, k) * b.at(k, j);
                r.at(i, j) = s;
            }
        return r;
    }
};

inline mat4 translate(const vec3& t)
{
    mat4 r;
    r.at(0, 3) = t.x;
    r.at(1, 3) = t.y;
    r.at(2, 3) = t.z;
    return r;
}

inline mat4 scale(const vec3& s)
{
    mat4 r;
    r.at(0, 0) = s.x;
    r.at(1, 1) = s.y;
    r.at(2, 2) = s.z;
    return r;
}

inline mat4 rotateZ(float angle)
{
    mat4 r;
    float c = std::cos(angle), s = std::sin(angle);
    r.at(0, 0) = c; r.at(0, 1) = -s;
    r.at(1, 0) = s; r.at(1, 1) = c;
    return r;
}

// fovy в радианах
inline mat4 perspective(float fovy, float aspect, float zNear, float zFar)
{
    mat4 r;
    float f = 1.0f / std::tan(fovy / 2.0f);
    r.at(0, 0) = f / aspect;
    r.at(1, 1) = f;
    r.at(2, 2) = (zFar + zNear) / (zNear - zFar);
    r.at(2, 3) = 2.0f * zFar * zNear / (zNear - zFar);
    r.at(3, 2) = -1.0f;
    r.at(3, 3) = 0.0f;
    return r;
}

inline mat4 lookAt(const vec3& eye, const vec3& center, const vec3& up)
{
    vec3 f = normalize(center - eye);
    vec3 s = normalize(cross(f, up));
    vec3 u = cross(s, f);

    mat4 r;
    r.at(0, 0) = s.x;  r.at(0, 1) = s.y;  r.at(0, 2) = s.z;
    r.at(1, 0) = u.x;  r.at(1, 1) = u.y;  r.at(1, 2) = u.z;
    r.at(2, 0) = -f.x; r.at(2, 1) = -f.y; r.at(2, 2) = -f.z;
    r.at(0, 3) = -dot(s, eye);
    r.at(1, 3) = -dot(u, eye);
    r.at(2, 3) = dot(f, eye);
    return r;
}
