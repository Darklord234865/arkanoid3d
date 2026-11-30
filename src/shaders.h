#pragma once
// Шейдеры зашиты в код, чтобы exe не зависел от рабочей папки.

// Вершинный: переводим позицию и нормаль в мировые координаты,
// освещение считается во фрагментном (Phong shading, а не Gouraud).
static const char* PHONG_VS = R"(
#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProj;

out vec3 vWorldPos;
out vec3 vNormal;

void main()
{
    vec4 world = uModel * vec4(aPos, 1.0);
    vWorldPos = world.xyz;
    // при неравномерном масштабе нормаль надо умножать на обратную транспонированную
    vNormal = mat3(transpose(inverse(uModel))) * aNormal;
    gl_Position = uProj * uView * world;
}
)";

// Фрагментный: модель Фонга = фоновая + диффузная + зеркальная составляющие
static const char* PHONG_FS = R"(
#version 330 core
in vec3 vWorldPos;
in vec3 vNormal;

uniform vec3 uColor;
uniform vec3 uLightPos;
uniform vec3 uLightColor;
uniform vec3 uViewPos;

uniform float uAmbient;    // ka
uniform float uSpecular;   // ks
uniform float uShininess;  // степень блеска
uniform float uEmission;   // собственное свечение (для мяча)
uniform float uDim;        // затемнение сцены на паузе

out vec4 fragColor;

void main()
{
    vec3 N = normalize(vNormal);
    vec3 L = normalize(uLightPos - vWorldPos);
    vec3 V = normalize(uViewPos - vWorldPos);
    vec3 R = reflect(-L, N);

    float diff = max(dot(N, L), 0.0);
    float spec = 0.0;
    if (diff > 0.0)
        spec = pow(max(dot(R, V), 0.0), uShininess);

    float d = length(uLightPos - vWorldPos);
    float att = 1.0 / (1.0 + 0.0015 * d * d);

    vec3 ambient  = uAmbient * uColor;
    vec3 diffuse  = diff * uColor * uLightColor;
    vec3 specular = uSpecular * spec * uLightColor;

    vec3 color = ambient + att * (diffuse + specular) + uEmission * uColor;
    fragColor = vec4(color * uDim, 1.0);
}
)";
