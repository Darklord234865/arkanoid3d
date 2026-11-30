// Арканоид 3D - прототип игры для курсовой работы.

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <cstdio>

#include "glfuncs.h"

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

    glClearColor(0.06f, 0.07f, 0.10f, 1.0f);

    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
