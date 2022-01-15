#include "Window.h"

Window::Window(GLuint width, GLuint height)
{
	WIDTH = width, HEIGHT = width;
	GLFWwindow* windowDef = glfwCreateWindow(WIDTH, HEIGHT, "Yo Game Engine", nullptr, nullptr);
}

void Window::InitWindow() 
{
	glfwInit();

	// required options for GLFW
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);

	

	if (nullptr == windowDef)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		// closes window
		glfwTerminate();

		//return 0;
	}
}

int Window::getWidth() {
	return this->WIDTH;
}

int Window::getHeight() {
	return this->HEIGHT;
}

GLFWwindow* Window::GetGLFWwindow() {
	return this->windowDef;
}