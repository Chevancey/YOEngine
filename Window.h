#pragma once
#include <string>
#include <iostream>
//GLFW
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include"Camera.h"
#include"Shader.h"

/// The window can be instanciated multiple time if neccessary. It contains the creation of a GLFW window. as well as The update for matrices sent to the model shader and skybox shader.
/// Functions to update the view port is also here incase it is neccessary for new shaders.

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
