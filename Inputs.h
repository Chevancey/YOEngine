//#pragma once
//
////STD
//#include <memory>
//
////GlEW
//#include <GL/glew.h>
//
//// GLFW
//#include <GLFW/glfw3.h>
//
////GLM
//#include <glm/glm.hpp>
//#include <glm/gtc/matrix_transform.hpp>
//#include <glm/gtc/type_ptr.hpp>
//#include <glm/gtx/string_cast.hpp>
//
//#include "Camera.h"
//#include "Window.h"
//
//
//
//class Inputs : private Window{
//public:
//
//	//int WindowHeight(Camera& window);
//	//int WindowWidth(Camera& window);
//
//	GLfloat lastX = 1920 / 2.0f;
//	GLfloat lastY = 1080 / 2.0f;
//	int SCREEN_WIDTH;
//	int SCREEN_HEIGHT;
//
//	
//	bool keys[1024];
//	bool firstMouse = true;
//
//	//std::shared_ptr<Window> window_ = std::make_shared;
//
//	void InitInputs();
//
//	//void LoadCamera();
//	void DoMovement(Camera& camera, GLfloat deltaTime, float timeForward, float timeSolstice);
//	void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode);
//	void MouseCallback(GLFWwindow* window, Camera& camera, double xPos, double yPos);
//	
//	//void MouseCallback(GLFWwindow* window, double xPos, double yPos);
//
//private:
//	
//
//
//};