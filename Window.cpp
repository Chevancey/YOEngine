#include "Window.h"

static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GLFW_TRUE);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

bool Window::Init()
{
    if (!glfwInit())
    {
        std::cout << "ERROR::GLFW::INIT : GLFW failed to initialize" << std::endl;
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_RESIZABLE, GL_TRUE);

    windowDef = glfwCreateWindow(Width, Height, Title, NULL, NULL);
    glfwSetKeyCallback(windowDef, key_callback);
    glfwSetFramebufferSizeCallback(windowDef, framebuffer_size_callback);
    glfwSetInputMode(windowDef, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwMakeContextCurrent(windowDef);

    if (GLEW_OK != glewInit())
    {
        glfwTerminate();
        std::cout << "ERROR::GLEW::INIT : GLEW failed to initialize" << std::endl;
        return false;
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


    //// To enable experimental GLEW extensions
    glewExperimental = GL_TRUE;
    // Check if GLEW was initialized properly
    if (GLEW_OK != glewInit())
    {
        std::cout << "Failed to initialize GLEW" << std::endl;
        glfwTerminate();
    }

    return true;
}

Window::Window(const char* title_, int width_, int height_) 
    : 
    Title(title_),
    Width(width_),
    Height(height_)
{
    //Title = title;
    //Width = width;
    //Height = height;
    Init();
}

void Window::Clear(float r, float g, float b)
{
    glClearColor(r, g, b, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Window::Update()
{
    int width, height;

    glfwGetFramebufferSize(windowDef, &width, &height);

    glViewport(0, 0, width, height);

    glfwSwapBuffers(windowDef);
    glfwPollEvents();
}

void Window::ResetViewport()
{
    int width, height;

    glfwGetFramebufferSize(windowDef, &width, &height);

    glViewport(0, 0, width, height);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

Window::~Window()
{
    glfwTerminate();
    glfwDestroyWindow(windowDef);
}