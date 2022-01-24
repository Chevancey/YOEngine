#pragma once
#include <iostream>
//GLFW
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include"Camera.h"
#include"Shader.h"
class Window
{
public:

    GLFWwindow* windowDef;
    Window(const char* title, int width, int height);
    ~Window();
    void Clear(float r, float g, float b);
    void Update();
    void ResetViewport();
    void SetMatrices(Shader& ShaderProgram, Camera& camera);
    bool closed() { return glfwWindowShouldClose(windowDef); };

private:
    int width, height;
    //int widthUpdate, heightUpdate;
    int Width, Height;
    const char* Title;
    bool Init();
};
