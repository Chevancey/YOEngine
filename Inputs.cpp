//#include "Inputs.h"
//
//void Inputs::InitInputs()
//{
//
//	glfwMakeContextCurrent(GetGLFWwindow());
//
//	SCREEN_WIDTH = getWidth();
//	SCREEN_HEIGHT = getWidth();
//
//	glfwGetFramebufferSize(GetGLFWwindow(), &SCREEN_WIDTH, &SCREEN_HEIGHT);
//
//	glfwSetKeyCallback(GetGLFWwindow(), KeyCallback);
//	glfwSetCursorPosCallback(GetGLFWwindow(), MouseCallback);
//
//	glfwSetInputMode(GetGLFWwindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
//
//}
//
//
//int WindowHeight(Window& window)
//{
//	return window.getHeight();
//}
//
//int WindowWidth(Window& window) 
//{
//	return window.getWidth();
//}
//
//void Inputs::DoMovement(Camera &camera, GLfloat deltaTime, float timeForward, float timeSolstice)
//{
//	// Key movement processed
//	if (keys[GLFW_KEY_W])
//	{
//		camera.ProcessKeyboard(FORWARD, deltaTime);
//	}
//
//	if (keys[GLFW_KEY_S])
//	{
//		camera.ProcessKeyboard(BACKWARD, deltaTime);
//	}
//
//	if (keys[GLFW_KEY_A])
//	{
//		camera.ProcessKeyboard(LEFT, deltaTime);
//	}
//
//	if (keys[GLFW_KEY_D])
//	{
//		camera.ProcessKeyboard(RIGHT, deltaTime);
//	}
//
//	if (keys[GLFW_KEY_SPACE])
//	{
//		camera.ProcessKeyboard(UP, deltaTime);
//	}
//
//	if (keys[GLFW_KEY_LEFT_SHIFT])
//	{
//		camera.ProcessKeyboard(DOWN, deltaTime);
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
//	if (keys[GLFW_KEY_RIGHT])
//	{
//		timeForward = 1;
//	}
//	else if (keys[GLFW_KEY_LEFT])
//	{
//		timeForward = -1;
//	}
//	else
//	{
//		timeForward = 0;
//	}
//
//	if (keys[GLFW_KEY_UP])
//	{
//		timeSolstice = 1;
//	}
//	else if (keys[GLFW_KEY_DOWN])
//	{
//		timeSolstice = -1;
//	}
//	else
//	{
//		timeSolstice = 0;
//	}
//}
//
//void Inputs::KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode)
//{
//	if (GLFW_KEY_ESCAPE == key && GLFW_PRESS == action)
//	{
//		glfwSetWindowShouldClose(GetGLFWwindow(), GL_TRUE);
//	}
//	// all available keys are assigned
//	if (key >= 0 && key < 1024)
//	{
//		if (action == GLFW_PRESS)
//		{
//			keys[key] = true;
//		}
//		if (action == GLFW_RELEASE)
//		{
//			keys[key] = false;
//		}
//	}
//}
//
//void Inputs::MouseCallback(GLFWwindow* window, Camera& camera, double xPos, double yPos)
//{
//	// mouse inputs captured
//	if (firstMouse)
//	{
//		lastX = xPos;
//		lastY = yPos;
//		firstMouse = false;
//	}
//	GLfloat xOffset = xPos - lastX;
//	GLfloat yOffset = lastY - yPos;
//
//	lastX = xPos;
//	lastY = yPos;
//
//	camera.MouseMovement(xOffset, yOffset, true);
//}