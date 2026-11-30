// Арканоид 3D - прототип игры для курсовой работы.
// OpenGL 3.3 core + GLFW, освещение по модели Фонга.

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <cstdio>

#include "glfuncs.h"
#include "mesh.h"
#include "shader.h"
#include "shaders.h"

static int fbWidth = 1280;
static int fbHeight = 800;

static void onError(int code, const char* msg)
{
    fprintf(stderr, "GLFW error %d: %s\n", code, msg);
}

static void onResize(GLFWwindow*, int w, int h)
{
    fbWidth = w;
    fbHeight = h;
    glViewport(0, 0, w, h);
}

static void onKey(GLFWwindow* window, int key, int, int action, int)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GLFW_TRUE);
}

int main()
{
    glfwSetErrorCallback(onError);
    if (!glfwInit())
        return 1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);  // нужно для macOS
    glfwWindowHint(GLFW_SAMPLES, 4);

    GLFWwindow* window = glfwCreateWindow(fbWidth, fbHeight, "Арканоид 3D", nullptr, nullptr);
    if (!window) {
        fprintf(stderr, "Failed to create window (OpenGL 3.3 required)\n");
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    if (!loadGL()) {
        glfwTerminate();
        return 1;
    }
    printf("OpenGL %s, %s\n", glGetString(GL_VERSION), glGetString(GL_RENDERER));

    glfwSetKeyCallback(window, onKey);
    glfwSetFramebufferSizeCallback(window, onResize);
    glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
    glViewport(0, 0, fbWidth, fbHeight);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glEnable(GL_MULTISAMPLE);
    glClearColor(0.06f, 0.07f, 0.10f, 1.0f);

    Shader shader;
    if (!shader.build(PHONG_VS, PHONG_FS)) {
        glfwTerminate();
        return 1;
    }

    Mesh cube = makeCube();
    Mesh sphere = makeSphere(32, 16);

    // пока тестовая сцена: вращающийся куб и шар, чтобы проверить освещение
    while (!glfwWindowShouldClose(window)) {
        float t = (float)glfwGetTime();

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        float aspect = (fbHeight > 0) ? (float)fbWidth / fbHeight : 1.0f;
        vec3 eye(0, -8, 5);
        mat4 view = lookAt(eye, vec3(0, 0, 0), vec3(0, 0, 1));
        mat4 proj = perspective(45.0f * PI / 180.0f, aspect, 0.1f, 100.0f);

        shader.use();
        shader.set("uView", view);
        shader.set("uProj", proj);
        shader.set("uViewPos", eye);
        shader.set("uLightPos", vec3(3, -4, 6));
        shader.set("uLightColor", vec3(1, 1, 1));
        shader.set("uAmbient", 0.15f);
        shader.set("uEmission", 0.0f);
        shader.set("uDim", 1.0f);

        shader.set("uModel", translate(vec3(-1.5f, 0, 0)) * rotateZ(t));
        shader.set("uColor", vec3(0.9f, 0.4f, 0.2f));
        shader.set("uShininess", 32.0f);
        shader.set("uSpecular", 0.5f);
        cube.draw();

        shader.set("uModel", translate(vec3(1.5f, 0, 0)) * scale(vec3(1.5f, 1.5f, 1.5f)));
        shader.set("uColor", vec3(0.3f, 0.6f, 0.9f));
        shader.set("uShininess", 128.0f);
        shader.set("uSpecular", 1.0f);
        sphere.draw();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    shader.release();
    cube.release();
    sphere.release();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
