#include <iostream>

// Debug

#ifdef _WIN32
#define DEBUG_BREAK() __debugbreak()
#define EXPORT_FN __declspec(dllexport)
#elif __linux__
#define DEBUG_BREAK() __builtin_debugtrap()
#define EXPORT_FN
#elif __APPLE__
#define DEBUG_BREAK() __builtin_trap()
#define EXPORT_FN
#endif

#include "stb_image.h"

#include "utilities.hpp"
#include "env.hpp"
#include "game.hpp"

void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void key_callback(GLFWwindow *window, int key, int scancode, int action, int mode);
void mouse_callback(GLFWwindow *window, double xpos, double ypos);
void mouse_button_callback(GLFWwindow *window, int button, int action, int mods);
unsigned char *loadImage(const char *file, bool alpha);

Game game(SCREEN_WIDTH, SCREEN_HEIGHT);

int main(int argc, char const *argv[])
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, false);

    GLFWwindow *window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_NAME.data(), nullptr, nullptr);
    glfwMakeContextCurrent(window);

    // glad: load all OpenGL function pointers
    // ---------------------------------------
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glfwSetKeyCallback(window, key_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    unsigned char *cursorDefaultPixels = loadImage("Resources/Textures/Sprite-cursor-default.png", false);
    unsigned char *cursorHandPixels = loadImage("Resources/Textures/Sprite-cursor-hand.png", false);

    GLFWimage cursorDefaultImage;
    cursorDefaultImage.width = 16;
    cursorDefaultImage.height = 16;
    cursorDefaultImage.pixels = cursorDefaultPixels;

    GLFWimage cursorHandImage;
    cursorHandImage.width = 16;
    cursorHandImage.height = 16;
    cursorHandImage.pixels = cursorHandPixels;

    GLFWcursor *cursorDefault = glfwCreateCursor(&cursorDefaultImage, 0, 0);
    GLFWcursor *cursorHand = glfwCreateCursor(&cursorHandImage, 0, 0);

    glfwSetCursor(window, cursorDefault);

    // OpenGL configuration
    // --------------------
    glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // initialize game
    // ---------------
    game.Init();

    // deltaTime variables
    // -------------------
    float deltaTime = 0.0f;
    float lastFrame = 0.0f;

    float fpsTime = 1.0f / FPS_CAP;
    std::cout << "Initialize Game with FPS CAP: " << FPS_CAP << std::endl;

    while (!glfwWindowShouldClose(window))
    {
        if (game.CloseWindow)
        {
            glfwSetWindowShouldClose(window, true);
            continue;
        }

        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;

        if (deltaTime <= fpsTime)
        {
            continue;
        }

        lastFrame = currentFrame;

        glfwPollEvents();

        if (game.MouseHover)
        {
            glfwSetCursor(window, cursorHand);
        }
        else
        {
            glfwSetCursor(window, cursorDefault);
        }

        game.ProcessInput(deltaTime);

        game.Update(deltaTime);

        glClearColor(0.102f, 0.306f, 0.631f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        game.Render();

        glfwSwapBuffers(window);
    }

    ResourceManager::Clear();

    stbi_image_free(cursorDefaultPixels);
    stbi_image_free(cursorHandPixels);

    glfwTerminate();
    return 0;
}

void key_callback(GLFWwindow *window, int key, int scancode, int action, int mode)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    if (key >= 0 && key < 1024)
    {
        if (action == GLFW_PRESS)
            game.Keys[key] = true;
        else if (action == GLFW_RELEASE)
            game.Keys[key] = false;
        game.KeysProcessed[key] = false;
    }
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow *window, double xpos, double ypos)
{
    game.Mouse.x = xpos;
    game.Mouse.y = ypos;
}

void mouse_button_callback(GLFWwindow *window, int button, int action, int mods)
{
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
    {
        game.MouseClick[0] = true;
    }
    else if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE)
    {
        game.MouseClick[0] = false;
    }
    game.MouseClickProcessed[0] = false;

    if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS)
    {
        game.MouseClick[1] = true;
    }
    else if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_RELEASE)
    {
        game.MouseClick[1] = false;
    }
    game.MouseClickProcessed[1] = false;

    if (button == GLFW_MOUSE_BUTTON_MIDDLE && action == GLFW_PRESS)
    {
        game.MouseClick[2] = true;
    }
    else if (button == GLFW_MOUSE_BUTTON_MIDDLE && action == GLFW_RELEASE)
    {
        game.MouseClick[2] = false;
    }
    game.MouseClickProcessed[2] = false;
}

unsigned char *loadImage(const char *file, bool alpha)
{
    int width, height, nrChannels;

    unsigned char *data = stbi_load(file, &width, &height, &nrChannels, 0);

    return data;
}