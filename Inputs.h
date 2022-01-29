#pragma once

//STD
#include <memory>
#include <map>
#include <vector>
#include <algorithm>
#include <iostream>

//GlEW
#include <GL/glew.h>

// GLFW
#include <GLFW/glfw3.h>

//GLM
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/string_cast.hpp>

//#include "Camera.h"
#include "Window.h"
#include <map>
#include <vector>



class Inputs{
public:

	Inputs(Window& window_, Camera& camera_);
	~Inputs();

	//static int height, width;



	static bool keys[1024];
	static bool firstMouse;
	//static GLfloat lastX;
	//static GLfloat lastY;
	//static GLfloat xOffset;
	//static GLfloat yOffset;

	//GLfloat xpos;
	//void getX(GLfloat x);
	//float getX();
	//float getY();
	//void DoMovement(double deltaTime);

private:

	static void KeyCallbackStatic(GLFWwindow* window, int key, int scancode, int action, int mode);
	void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode);

	//static void MouseCallbackStatic(GLFWwindow* window, double xPos, double yPos);
	//void MouseCallback(GLFWwindow* window, double xPos, double yPos);

	Window* currentWindow;
	Camera* currentCamera;
};

