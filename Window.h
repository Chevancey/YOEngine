#pragma once
#include <iostream>
//GLFW
#include <GL/glew.h>
#include <GLFW/glfw3.h>

class Window
{
public:

    GLFWwindow* windowDef;
    Window(const char* title, int width, int height);
    ~Window();
    void Clear(float r, float g, float b);
    void Update();
    void ResetViewport();
    bool closed() { return glfwWindowShouldClose(windowDef); };

private:
    int Width, Height;
    const char* Title;
    bool Init();
};
