#pragma once
#include <string>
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
    void SetMatrices(Shader& ShaderProgram, Shader& skyboxShader, Camera& camera);
    void Close();
    int getWidth();
    int getHeight();
    bool closed();
private:

    GLint width, height;

    int initWidth, initHeight;

    const char* Title;
    bool Init();

};
