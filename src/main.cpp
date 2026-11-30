// Арканоид 3D - прототип игры для курсовой работы.
// OpenGL 3.3 core + GLFW, освещение по модели Фонга.

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <cstdio>
#include <cstdlib>
#include <ctime>

#include "game.h"
#include "glfuncs.h"
#include "mesh.h"
#include "shader.h"
#include "shaders.h"

static int fbWidth = 1280;
static int fbHeight = 800;
static bool topView = false;
static Game game;

// цвета рядов кирпичей сверху вниз
static const vec3 ROW_COLORS[] = {
    {0.85f, 0.20f, 0.20f},
    {0.95f, 0.50f, 0.15f},
    {0.95f, 0.80f, 0.20f},
    {0.35f, 0.80f, 0.30f},
    {0.20f, 0.70f, 0.85f},
    {0.30f, 0.40f, 0.90f},
    {0.60f, 0.35f, 0.85f},
    {0.85f, 0.40f, 0.70f},
};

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
    if (action != GLFW_PRESS)
        return;

    switch (key) {
    case GLFW_KEY_ESCAPE: glfwSetWindowShouldClose(window, GLFW_TRUE); break;
    case GLFW_KEY_SPACE:  game.launch(); break;
    case GLFW_KEY_P:      game.togglePause(); break;
    case GLFW_KEY_R:      game.newGame(); break;
    case GLFW_KEY_C:      topView = !topView; break;
    }
}

static void updateTitle(GLFWwindow* window)
{
    const char* status = "";
    switch (game.state) {
    case State::Ready:    status = "  [Пробел - запуск]"; break;
    case State::Paused:   status = "  [ПАУЗА]"; break;
    case State::GameOver: status = "  [ИГРА ОКОНЧЕНА - R или Пробел]"; break;
    default: break;
    }

    char title[256];
    snprintf(title, sizeof(title), "Арканоид 3D | Уровень %d | Очки: %d | Жизни: %d%s",
             game.level, game.score, game.lives, status);
    glfwSetWindowTitle(window, title);
}

static void drawObject(const Shader& sh, const Mesh& mesh, vec3 pos, vec3 size,
                       vec3 color, float shininess, float specular = 0.5f)
{
    sh.set("uModel", translate(pos) * scale(size));
    sh.set("uColor", color);
    sh.set("uShininess", shininess);
    sh.set("uSpecular", specular);
    mesh.draw();
}

int main()
{
    std::srand((unsigned)std::time(nullptr));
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

    const vec3 lightPos(0.0f, -9.0f, 13.0f);
    const vec3 lightColor(1.0f, 0.97f, 0.9f);

    double lastTime = glfwGetTime();

    while (!glfwWindowShouldClose(window)) {
        double now = glfwGetTime();
        float dt = (float)(now - lastTime);
        lastTime = now;
        if (dt > 0.05f)
            dt = 0.05f;  // окно таскали или была пауза в отладчике

        float dir = 0;
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
            dir -= 1;
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
            dir += 1;

        game.update(dt, dir);

        if (game.hudDirty) {
            updateTitle(window);
            game.hudDirty = false;
        }

        // ---- отрисовка ----
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        float aspect = (fbHeight > 0) ? (float)fbWidth / fbHeight : 1.0f;
        vec3 eye, up;
        if (topView) {
            eye = vec3(0, -0.8f, 29);
            up = vec3(0, 1, 0);
        } else {
            eye = vec3(0, -18.5f, 17);
            up = vec3(0, 0, 1);
        }
        mat4 view = lookAt(eye, vec3(0, -0.8f, 0), up);
        mat4 proj = perspective(45.0f * PI / 180.0f, aspect, 0.1f, 100.0f);

        shader.use();
        shader.set("uView", view);
        shader.set("uProj", proj);
        shader.set("uViewPos", eye);
        shader.set("uLightPos", lightPos);
        shader.set("uLightColor", lightColor);
        shader.set("uAmbient", 0.18f);
        shader.set("uEmission", 0.0f);

        bool dimmed = game.state == State::Paused || game.state == State::GameOver;
        shader.set("uDim", dimmed ? 0.35f : 1.0f);

        const float W = field::HALF_W;
        const float T = field::WALL;
        const float H = field::TOP - field::BOTTOM;
        const vec3 wallColor(0.45f, 0.50f, 0.60f);

        // пол и стенки
        drawObject(shader, cube, vec3(0, 0, -0.6f), vec3(2 * W + 2 * T, H + 2 * T, 0.2f),
                   vec3(0.13f, 0.15f, 0.22f), 8.0f, 0.1f);
        drawObject(shader, cube, vec3(-W - T / 2, 0.25f, 0), vec3(T, H + 0.5f, 1.0f), wallColor, 32.0f);
        drawObject(shader, cube, vec3(W + T / 2, 0.25f, 0), vec3(T, H + 0.5f, 1.0f), wallColor, 32.0f);
        drawObject(shader, cube, vec3(0, field::TOP + T / 2, 0), vec3(2 * W + 2 * T, T, 1.0f), wallColor, 32.0f);

        // кирпичи; прочные (2 удара) блестят сильнее
        for (const Brick& b : game.bricks) {
            if (!b.alive)
                continue;
            vec3 color = ROW_COLORS[b.row % 8];
            if (b.maxHp > 1 && b.hp == 1)
                color = color * 0.55f;  // треснувший
            float shin = (b.maxHp > 1 && b.hp > 1) ? 96.0f : 24.0f;
            float spec = (b.maxHp > 1 && b.hp > 1) ? 0.9f : 0.35f;
            drawObject(shader, cube, b.pos, b.size * 0.95f, color, shin, spec);
        }

        drawObject(shader, cube, game.paddlePos, game.paddleSize, vec3(0.80f, 0.82f, 0.88f), 64.0f, 0.8f);

        // мяч чуть светится сам, чтобы не терялся в тени
        shader.set("uEmission", 0.25f);
        float d = game.ballRadius * 2;
        drawObject(shader, sphere, game.ballPos, vec3(d, d, d), vec3(1.0f, 0.95f, 0.8f), 128.0f, 1.0f);
        shader.set("uEmission", 0.0f);

        // оставшиеся жизни - маленькие шарики под полем
        for (int i = 0; i < game.lives; i++) {
            vec3 p(-W + 0.4f + i * 0.7f, field::BOTTOM - 0.9f, 0);
            drawObject(shader, sphere, p, vec3(0.45f, 0.45f, 0.45f), vec3(0.9f, 0.3f, 0.3f), 64.0f);
        }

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
