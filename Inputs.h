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

#include <map>
#include <vector>
#include "Window.h"

/// This is a singleton class; it is responsible for registering all inputs of glfw. Glfw is not non-static friendly so static cast was used to help this.

class Inputs{
public:

	Inputs(Window& window_, Camera& camera_);
	~Inputs();

	static bool keys[1024];
	static bool firstMouse;


private:

	static void KeyCallbackStatic(GLFWwindow* window, int key, int scancode, int action, int mode);
	void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode);

	Window* currentWindow;
	Camera* currentCamera;
};

