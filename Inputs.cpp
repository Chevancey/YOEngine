#include "Inputs.h"

bool Inputs::keys[1024] = { false };
bool Inputs::firstMouse = true;


Inputs::Inputs(Window& window_, Camera& camera_)
	:
	currentWindow(&window_),
	currentCamera(&camera_)
{
	glfwSetKeyCallback(currentWindow->windowDef, KeyCallbackStatic);
}

Inputs::~Inputs()
{
}

void Inputs::KeyCallbackStatic(GLFWwindow* window, int key, int scancode, int action, int mode)
{
	Inputs* that = static_cast<Inputs*>(glfwGetWindowUserPointer(window));
	that->KeyCallback(window, key, scancode, action, mode);
}

void Inputs::KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode)
{
	// all available keys are assigned
	if (key >= 0 && key < 1024)
	{
		if (action == GLFW_PRESS)
		{
			keys[key] = true;
		}
		if (action == GLFW_RELEASE)
		{
			keys[key] = false;
		}
	}
}

