#include "Inputs.h"

bool Inputs::keys[1024] = { false };
bool Inputs::firstMouse = true;
//
//GLfloat Inputs::lastX = 1536.0f;
//GLfloat Inputs::lastY = 864.0f;
//GLfloat Inputs::xOffset;
//GLfloat Inputs::yOffset;


Inputs::Inputs(Window& window_, Camera& camera_)
	:
	currentWindow(&window_),
	currentCamera(&camera_)
{

	//currentWindow = window_;
	//width = currentWindow->getWidth();
	//height = currentWindow->getHeight();

	glfwSetKeyCallback(currentWindow->windowDef, KeyCallbackStatic);
	//glfwSetCursorPosCallback(currentWindow->windowDef, MouseCallback);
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

//void Inputs::MouseCallbackStatic(GLFWwindow* window, double xPos, double yPos)
//{
//	Inputs* that = static_cast<Inputs*>(glfwGetWindowUserPointer(window));
//	that->MouseCallback(window, xPos, yPos);
//}

//void Inputs::MouseCallback(GLFWwindow* window, double xPos, double yPos)
//{
//	// mouse inputs captured
//	if (firstMouse)
//	{
//		lastX = xPos;
//		lastY = yPos;
//		firstMouse = false;
//	}
//
//	xOffset = xPos - lastX;
//	yOffset = lastY - yPos;
//
//	lastX = xPos;
//	lastY = yPos;
//	//getX(xOffset);
//	currentCamera->MouseMovement(xOffset, yOffset, true);
//}

//void Inputs::getX(GLfloat x)
//{
//	xpos = x;
//}
//
//float Inputs::getX()
//{
//	return xOffset;
//}
//
//float Inputs::getY() 
//{
//	return yOffset;
//}

//void Inputs::DoMovement(double deltaTime, Camera* camera)
//{
//	// Key movement processed
//	if (keys[GLFW_KEY_W])
//	{
//		camera->ProcessKeyboard(FORWARD, deltaTime);
//	}
//
//	if (keys[GLFW_KEY_S])
//	{
//		camera->ProcessKeyboard(BACKWARD, deltaTime);
//	}
//
//	if (keys[GLFW_KEY_A])
//	{
//		camera->ProcessKeyboard(LEFT, deltaTime);
//	}
//
//	if (keys[GLFW_KEY_D])
//	{
//		camera->ProcessKeyboard(RIGHT, deltaTime);
//	}
//
//	if (keys[GLFW_KEY_SPACE])
//	{
//		camera->ProcessKeyboard(UP, deltaTime);
//	}
//
//	if (keys[GLFW_KEY_LEFT_SHIFT])
//	{
//		camera->ProcessKeyboard(DOWN, deltaTime);
//	}
//
//	if (keys[GLFW_KEY_F])
//	{
//		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
//	}
//	else
//	{
//		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
//	}
//
//	//if (keys[GLFW_KEY_RIGHT])
//	//{
//	//	timeForward = 1;
//	//}
//	//else if (keys[GLFW_KEY_LEFT])
//	//{
//	//	timeForward = -1;
//	//}
//	//else
//	//{
//	//	timeForward = 0;
//	//}
//
//	//if (keys[GLFW_KEY_UP])
//	//{
//	//	timeSolstice = 1;
//	//}
//	//else if (keys[GLFW_KEY_DOWN])
//	//{
//	//	timeSolstice = -1;
//	//}
//	//else
//	//{
//	//	timeSolstice = 0;
//	//}
//}