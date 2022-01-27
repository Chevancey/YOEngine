#include "Window.h"

#include "glm/gtx/string_cast.hpp""

//static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
//{
//    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
//    {
//        glfwSetWindowShouldClose(window, GLFW_TRUE);
//    }
//}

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

    windowDef = glfwCreateWindow(initWidth, initHeight, Title, NULL, NULL);
    //glfwSetKeyCallback(windowDef, key_callback);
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
    initWidth(width_),
    initHeight(height_)
{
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
    glfwGetFramebufferSize(windowDef, &width, &height);
    glViewport(0, 0, width, height);
    glfwSwapBuffers(windowDef);
    glfwPollEvents();
}

void Window::ResetViewport()
{
    glfwGetFramebufferSize(windowDef, &width, &height);
    glViewport(0, 0, width, height);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Window::SetMatrices(Shader& ShaderProgram, Shader& skyboxShader, Camera& camera)
{
    glfwGetFramebufferSize(windowDef, &width, &height);

	ShaderProgram.Use();
	glm::mat4 view(1);
	view = camera.GetViewMatrix();

    glm::mat4 projection = glm::perspective(45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 500.0f);

	GLint viewPosLoc = glGetUniformLocation(ShaderProgram.Program, "viewPos");
	glUniform3f(viewPosLoc, camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);

	glUniformMatrix4fv(glGetUniformLocation(ShaderProgram.Program, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
	glUniformMatrix4fv(glGetUniformLocation(ShaderProgram.Program, "view"), 1, GL_FALSE, glm::value_ptr(view));

	glUniform1f(glGetUniformLocation(ShaderProgram.Program, "material.shininess"), 32.0f);

    //---------------------------------------------------------------

    glDepthFunc(GL_EQUAL);
    skyboxShader.Use();
    view = glm::mat4(glm::mat3(glm::lookAt(camera.GetPosition(), camera.GetPosition() + camera.GetFront(), camera.GetUp())));
    skyboxShader.setMat4("view", view);
    skyboxShader.setMat4("projection", projection);
    glDepthFunc(GL_LESS);
    ShaderProgram.Use();
}

void Window::Close()
{
    glfwSetWindowShouldClose(windowDef, GLFW_TRUE);
}

bool Window::closed()
{
    return glfwWindowShouldClose(windowDef);
}

Window::~Window()
{
    glfwDestroyWindow(windowDef);
    glfwTerminate();
}

GLint Window::getWidth()
{
    return width;
}

GLint Window::getHeight()
{
    return height;
}
