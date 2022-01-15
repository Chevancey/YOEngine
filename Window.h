#pragma once
#include <iostream>
#include <GLFW/glfw3.h>

//GLM
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/string_cast.hpp>

class Window {
public:

	GLuint WIDTH, HEIGHT;
	GLFWwindow* windowDef;

	// Window dimensions
	Window(GLuint width = 1920, GLuint height = 1080);
	
	void InitWindow();

	// not private because it needs to be accessed by inheritance as private

	int getWidth();
	int getHeight();
	GLFWwindow* GetGLFWwindow();
private:

};